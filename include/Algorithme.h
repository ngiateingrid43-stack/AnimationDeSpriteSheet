#pragma once
#include "Utils.h"
#include "Application.h"

bool IsBackground(SDL_Surface* s, int x, int y, Uint8 br, Uint8 bg, Uint8 bb, int tolerance);
SDL_Rect DetectBox(SDL_Surface* s, int sx, int sy, Uint8 br, Uint8 bg, Uint8 bb, int tolerance);
void CreateTextureSprite(AppState* app, SDL_Event* ev);