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

void GetSoundPath(const wchar_t* key, wchar_t* output, DWORD outputSize)
{
    wchar_t configPath[MAX_PATH];

    GetModuleFileNameW(NULL, configPath, MAX_PATH);

    wchar_t* lastSlash = wcsrchr(configPath, L'\\');

    if (lastSlash != NULL)
    {
        *(lastSlash + 1) = L'\0';
    }

    wcscat_s(configPath, MAX_PATH, L"config.ini");

    GetPrivateProfileStringW(
        L"Audio",
        key,
        L"",
        output,
        outputSize,
        configPath
    );
    /*
    wprintf(L"\nConfig file: %ls\n", configPath);
    wprintf(L"Sound key: %ls\n", key);
    wprintf(L"Sound path: %ls\n", output);
    */
}


void PlayConfiguredCallout(const wchar_t* key)
{
    wchar_t soundPath[MAX_PATH] = {};

    GetSoundPath(key, soundPath, MAX_PATH);

    if (soundPath[0] != L'\0')
        PlayCallout(soundPath);
}