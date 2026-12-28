#include <windows.h>
#include <filesystem>
#include <string>
#pragma once

namespace fs = std::filesystem;

int AudioManager_Init();
int AudioManager_Shutdown();

void PlayCallout(const char* filename);

fs::path GetFilePath(const char* filename);

std::string GetConfiguredPath(const char* key);