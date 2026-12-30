#pragma once
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

// initialise the audio manager
// returns 0 if both engine and sounds initialised
// returns -ve number for miniaudio errors
// returns +ve number for number of sounds not initialised
int AudioManager_Init();

// uninitialises the sounds and the audio engine
// returns result
int AudioManager_Shutdown();

// starts playback of specific file
void AudioManager_PlaySound(const char* filename);

// stops ongoing playback and starts playback of specific file
void AudioManager_PlaySound(const char* filename, bool interrupt);


// stop playback of all file
void AudioManager_StopSound();

// stop playback of specific file
void AudioManager_StopSound(const char* filename);


// returns true if any file is playing
bool IsSoundPlaying();

// returns true if specific file is playing
bool IsSoundPlaying(const char* filename);

// returns fullpath of a file
fs::path GetFilePath(const char* filename);

// returns file path of key read from config.ini
std::string GetConfiguredPath(const char* key);