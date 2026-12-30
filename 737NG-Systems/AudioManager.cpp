#include "AudioManager.h"
#include <iostream>
#include <unordered_map>
#include <filesystem>
#include <typeinfo>

namespace fs = std::filesystem;

#pragma comment(lib, "winmm.lib")

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

// things to add
// ma_sound_is_playing()
// ma_sound_init_from_file()
// ma_sound sound;
// ma_sound_start()
// ma_sound_stop()
// ma_sound_seek_to_pcm_frame(&sound, 0)
// ma_sound_uninit()

ma_result result;
ma_engine engine;
std::unordered_map<std::string, ma_sound> sounds;

fs::path configFile = GetFilePath("config.ini");

double volume = GetPrivateProfileIntA("Audio", "Volume", 50, configFile.string().c_str());

int notInitialisedSounds;

// preloading sounds to map
int AudioManager_PreloadSounds(const char* filename)
{
    auto [it, inserted] = sounds.try_emplace(filename);

    result = ma_sound_init_from_file(&engine, GetConfiguredPath(filename).c_str(), 0, NULL, NULL, &it->second);
    if (result != MA_SUCCESS) {
        std::cout << "\nWARNING: Failed to initialise sound \"" << filename << "\"\n" 
                  << "Error code: " << result << "\n\n";
        sounds.erase(it);
        notInitialisedSounds++;
        return result;
    }

    return result;
}

// initialise the audio manager
// returns 0 if both engine and sounds initialised
// returns -ve number for miniaudio errors
// returns +ve number for number of sounds not initialised
int AudioManager_Init()
{
    notInitialisedSounds = 0;

    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        std::cout << "Audio Engine error code " << result << "\n";
        return result;  // Failed to initialize the engine.
    }

    // volume controle 0 to 1
    ma_engine_set_volume(&engine, volume / 100);
    //std::cout << volume/100 << "\n";

    AudioManager_PreloadSounds("ApproachingMinimums");
    AudioManager_PreloadSounds("Minimums");
    AudioManager_PreloadSounds("TwentyFiveHundred");
    AudioManager_PreloadSounds("OneThousand");
    AudioManager_PreloadSounds("FiveHundred");
    AudioManager_PreloadSounds("FourHundred");
    AudioManager_PreloadSounds("ThreeHundred");
    AudioManager_PreloadSounds("TwoHundred");
    AudioManager_PreloadSounds("OneHundred");
    AudioManager_PreloadSounds("Fifty");
    AudioManager_PreloadSounds("Forty");
    AudioManager_PreloadSounds("Thirty");
    AudioManager_PreloadSounds("Twenty");
    AudioManager_PreloadSounds("Ten");
    
    if (notInitialisedSounds != 0)
        return notInitialisedSounds;

    else
        return result;
}

// uninitialises the sounds and the audio engine
// returns result
int AudioManager_Shutdown()
{
    if (result != MA_SUCCESS) {
        return result;
    }

    for (auto& [name, sound] : sounds)
    {
        ma_sound_uninit(&sound);
    }

    sounds.clear();

    //ma_sound_uninit(&sound);
    ma_engine_uninit(&engine);
    return result;
}

void AudioManager_PlaySound(const char* filename)
{
    auto it = sounds.find(filename);

    if (it == sounds.end())
        return;  // if file not in map

    //std::cout << filename << "\n";
    //std::string key = GetConfiguredPath(filename);
    //ma_engine_play_sound(&engine, key.c_str(), NULL);
    ma_sound_seek_to_pcm_frame(&it->second, 0);
    ma_sound_start(&it->second);
}

// stops ongoing playback and starts playback of specific file
void AudioManager_PlaySound(const char* filename, bool interrupt)
{
    auto it = sounds.find(filename);

    if (it == sounds.end())
        return;  // if file not in map
    
    if (interrupt)
        AudioManager_StopSound();
    
    ma_sound_seek_to_pcm_frame(&it->second, 0);
    ma_sound_start(&it->second);
}

// stops playback of specific file 
void AudioManager_StopSound(const char* filename)
{
    auto it = sounds.find(filename);

    if (it == sounds.end())
        return;  // if file not in map

    //std::string key = GetConfiguredPath(filename);
    ma_sound_stop(&it->second);
}

// stops playback of specific all file 
void AudioManager_StopSound()
{
    for (auto& [name, sound] : sounds)
    {
        if (ma_sound_is_playing(&sound) != MA_FALSE)
            ma_sound_stop(&sound);
    }
}


// returns true if any sound is playing
bool IsSoundPlaying()
{
    for (auto& [name, sound] : sounds) 
    {
        if (ma_sound_is_playing(&sound) != MA_FALSE)
            return true;
    }

    return false;
}

// returns true if any file is playing
bool IsSoundPlaying(const char* filename)
{
    auto it = sounds.find(filename);

    if (it == sounds.end())
        return false;
    
    if (ma_sound_is_playing(&it->second) != MA_FALSE)
            return true;

    return false;
}

// returns fullpath of a file
fs::path GetFilePath(const char* filename)
{
    //std::filesystem::path relative_path = filename;
    fs::path full_path = fs::weakly_canonical(filename);
    
    //std::cout << relative_path << "\n";
    //std::cout << typeid(relative_path).name() << "\n";
    
    //std::cout << full_path << "\n";
    //std::cout << typeid(full_path).name() << "\n";
    
    return full_path;
}

// returns file path of key read from config.ini
std::string GetConfiguredPath(const char* key) 
{
    char buffer[MAX_PATH];
    GetPrivateProfileStringA("Audio", key, "", buffer, MAX_PATH,configFile.string().c_str());
    return buffer;
}