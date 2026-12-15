#include "FakeFPSApi.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace
{
    // Exact build-specific offsets verified against the supplied
    // SAMPFUNCS 5.4.1-final rel.21 binary.
    constexpr uintptr_t kFpsGetterRva = 0x0002FB80;
    constexpr uintptr_t kFpsObjectRva = 0x00117250;
    constexpr uintptr_t kFpsValueOffset = 0x08;
    constexpr DWORD kRangeChangeIntervalMs = 250;
    // The SAMPFUNCS getter reads an IEEE-754 32-bit float. Every integer is
    // exactly representable from 0 through 2^24.
    constexpr int kMaxAcceptedFps = 16777216;

    // Match the official SAMPFUNCS SDK plugin template: allocate the API object
    // with value-initialization before calling initPlugin.
    SAMPFUNCS* gSf = new SAMPFUNCS();
    volatile int gEnabled = 0;
    volatile int gMinimum = 0;
    volatile int gMaximum = 0;

    float* gFpsValue = nullptr;
    DWORD gLastRangeChange = 0;
    int gCurrentFakeValue = 0;
    std::uint32_t gRandomState = 0xA341316Cu;

    void Log(const char* message)
    {
        if (gSf) gSf->LogConsole("[FakeFPS] %s", message);
    }

    void SkipSpaces(const char** cursor)
    {
        while (**cursor == ' ' || **cursor == '\t' || **cursor == '\r' || **cursor == '\n')
            ++(*cursor);
    }

    bool ParseFps(const char** cursor, int* value)
    {
        SkipSpaces(cursor);
        if (**cursor < '0' || **cursor > '9')
            return false;

        std::uint32_t parsed = 0;
        while (**cursor >= '0' && **cursor <= '9')
        {
            parsed = parsed * 10u + static_cast<std::uint32_t>(**cursor - '0');
            if (parsed > static_cast<std::uint32_t>(kMaxAcceptedFps))
                return false;
            ++(*cursor);
        }

        *value = static_cast<int>(parsed);
        return true;
    }

    std::uint32_t NextRandom()
    {
        // Small local PRNG; no external dependency and no rendering impact.
        gRandomState = gRandomState * 1664525u + 1013904223u;
        return gRandomState;
    }

    float* ResolveBuiltInFpsValue()
    {
        HMODULE sfModule = GetModuleHandleA("SAMPFUNCS.asi");
        if (!sfModule)
            return nullptr;

        const auto base = reinterpret_cast<std::uintptr_t>(sfModule);
        const auto getter = reinterpret_cast<const BYTE*>(base + kFpsGetterRva);

        // Only modify the exact SAMPFUNCS build analyzed from the uploaded file.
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

    void __stdcall SetTargetFromCommand(std::string params)
    {
        const char* cursor = params.c_str();
        SkipSpaces(&cursor);

        if (std::strncmp(cursor, "off", 3) == 0 &&
            (cursor[3] == '\0' || cursor[3] == ' ' || cursor[3] == '\t'))
        {
            gEnabled = 0;
            Log("Fake value disabled; the built-in counter will use its live value.");
            return;
        }

        int minimum = 0;
        int maximum = 0;
        if (!ParseFps(&cursor, &minimum))
        {
            Log("Usage: fakefps <value> | fakefps <min> <max> | fakefps off");
            return;
        }

        SkipSpaces(&cursor);
        if (*cursor == '\0')
        {
            maximum = minimum;
        }
        else
        {
            if (!ParseFps(&cursor, &maximum))
            {
                Log("Invalid range. Use whole numbers from 0 to 16777216.");
                return;
            }

            SkipSpaces(&cursor);
            if (*cursor != '\0' || maximum < minimum)
            {
                Log("Invalid range. The second number must be >= the first.");
                return;
            }
        }

        gMinimum = minimum;
        gMaximum = maximum;
        gCurrentFakeValue = minimum;
        gLastRangeChange = 0;
        gRandomState = GetTickCount() ^ 0xA341316Cu;
        gEnabled = 1;

        if (gFpsValue && minimum == maximum)
            *gFpsValue = static_cast<float>(minimum);

        char message[128]{};
        if (minimum == maximum)
            std::snprintf(message, sizeof(message), "Fixed value set to %d.", minimum);
        else
            std::snprintf(message, sizeof(message), "Random range set to %d - %d.", minimum, maximum);
        Log(message);
    }

    void __stdcall MainLoop()
    {
        static bool registered = false;
        if (!registered)
        {
            gSf->registerConsoleCommand("fakefps", SetTargetFromCommand);
            gSf->setConsoleCommandDescription(
                "fakefps",
                "Set built-in SAMPFUNCS FPS value: fakefps <value> | <min> <max> | off");
            registered = true;
            Log("Loaded. Use the original 'fps' command to show or hide its counter.");
        }

        if (!gEnabled)
            return;

        if (!gFpsValue)
            gFpsValue = ResolveBuiltInFpsValue();

        if (!gFpsValue)
            return;

        const DWORD now = GetTickCount();
        const int minimum = gMinimum;
        const int maximum = gMaximum;

        if (minimum != maximum &&
            (gLastRangeChange == 0 ||
             static_cast<DWORD>(now - gLastRangeChange) >= kRangeChangeIntervalMs))
        {
            const std::uint32_t span = static_cast<std::uint32_t>(maximum - minimum) + 1u;
            gCurrentFakeValue = minimum + static_cast<int>(NextRandom() % span);
            gLastRangeChange = now;
        }
        else if (minimum == maximum)
        {
            gCurrentFakeValue = minimum;
        }

        // Write the same backing float read by SAMPFUNCS' own getter.
        // No overlay, textdraw, sprite, or additional draw call is created.
        *gFpsValue = static_cast<float>(gCurrentFakeValue);
    }
}

BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == 1 /* DLL_PROCESS_ATTACH */)
    {
        DisableThreadLibraryCalls(module);
        if (gSf) gSf->initPlugin(MainLoop, module);
    }
    return 1;
}
