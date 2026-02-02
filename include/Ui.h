#pragma once
#include "Utils.h"
#include "Application.h"

void EditAnimation (AppState* app, char* saveBuffer);

void SettingAnimation (AppState* app);

void FrameInspector(AppState* app, bool* win);

void SpriteSheetDetection (AppState* app, bool* win);

void SettingApp(AppState* app);

void Menu(AppState* app, bool* showSpriteSheet, bool* showInspector);
