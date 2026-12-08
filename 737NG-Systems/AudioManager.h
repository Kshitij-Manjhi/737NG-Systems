#include <windows.h>
#pragma once

void PlayCallout(const wchar_t* filename);
void GetSoundPath(const wchar_t* key, wchar_t* output, DWORD outputSize);
void PlayConfiguredCallout(const wchar_t* key);