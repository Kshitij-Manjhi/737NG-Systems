#include "AudioManager.h"
#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <mmsystem.h>

#include <filesystem>
#include <typeinfo>

namespace fs = std::filesystem;

#pragma comment(lib, "winmm.lib")

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

ma_result result;
ma_engine engine;

fs::path configFile = GetFilePath("config.ini");

double volume = GetPrivateProfileIntA("Audio", "Volume", 50, configFile.string().c_str());

int AudioManager_Init()
{
    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        return result;  // Failed to initialize the engine.
    }

    // volume controle 0 to 1
    ma_engine_set_volume(&engine,volume/100);
    //std::cout << volume/100 << "\n";

    return result;
}

int AudioManager_Shutdown()
{
    if (result != MA_SUCCESS) {
        return result;
    }
    ma_engine_uninit(&engine);

    return result;
}

void PlayCallout(const char* filename)
{
    //std::cout << filename << "\n";
    std::string key = GetConfiguredPath(filename);
    ma_engine_play_sound(&engine, key.c_str(), NULL);
}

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

std::string GetConfiguredPath(const char* key) 
{
    char buffer[MAX_PATH];
    GetPrivateProfileStringA("Audio", key, "", buffer, MAX_PATH,configFile.string().c_str());
    return buffer;
}