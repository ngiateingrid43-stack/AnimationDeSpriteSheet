#include "../include/Application.h"

void InitAppState(AppState* app) {
    app->window = NULL;
    app->renderer = NULL;
    app->sheetSurface = NULL;
    app->sheetTexture = NULL;
    app->Pos = {50, 50};
    app->Size = {100, 100};
    app->Bg.TexBg = NULL;
    app->tolerance = 10;
    
    strncpy(app->image, "assets/Kingpin.png", 64);
    strncpy(app->imageBg, "assets/fond.png", 64);
    strncpy(app->nb_Buffer, "1", 3);  
    strncpy(app->buffer, "Image.png", 12);
    
    app->spriteCount = 0;
    app->libraryCount = 0;
    app->isBackgroundSet = false;
    
    color c; 
    app->bgR = c.r; app->bgG = c.g; app->bgB = c.b;

    app->isPlaying = false;
    app->currentFrame = 0;
    app->lastTime = 0;
    app->fps = 10;

    app->win[1].x = 1273;
    app->win[1].y = 20;
    app->win[1].w = 325;
    app->win[1].h = 834;
    app->win[2].x = 2;
    app->win[2].y = 21;
    app->win[2].w = 384;
    app->win[2].h = 834;
    app->win[3].x = 388;
    app->win[3].y = 21;
    app->win[3].w = 882;
    app->win[3].h = 614;
    app->win[4].x = 388;
    app->win[4].y = 637;
    app->win[4].w = 882;
    app->win[4].h = 218;
    app->win[0].x = 50;
    app->win[0].y = 50;
    app->win[0].w = 1000;
    app->win[0].h = 600;

}

void Clean(AppState* app) {
    for (int i = 1; i <= app->spriteCount; i++) {
        if (app->spriteBank[i].texture) SDL_DestroyTexture(app->spriteBank[i].texture);
    }
    
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    
    if (app->Bg.TexBg) SDL_DestroyTexture(app->Bg.TexBg);
    if (app->sheetTexture) SDL_DestroyTexture(app->sheetTexture);
    if (app->sheetSurface) SDL_DestroySurface(app->sheetSurface);
    if(app->spriteCount = 0) SDL_DestroySurface(app->surface[app->spriteCount]);
    for (int i = 0; i <= app->spriteCount - 1; i++) 
    SDL_DestroySurface(app->surface[app->spriteCount]);
    
    SDL_Quit();
}

void Present(AppState* app) {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app->renderer);
    SDL_RenderPresent(app->renderer);
}

void ApplyUnityStyle() {
    ImGuiStyle& style = ImGui::GetStyle();

    //Géométrie (Arrondis et tailles)
    style.WindowRounding    = 0.0f;  // Unity a des fenêtres carrées (sauf les popups)
    style.ChildRounding     = 0.0f;
    style.FrameRounding     = 2.0f;  // Légèrement arrondi pour les champs
    style.GrabRounding      = 2.0f;
    style.PopupRounding     = 2.0f;
    style.ScrollbarRounding = 0.0f;  // Scrollbars carrées
    style.TabRounding       = 2.0f;  
    
    // Espacement pour aérer l'interface comme dans Unity
    style.ItemSpacing       = ImVec2(8, 4); 
    style.FramePadding      = ImVec2(4, 3);

    //Couleurs
    ImVec4* colors = style.Colors;

    // 1. Texte
    colors[ImGuiCol_Text]                   = ImVec4(0.85f, 0.85f, 0.85f, 1.00f);
    colors[ImGuiCol_TextDisabled]           = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);

    // 2. Fenêtres et Fonds
    colors[ImGuiCol_WindowBg]               = ImVec4(0.22f, 0.22f, 0.22f, 1.00f); 
    colors[ImGuiCol_ChildBg]                = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
    colors[ImGuiCol_PopupBg]                = ImVec4(0.19f, 0.19f, 0.19f, 0.95f); // Un peu plus sombre

    // 3. Bordures et Séparateurs
    colors[ImGuiCol_Border]                 = ImVec4(0.13f, 0.13f, 0.13f, 1.00f); // Noir clair
    colors[ImGuiCol_BorderShadow]           = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_Separator]              = ImVec4(0.13f, 0.13f, 0.13f, 1.00f); // Ligne de séparation
    colors[ImGuiCol_SeparatorHovered]       = ImVec4(0.17f, 0.36f, 0.53f, 1.00f); // Bleu Unity au survol
    colors[ImGuiCol_SeparatorActive]        = ImVec4(0.17f, 0.36f, 0.53f, 1.00f);

    // 4. Titres de fenêtres
    colors[ImGuiCol_TitleBg]                = ImVec4(0.13f, 0.13f, 0.13f, 1.00f); // Très sombre
    colors[ImGuiCol_TitleBgActive]          = ImVec4(0.13f, 0.13f, 0.13f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed]       = ImVec4(0.13f, 0.13f, 0.13f, 1.00f);

    // 5. Champs de saisie (Input Fields)
    // C'est ici que ça ressemble à Unity : le champ est plus foncé que le fond (42, 42, 42)
    colors[ImGuiCol_FrameBg]                = ImVec4(0.16f, 0.16f, 0.16f, 1.00f); 
    colors[ImGuiCol_FrameBgHovered]         = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    colors[ImGuiCol_FrameBgActive]          = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);

    // 6. Boutons
    colors[ImGuiCol_Button]                 = ImVec4(0.0f, 0.2f, 0.0f, 1.00f); // (88, 88, 88)
    colors[ImGuiCol_ButtonHovered]          = ImVec4(0.40f, 0.0f, 0.40f, 1.00f); // (102, 102, 102)
    colors[ImGuiCol_ButtonActive]           = ImVec4(0.28f, 0.0f, 0.28f, 1.00f); // Click

    // 7. Onglets (Tabs) et Docking
    colors[ImGuiCol_Tab]                    = ImVec4(0.16f, 0.16f, 0.16f, 1.00f); // Inactif
    colors[ImGuiCol_TabHovered]             = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
    colors[ImGuiCol_TabActive]              = ImVec4(0.22f, 0.22f, 0.22f, 1.00f); // Actif (fond en la même couleur que la fenêtre)
    colors[ImGuiCol_TabUnfocused]           = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
    colors[ImGuiCol_TabUnfocusedActive]     = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
    
    // 8. Headers et Sélection (Le Bleu Unity)
    ImVec4 unityBlue                        = ImVec4(0.17f, 0.36f, 0.53f, 1.00f); // (44, 93, 135)
    
    colors[ImGuiCol_Header]                 = unityBlue;
    colors[ImGuiCol_HeaderHovered]          = ImVec4(0.20f, 0.40f, 0.60f, 1.00f);
    colors[ImGuiCol_HeaderActive]           = ImVec4(0.22f, 0.45f, 0.65f, 1.00f);

    // 9. Scrollbars et Resize
    colors[ImGuiCol_ScrollbarBg]            = ImVec4(0.4f, 0.13f, 0.13f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab]          = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered]   = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive]    = ImVec4(0.45f, 0.45f, 0.45f, 1.00f);
    colors[ImGuiCol_ResizeGrip]             = ImVec4(0.35f, 0.35f, 0.35f, 0.20f);
    colors[ImGuiCol_ResizeGripHovered]      = ImVec4(0.35f, 0.35f, 0.35f, 0.60f);
    colors[ImGuiCol_ResizeGripActive]       = unityBlue;
    
    // 10. Sélection de texte
    colors[ImGuiCol_TextSelectedBg]         = ImVec4(0.17f, 0.36f, 0.53f, 0.50f); // Bleu semi-transparent
    colors[ImGuiCol_CheckMark]              = ImVec4(0.85f, 0.85f, 0.85f, 1.00f); // Coche blanche
}

void SaveToTxt(AppState* app, const char* animName) {
    if (app->spriteCount == 0) return; 

    FILE* file = fopen("animations.sba", "a"); 
    if (!file) return; 

    fprintf(file, "ANIMATION: %s %d %d %d %d %d %d %s\n", 
        animName, app->spriteCount, app->fps, app->tolerance,
        app->bgR, app->bgG, app->bgB, app->image
    ); 

    for (int i = 0; i < app->spriteCount; i++) {
        fprintf(file, "FRAME: %d %d %d %d\n", 
            app->spriteBank[i].rect.x, app->spriteBank[i].rect.y, 
            app->spriteBank[i].rect.w, app->spriteBank[i].rect.h);
    }
    fprintf(file, "END_ANIM\n"); 
    fclose(file); 
}

void RefreshLibrary(AppState* app) {
    FILE* file = fopen("animations.sba", "r"); 
    if (!file) return; 

    app->libraryCount = 0; 
    char line[512]; 
    while (fgets(line, sizeof(line), file) && app->libraryCount < MAX_SAVED_ANIMS) {
        if (strncmp(line, "ANIMATION:", 10) == 0) { 
            int r, g, b;
            sscanf(line, "ANIMATION: %s %d %d %d %d %d %d %s", 
                   app->library[app->libraryCount].label, 
                   &app->library[app->libraryCount].frameCount, 
                   &app->library[app->libraryCount].fps,
                   &app->library[app->libraryCount].tolerance,
                   &r, &g, &b,
                   app->library[app->libraryCount].imagePath);
            app->libraryCount++; 
        }
    }
    fclose(file); 
}

void LoadAnimationFromFile(AppState* app, const char* targetName) {
    FILE* file = fopen("animations.sba", "r");
    if (!file) return;

    char line[512];
    bool found = false;
    
    // Reset actuel
    for(int i=0; i<app->spriteCount; i++) SDL_DestroyTexture(app->spriteBank[i].texture);
    app->spriteCount = 0;

    int lFps, lTol, lr, lg, lb;
    char lPath[128];

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "ANIMATION:", 10) == 0) {
            char cName[128];
            sscanf(line, "ANIMATION: %s %*d %d %d %d %d %d %s", 
                   cName, &lFps, &lTol, &lr, &lg, &lb, lPath);
            
            if (strcmp(cName, targetName) == 0) {
                found = true;
                app->fps = lFps;
                app->tolerance = lTol;
                app->bgR = (Uint8)lr; app->bgG = (Uint8)lg; app->bgB = (Uint8)lb;
                app->isBackgroundSet = true;
                
                if (strcmp(app->image, lPath) != 0) {
                    if (app->sheetTexture) SDL_DestroyTexture(app->sheetTexture);
                    if (app->sheetSurface) SDL_DestroySurface(app->sheetSurface);
                    strncpy(app->image, lPath, 64);
                    app->sheetSurface = IMG_Load(app->image);
                    if (!app->sheetSurface) app->sheetSurface = SDL_CreateSurface(200, 200, SDL_PIXELFORMAT_RGBA8888);
                    app->sheetTexture = SDL_CreateTextureFromSurface(app->renderer, app->sheetSurface);
                }
            } else {
                found = false;
            }
            continue;
        }

        if (found && strncmp(line, "FRAME:", 6) == 0) {
            int x, y, w, h;
            if (sscanf(line, "FRAME: %d %d %d %d", &x, &y, &w, &h) == 4) {
                SDL_Rect b = {x, y, w, h};
                
                SDL_Surface* t = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_RGBA8888);
                SDL_BlitSurface(app->sheetSurface, &b, t, NULL);

                Uint32* px = (Uint32*)t->pixels;
                for (int i = 0; i < t->w * t->h; i++) {
                    Uint8 r, g, bl, a;
                    SDL_GetRGBA(px[i], SDL_GetPixelFormatDetails(t->format), NULL, &r, &g, &bl, &a);
                    if (abs((int)r - app->bgR) < app->tolerance && 
                        abs((int)g - app->bgG) < app->tolerance && 
                        abs((int)bl - app->bgB) < app->tolerance) {
                        px[i] = 0;
                    }
                }

                app->spriteBank[app->spriteCount].texture = SDL_CreateTextureFromSurface(app->renderer, t);
                SDL_SetTextureBlendMode(app->spriteBank[app->spriteCount].texture, SDL_BLENDMODE_BLEND);
                app->spriteBank[app->spriteCount].rect = b;
                sprintf(app->spriteBank[app->spriteCount].name, "F_%d", app->spriteCount);
                app->spriteCount++;
                SDL_DestroySurface(t);
            }
        }
        
        if (found && strncmp(line, "END_ANIM", 8) == 0) break;
    }
    fclose(file);
}

void MovePositionSize(AppState* app, SDL_Event* ev) {
    switch (ev->key.key) {

        case SDLK_UP:
            app->Pos.y = app->Pos.y - 10; 
        break;

        case SDLK_DOWN:
            app->Pos.y = app->Pos.y + 10; 
        break;

        case SDLK_RIGHT:
            app->Pos.x = app->Pos.x + 10; 
        break;

        case SDLK_LEFT:
            app->Pos.x = app->Pos.x - 10; 
        break;

        case SDLK_SPACE:
            app->isPlaying = !app->isPlaying;
        break;

        case SDLK_Z:
            SDL_Event eventz;
            if(SDL_PollEvent(&eventz)) {
                switch (eventz.key.key) {
                    
                    case SDLK_KP_PLUS:
                        app->Size.y = app->Size.y + 10;
                        std::cout<<"hello";
                    break;
                    case SDLK_KP_MINUS:
                        app->Size.y = app->Size.y + 10;
                    break;
                
                }
            }
        break;  
        case SDLK_X:
            SDL_Event eventx;
            if(SDL_PollEvent(&eventx)) {
                switch (eventx.key.key) {
                case SDLK_KP_PLUS:
                    app->Size.x = app->Size.x + 10;
                break;
                case SDLK_KP_MINUS:
                    app->Size.x = app->Size.x + 10;
                break;
                }
            }
        break;  

    }
}
