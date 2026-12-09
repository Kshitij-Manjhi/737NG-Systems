#include "AudioManager.h"
#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void PlayCallout(const wchar_t* filename)
{
    DWORD attributes = GetFileAttributesW(filename);

    if (attributes == INVALID_FILE_ATTRIBUTES ||
        (attributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        wprintf(L"\nFile not found: %ls\n", filename);
        return;
    }

    BOOL result = PlaySoundW(
        filename,
        NULL,
        SND_FILENAME | SND_ASYNC | SND_NODEFAULT
    );

    //wprintf(L"\nFile found: %ls\n", filename);
    //printf("\nPlaySound result: %d\n", result);
}

void GetSoundPath(
    const wchar_t* key,
    wchar_t* output,
    DWORD outputSize)
{
    if (output == nullptr || outputSize == 0)
        return;

    output[0] = L'\0';

    wchar_t exePath[MAX_PATH] = {};

    DWORD length = GetModuleFileNameW(
        nullptr, exePath, MAX_PATH);

    if (length == 0 || length >= MAX_PATH)
        return;

    // Keep the executable's directory.
    wchar_t* lastSlash = wcsrchr(exePath, L'\\');

    if (lastSlash == nullptr)
        return;

    *(lastSlash + 1) = L'\0';

    // Find config.ini beside the executable.
    wchar_t configPath[MAX_PATH] = {};

    if (wcscpy_s(configPath, MAX_PATH, exePath) != 0 ||
        wcscat_s(configPath, MAX_PATH, L"config.ini") != 0)
        return;

    wchar_t configuredPath[MAX_PATH] = {};

    GetPrivateProfileStringW(
        L"Audio",
        key,
        L"",
        configuredPath,
        MAX_PATH,
        configPath);

    if (configuredPath[0] == L'\0')
        return;

    // Preserve absolute drive-letter and UNC paths.
    bool isAbsolute =
        (configuredPath[1] == L':' &&
            configuredPath[2] == L'\\') ||
        (configuredPath[0] == L'\\' &&
            configuredPath[1] == L'\\');

    if (isAbsolute)
    {
        wcscpy_s(output, outputSize, configuredPath);
    }
    else
    {
        // Resolve relative paths beside the executable.
        if (wcscpy_s(output, outputSize, exePath) != 0 ||
            wcscat_s(output, outputSize, configuredPath) != 0)
        {
            output[0] = L'\0';
        }
    }
}


void PlayConfiguredCallout(const wchar_t* key)
{
    wchar_t soundPath[MAX_PATH] = {};

    GetSoundPath(key, soundPath, MAX_PATH);

    if (soundPath[0] != L'\0')
        PlayCallout(soundPath);
}