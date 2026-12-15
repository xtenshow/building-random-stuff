#ifdef restrict
#undef restrict
#endif
#include <Windows.h>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <random>
#include <sstream>
#include <string>
#include <stdexcept>

#include "SAMPFUNCS_API.h"

namespace
{
    // Reverse-engineered from the user's SAMPFUNCS.asi:
    // 0x1002FB80: fld dword ptr [ecx+8]; ret
    // 0x10117250 is the object passed as ECX by the built-in getfps command.
    constexpr uintptr_t kFpsGetterRva = 0x0002FB80;
    constexpr uintptr_t kFpsObjectRva = 0x00117250;
    constexpr uintptr_t kFpsValueOffset = 0x08;
    constexpr DWORD kRangeChangeIntervalMs = 250;
    constexpr int kMaxAcceptedFps = 16777216; // largest range of consecutive exact integers in IEEE-754 float

    SAMPFUNCS gSf;
    HMODULE gSelf = nullptr;

    std::atomic<bool> gEnabled{ false };
    std::atomic<int> gMinimum{ 0 };
    std::atomic<int> gMaximum{ 0 };

    float* gFpsValue = nullptr;
    DWORD gLastRangeChange = 0;
    int gCurrentFakeValue = 0;
    std::mt19937 gRandom{};

    void Log(const char* message)
    {
        gSf.LogConsole("[FakeFPS] %s", message);
    }

    float* ResolveBuiltInFpsValue()
    {
        HMODULE sfModule = GetModuleHandleA("SAMPFUNCS.asi");
        if (!sfModule)
            return nullptr;

        const auto base = reinterpret_cast<uintptr_t>(sfModule);
        const auto getter = reinterpret_cast<const BYTE*>(base + kFpsGetterRva);

        // Hard guard: refuse to write unless the exact getter bytes match the
        // analyzed SAMPFUNCS 5.4.1-final rel.21 binary.
        const BYTE expected[] = { 0xD9, 0x41, 0x08, 0xC3 };
        if (std::memcmp(getter, expected, sizeof(expected)) != 0)
            return nullptr;

        auto value = reinterpret_cast<float*>(base + kFpsObjectRva + kFpsValueOffset);
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(value, &mbi, sizeof(mbi)) != sizeof(mbi))
            return nullptr;

        const DWORD protection = mbi.Protect & 0xFF;
        if (mbi.State != MEM_COMMIT ||
            (protection != PAGE_READWRITE && protection != PAGE_WRITECOPY &&
             protection != PAGE_EXECUTE_READWRITE && protection != PAGE_EXECUTE_WRITECOPY))
            return nullptr;

        return value;
    }

    void SetTargetFromCommand(std::string params)
    {
        std::istringstream input(params);
        std::string first;
        std::string second;
        std::string extra;

        if (!(input >> first))
        {
            Log("Usage: fakefps <value> | fakefps <min> <max> | fakefps off");
            return;
        }

        if (first == "off" || first == "OFF" || first == "Off")
        {
            gEnabled.store(false);
            Log("Fake value disabled; the built-in counter will use its live value.");
            return;
        }

        try
        {
            size_t used = 0;
            const int minimum = std::stoi(first, &used);
            if (used != first.size() || minimum < 0 || minimum > kMaxAcceptedFps)
                throw std::invalid_argument("invalid minimum");

            if (!(input >> second))
            {
                gMinimum.store(minimum);
                gMaximum.store(minimum);
                gCurrentFakeValue = minimum;
                gLastRangeChange = GetTickCount();
                gEnabled.store(true);
                if (gFpsValue)
                    *gFpsValue = static_cast<float>(minimum);

                std::ostringstream message;
                message << "Fixed value set to " << minimum << ".";
                Log(message.str().c_str());
                return;
            }

            if (input >> extra)
            {
                Log("Usage: fakefps <value> | fakefps <min> <max> | fakefps off");
                return;
            }

            used = 0;
            const int maximum = std::stoi(second, &used);
            if (used != second.size() || maximum < 0 || maximum > kMaxAcceptedFps || maximum < minimum)
                throw std::invalid_argument("invalid maximum");

            gMinimum.store(minimum);
            gMaximum.store(maximum);
            gCurrentFakeValue = minimum;
            gLastRangeChange = 0; // choose a random value on the next game-loop tick
            gEnabled.store(true);

            std::ostringstream message;
            message << "Random range set to " << minimum << " - " << maximum << ".";
            Log(message.str().c_str());
        }
        catch (...)
        {
            Log("Invalid value. Use whole numbers from 0 to 16777216; max must be >= min.");
        }
    }

    void __stdcall MainLoop()
    {
        static bool registered = false;
        if (!registered)
        {
            gSf.registerConsoleCommand("fakefps", SetTargetFromCommand);
            gSf.setConsoleCommandDescription(
                "fakefps",
                "Set the built-in SAMPFUNCS FPS value: fakefps <value> | <min> <max> | off");
            registered = true;
            Log("Loaded. Keep using the built-in 'fps' command to show/hide its original indicator.");
        }

        if (!gEnabled.load())
            return;

        if (!gFpsValue)
            gFpsValue = ResolveBuiltInFpsValue();

        if (!gFpsValue)
            return;

        const DWORD now = GetTickCount();
        const int minimum = gMinimum.load();
        const int maximum = gMaximum.load();

        if (minimum != maximum && (gLastRangeChange == 0 ||
            static_cast<DWORD>(now - gLastRangeChange) >= kRangeChangeIntervalMs))
        {
            std::uniform_int_distribution<int> distribution(minimum, maximum);
            gCurrentFakeValue = distribution(gRandom);
            gLastRangeChange = now;
        }
        else if (minimum == maximum)
        {
            gCurrentFakeValue = minimum;
        }

        // Write the same backing float read by SAMPFUNCS' own FPS getter.
        // No text, sprite, overlay, or extra draw call is created.
        *gFpsValue = static_cast<float>(gCurrentFakeValue);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        gSelf = module;
        DisableThreadLibraryCalls(module);
        gSf.initPlugin(MainLoop, module);
    }
    return TRUE;
}
