#include <windows.h>
#pragma once

// Return code
enum class SoundPathResult
{
    Success,
    InvalidArgument,
    ExecutablePathError,
    ConfigPathError,
    ConfigKeyMissing,
    PathTooLong,
    FileNotFound,
    PlaybackFailed
};

SoundPathResult PlayCallout(const wchar_t* filename);
SoundPathResult GetSoundPath(const wchar_t* key, wchar_t* output, DWORD outputSize);
SoundPathResult PlayConfiguredCallout(const wchar_t* key);
const wchar_t* GetSoundPathResultMessage(SoundPathResult result);