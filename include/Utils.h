#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "../imgui/imgui.h"
#include "../imgui/backends/imgui_impl_sdl3.h"
#include "../imgui/backends/imgui_impl_sdlrenderer3.h"
#include <iostream>
#include <cstdio>
#include <cstdlib> // Pour malloc, free, abs
#include <cstring> // Pour strncpy, strcmp, memset

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

#define MAX_SPRITES 500
#define MAX_SAVED_ANIMS 1000

struct AppState; 

// Structure d'un sprite (Données brutes)
struct Sprite {
    SDL_Texture* texture;
    SDL_Rect rect;
    char name[64];
};

// Couleur simple
struct color {
    Uint8 r, g, b, a;
};

// Structure fichier
struct SavedAnim {
    char label[128];
    int frameCount;
    int fps;
    int tolerance;
    Uint8 bgR, bgG, bgB;
    char imagePath[128]; 
};

struct Background {
    SDL_Texture* TexBg;
};

struct Vector4D
{
    int x, y, w, h;
};


// Helper simple
inline void OpenURL(const char* url) {
#ifdef _WIN32
    ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
#else
    char cmd[256];
    sprintf(cmd, "xdg-open %s", url);
    system(cmd);
#endif
}