#pragma once
#include "Utils.h"

struct AppState {
    SDL_Window* window;
    SDL_Renderer* renderer;
    
    SDL_Surface* sheetSurface;
    SDL_Surface* surface[500];
    SDL_Texture* sheetTexture;
    
    SDL_Point Pos;
    SDL_Point Size;
    Background Bg;
    int tolerance;
    
    Vector4D win[5];

    char image[64];    
    char imageBg[64];
    char nb_Buffer[3];
    char buffer[12];


    // Tableaux statiques (C-Style)
    Sprite spriteBank[MAX_SPRITES];
    int spriteCount;

    SavedAnim library[MAX_SAVED_ANIMS];
    int libraryCount;

    bool isBackgroundSet;
    Uint8 bgR, bgG, bgB;
    
    bool isPlaying;
    int currentFrame;
    Uint64 lastTime;
    int fps;
};

// Fonctions globales
void ApplyUnityStyle();
void Clean(AppState* app);
void Present(AppState* app);
void SaveToTxt(AppState* app, const char* animName);
void RefreshLibrary(AppState* app);
void LoadAnimationFromFile(AppState* app, const char* targetName);
void InitAppState(AppState* app); 
void MovePositionSize(AppState* app, SDL_Event* ev);
