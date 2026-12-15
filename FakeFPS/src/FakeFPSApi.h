#pragma once

#ifdef restrict
#undef restrict
#endif
#define restrict

// Minimal declarations required by FakeFPS. Avoids pulling the full Windows SDK
// headers into this legacy SAMPFUNCS plugin build.
#include <cstddef>
#include <cstdint>
#include <string>

using BYTE = unsigned char;
using DWORD = std::uint32_t;
using BOOL = int;
struct HINSTANCE__;
using HMODULE = HINSTANCE__*;
using LPCSTR = const char*;
using LPCVOID = const void*;
using LPVOID = void*;
using SIZE_T = std::size_t;

#ifndef WINAPI
#define WINAPI __stdcall
#endif

constexpr DWORD MEM_COMMIT = 0x1000;
constexpr DWORD PAGE_READWRITE = 0x04;
constexpr DWORD PAGE_WRITECOPY = 0x08;
constexpr DWORD PAGE_EXECUTE_READWRITE = 0x40;
constexpr DWORD PAGE_EXECUTE_WRITECOPY = 0x80;

struct MEMORY_BASIC_INFORMATION
{
    void* BaseAddress;
    void* AllocationBase;
    DWORD AllocationProtect;
    SIZE_T RegionSize;
    DWORD State;
    DWORD Protect;
    DWORD Type;
};

using CommandProc = void(__stdcall*)(std::string params);

class __declspec(dllimport) SAMPFUNCS
{
public:
    void* pPlugin;

    void LogConsole(const char* pText, ...);
    bool initPlugin(void(__stdcall* PluginThread)(void), HMODULE hModule);
    void registerConsoleCommand(std::string cmd, CommandProc callback);
    void setConsoleCommandDescription(std::string command, std::string description);
};

extern "C"
{
    __declspec(dllimport) HMODULE WINAPI GetModuleHandleA(LPCSTR moduleName);
    __declspec(dllimport) DWORD WINAPI GetTickCount();
    __declspec(dllimport) SIZE_T WINAPI VirtualQuery(
        LPCVOID address,
        MEMORY_BASIC_INFORMATION* buffer,
        SIZE_T length);
    __declspec(dllimport) BOOL WINAPI DisableThreadLibraryCalls(HMODULE module);
}
