#include "AudioManager.h"
#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

// get the file path from the key provided in config.ini
SoundPathResult GetSoundPath(
    const wchar_t* key,
    wchar_t* output,
    DWORD outputSize)
{
    if (key == nullptr || output == nullptr || outputSize == 0)
        return SoundPathResult::InvalidArgument;

    output[0] = L'\0';

    wchar_t exePath[MAX_PATH] = {};

    DWORD length = GetModuleFileNameW(
        nullptr, exePath, MAX_PATH);

    if (length == 0 || length >= MAX_PATH)
        return SoundPathResult::ExecutablePathError;

    // Keep the executable's directory.
    wchar_t* lastSlash = wcsrchr(exePath, L'\\');

    if (lastSlash == nullptr)
        return SoundPathResult::ExecutablePathError;

    *(lastSlash + 1) = L'\0';

    // Find config.ini beside the executable.
    wchar_t configPath[MAX_PATH] = {};

    if (wcscpy_s(configPath, MAX_PATH, exePath) != 0 ||
        wcscat_s(configPath, MAX_PATH, L"config.ini") != 0)
        return SoundPathResult::ConfigPathError;

    wchar_t configuredPath[MAX_PATH] = {};

    GetPrivateProfileStringW(
        L"Audio",
        key,
        L"",
        configuredPath,
        MAX_PATH,
        configPath);

    if (configuredPath[0] == L'\0')
        return SoundPathResult::ConfigKeyMissing;

    // Preserve absolute drive-letter and UNC paths.
    bool isAbsolute =
        (configuredPath[1] == L':' &&
         configuredPath[2] == L'\\') ||
        (configuredPath[0] == L'\\' &&
         configuredPath[1] == L'\\');

    errno_t copyResult;

    if (isAbsolute)
    {
        copyResult = wcscpy_s(output, outputSize, configuredPath);
    }
    else
    {
        copyResult = wcscpy_s(
            output, outputSize, exePath);

        if (copyResult == 0)
        {
            copyResult = wcscat_s(
                output, outputSize, configuredPath);
        }
    }

    if (copyResult != 0)
    {
        output[0] = L'\0';
        return SoundPathResult::PathTooLong;
    }

    // Verify that the resolved file exists.
    DWORD attributes = GetFileAttributesW(output);

    if (attributes == INVALID_FILE_ATTRIBUTES ||
        (attributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        output[0] = L'\0';
        return SoundPathResult::FileNotFound;
    }

    return SoundPathResult::Success;
}

// Play an already-resolved WAV path.
SoundPathResult PlayCallout(const wchar_t* filename)
{
    if (filename == nullptr || filename[0] == L'\0')
        return SoundPathResult::InvalidArgument;

    BOOL result = PlaySoundW(
        filename,
        nullptr,
        SND_FILENAME | SND_ASYNC | SND_NODEFAULT);

    if (!result)
        return SoundPathResult::PlaybackFailed;

    return SoundPathResult::Success;
}

// Resolve and play a configured sound.
SoundPathResult PlayConfiguredCallout(const wchar_t* key)
{
    wchar_t soundPath[MAX_PATH] = {};

    SoundPathResult result = GetSoundPath(
        key, soundPath, MAX_PATH);

    if (result != SoundPathResult::Success)
        return result;

    return PlayCallout(soundPath);
}

// Gets Error Code
const wchar_t* GetSoundPathResultMessage(SoundPathResult result)
{
    switch (result)
    {
    case SoundPathResult::Success:
        return L"Success";

    case SoundPathResult::InvalidArgument:
        return L"Invalid argument";

    case SoundPathResult::ExecutablePathError:
        return L"Could not resolve executable path";

    case SoundPathResult::ConfigPathError:
        return L"Could not build config.ini path";

    case SoundPathResult::ConfigKeyMissing:
        return L"Missing sound key in config.ini";

    case SoundPathResult::PathTooLong:
        return L"Sound path is too long";

    case SoundPathResult::FileNotFound:
        return L"Sound file not found";

    case SoundPathResult::PlaybackFailed:
        return L"Playback failed";

    default:
        return L"Unknown error";
    }
}