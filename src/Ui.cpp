#include "../include/Ui.h"
#include "../include/Algorithme.h"
#include "../include/Application.h"

void FrameInspector(AppState* app, bool* win) {

    ApplyUnityStyle();
    if (!*win) return;

    ImGui::SetNextWindowPos(ImVec2(app->win[1].x, app->win[1].y), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(app->win[1].w, app->win[1].h), ImGuiCond_Always);

    ImGui::Begin("FRAME INSPECTOR", win);
    
    if (app->spriteCount == 0) {

        ImGui::TextDisabled("Aucune frame detectee. Cliquez sur l'image.");

    } else {

        if (ImGui::BeginTable("InspectorTable", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
            
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 30.0f);
            ImGui::TableSetupColumn("Apercu", ImGuiTableColumnFlags_WidthFixed, 50.0f);
            ImGui::TableSetupColumn("Dim.", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Pos.", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableHeadersRow();

            for (int i = 0; i < app->spriteCount; i++) {

                ImGui::TableNextRow();
                
                if (app->isPlaying && app->currentFrame == i) {
                    ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, IM_COL32(50, 180, 50, 100));
                }

                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%d", i);

                ImGui::TableSetColumnIndex(1);

                if (app->spriteBank[i].texture) {
                    ImGui::Image((ImTextureID)app->spriteBank[i].texture, ImVec2(40, 40));
                }

                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%dx%d", app->spriteBank[i].rect.w, app->spriteBank[i].rect.h);

                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%d,%d", app->spriteBank[i].rect.x, app->spriteBank[i].rect.y);
            }

            ImGui::EndTable();
        }
    }
    ImGui::End();
}

void SettingAnimation (AppState* app) {
    ApplyUnityStyle();
    ImGui::SetNextWindowPos(ImVec2(app->win[3].x, app->win[3].y), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(app->win[3].w, app->win[3].h), ImGuiCond_Always);
    ImGui::Begin("APERCU", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    
    if (app->spriteCount > 0 && app->currentFrame < app->spriteCount) {
        if (app->Bg.TexBg) 
            ImGui::Image((ImTextureID)app->Bg.TexBg, ImVec2(ImGui::GetWindowWidth(), ImGui::GetWindowHeight()));
        
        ImGui::SetCursorPos(ImVec2((float)app->Pos.x, (float)app->Pos.y)); 
        if (app->spriteBank[app->currentFrame].texture) {
            ImGui::Image((ImTextureID)app->spriteBank[app->currentFrame].texture, ImVec2((float)app->Size.x, (float)app->Size.y));
        }
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(app->win[4].x, app->win[4].y), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(app->win[4].w, app->win[4].h), ImGuiCond_Always);

    ImGui::Begin("SETTING", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::SliderInt("Position X", &app->Pos.x, 0, 800);
    ImGui::SliderInt("Position Y", &app->Pos.y, 0, 600);
    ImGui::SliderInt("Widht", &app->Size.x, 10, 500);
    ImGui::SliderInt("Heigth", &app->Size.y, 10, 500);
    ImGui::Separator();
    ImGui::Text("Total Frames: %d", app->spriteCount);
    ImGui::SliderInt("FPS", &app->fps, 1, 60);

    if (!app->isPlaying){
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));         
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.8f, 0.3f, 1.0f));  
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.5f, 0.1f, 1.0f)); 
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10000.0f);  
        if (ImGui::Button(app->isPlaying ? "STOP" : "PLAY")) app->isPlaying = !app->isPlaying;
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);
    } else {
        if (app->isPlaying) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.2f, 1.0f));         
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.1f, 0.3f, 1.0f));  
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.9f, 0.0f, 0.1f, 1.0f)); 
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10000.0f);    
            if (ImGui::Button(app->isPlaying ? "STOP" : "PLAY")) app->isPlaying = !app->isPlaying;
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(3);
        }
    }
    ImGui::End();
}

void SpriteSheetDetection (AppState* app, bool* win) {

    ApplyUnityStyle();

    if (!*win || !app->sheetTexture) return;

    ImGui::SetNextWindowPos(ImVec2(app->win[0].x, app->win[0].y), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(app->win[0].w, app->win[0].h), ImGuiCond_Always);

    if (ImGui::Begin("SPRITE SHEET", win)) {
        
        ImGui::BeginChild("ZoneImage", ImVec2(0,0), true, ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_AlwaysVerticalScrollbar);

            ImVec2 posImage = ImGui::GetCursorScreenPos(); 
            ImDrawList* drawList = ImGui::GetWindowDrawList();

            ImGui::Image((ImTextureID)app->sheetTexture, ImVec2((float)app->sheetSurface->w, (float)app->sheetSurface->h));

            for (int i = 0; i < app->spriteCount; i++) {
                ImVec2 r_min = ImVec2(posImage.x + app->spriteBank[i].rect.x, posImage.y + app->spriteBank[i].rect.y);
                ImVec2 r_max = ImVec2(r_min.x + app->spriteBank[i].rect.w, r_min.y + app->spriteBank[i].rect.h);
                drawList->AddRect(r_min, r_max, 0xFF00FF00, 0.0f, 0, 2.0f);
                char num[8]; 
                sprintf(num, "%d", i);
                drawList->AddText(r_min, 0xFFFFFFFF, num);
            }
 
            if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                ImVec2 mousePos = ImGui::GetIO().MousePos;
                int rx = (int)(mousePos.x - posImage.x);
                int ry = (int)(mousePos.y - posImage.y);

                if (rx >= 0 && rx < app->sheetSurface->w && ry >= 0 && ry < app->sheetSurface->h) {
                    
                    if (!app->isBackgroundSet) {
                        Uint32* p = (Uint32*)app->sheetSurface->pixels;
                        Uint32 col = p[ry * (app->sheetSurface->pitch / 4) + rx];
                        SDL_GetRGBA(col, SDL_GetPixelFormatDetails(app->sheetSurface->format), NULL, &app->bgR, &app->bgG, &app->bgB, NULL);
                        app->isBackgroundSet = true;
                    } else {
                        SDL_Rect b = DetectBox(app->sheetSurface, rx, ry, app->bgR, app->bgG, app->bgB, app->tolerance);
                        SDL_Rect p;
                        p.w = b.w;
                        p.h = b.h;
                            
                        
                        if (b.w > 0 && b.h > 0 && app->spriteCount < MAX_SPRITES) {
                            
                            SDL_Surface* temp = SDL_CreateSurface(b.w, b.h, SDL_PIXELFORMAT_RGBA8888);
                            SDL_BlitSurface(app->sheetSurface, &b, temp, NULL);
                            
                            Uint32* px = (Uint32*)temp->pixels;
                            for (int k = 0; k < temp->w * temp->h; k++) {
                                Uint8 r, g, bl, a;
                                SDL_GetRGBA(px[k], SDL_GetPixelFormatDetails(temp->format), NULL, &r, &g, &bl, &a);
                                if (abs((int)r - app->bgR) < app->tolerance && 
                                    abs((int)g - app->bgG) < app->tolerance && 
                                    abs((int)bl - app->bgB) < app->tolerance) {
                                    px[k] = 0x00000000;
                                }
                            }
                            app->surface[app->spriteCount] = SDL_CreateSurface(b.w, b.h, SDL_PIXELFORMAT_RGBA8888);
                            SDL_BlitSurface(temp, &p, app->surface[app->spriteCount], NULL); 
                            SDL_Texture* finalTex = SDL_CreateTextureFromSurface(app->renderer, temp);
                            SDL_SetTextureBlendMode(finalTex, SDL_BLENDMODE_BLEND);
                            app->spriteBank[app->spriteCount].texture = finalTex;
                            app->spriteBank[app->spriteCount].rect = b;
                            sprintf(app->spriteBank[app->spriteCount].name, "Sprite_%d", app->spriteCount);
                            app->spriteCount++;                         
                            SDL_DestroySurface(temp);
                        }
                    }
                }
            }
        ImGui::EndChild();
    }
    ImGui::End(); 
}

void SettingApp(AppState* app) {
    ImGui::Text("FENETRE FRAME INSPECTOR");
    ImGui::SliderInt("X.1", &app->win[1].x, 1, 1599);
    ImGui::SliderInt("Y.1", &app->win[1].y, 1, 899);
    ImGui::SliderInt("W.1", &app->win[1].w, 1, 1599);
    ImGui::SliderInt("H.1", &app->win[1].h, 1, 899);
    ImGui::Spacing();
    ImGui::Text("FENETRE CREATE ANIM");
    ImGui::SliderInt("X.2", &app->win[2].x, 1, 1599);
    ImGui::SliderInt("Y.2", &app->win[2].y, 1, 899);
    ImGui::SliderInt("W.2", &app->win[2].w, 1, 1599);
    ImGui::SliderInt("H.2", &app->win[2].h, 1, 899);
    ImGui::Spacing();
    ImGui::Text("FENETRE APERCU");
    ImGui::SliderInt("X.3", &app->win[3].x, 1, 1599);
    ImGui::SliderInt("Y.3", &app->win[3].y, 1, 899);
    ImGui::SliderInt("W.3", &app->win[3].w, 1, 1599);
    ImGui::SliderInt("H.3", &app->win[3].h, 1, 899);
    ImGui::Spacing();
    ImGui::Text("FENETRE SETTING");
    ImGui::SliderInt("X.4", &app->win[4].x, 1, 1599);
    ImGui::SliderInt("Y.4", &app->win[4].y, 1, 899);
    ImGui::SliderInt("W.4", &app->win[4].w, 1, 1599);
    ImGui::SliderInt("H.4", &app->win[4].h, 1, 899);
    ImGui::Spacing();
    ImGui::Text("FENETRE SPRITE SHEET");
    ImGui::SliderInt("X.5", &app->win[0].x, 1, 1599);
    ImGui::SliderInt("Y.5", &app->win[0].y, 1, 899);
    ImGui::SliderInt("W.5", &app->win[0].w, 1, 1599);
    ImGui::SliderInt("H.5", &app->win[0].h, 1, 899);
    ImGui::Spacing();

}


void Menu(AppState* app, bool* showSpriteSheet, bool* showInspector) {
    ApplyUnityStyle();
    if (ImGui::BeginMainMenuBar()) {
            if(ImGui::BeginMenu("Bibliotheque")) {
                if (app->libraryCount == 0) 
                ImGui::TextDisabled("(Vide)");

                for (int i = 0; i < app->libraryCount; i++) {

                    if (ImGui::Selectable(app->library[i].label)) {
                        LoadAnimationFromFile(app, app->library[i].label);
                    }
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Fenetres")) { 
                ImGui::MenuItem("Sprite Sheet (Selection)", NULL, showSpriteSheet); 
                ImGui::MenuItem("Frame Inspector (Details)", NULL, showInspector); 
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Parametre")) {
                SettingApp(app);
                ImGui::EndMenu();
            }
        ImGui::EndMainMenuBar();
    }
}

void EditAnimation (AppState* app, char* saveBuffer) {

    ApplyUnityStyle();
    ImGui::SetNextWindowPos(ImVec2(app->win[2].x, app->win[2].y), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(app->win[2].w, app->win[2].h), ImGuiCond_Always);

    ImGui::Begin("CREATION OF ANIMATION", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(20, 15));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 1.0f);     
    
    if (ImGui::Button("UPLOAD")) {
        OpenURL("https://www.bing.com/images/search?q=sprite+sheet+png");
    }

    ImGui::Spacing();
    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 305.0f);
    ImGui::InputText(" ", app->image, 64);
    ImGui::PopTextWrapPos();
    ImGui::SameLine();
    if (ImGui::Button("LOAD")) {
        if (app->sheetSurface) SDL_DestroySurface(app->sheetSurface);
        if (app->sheetTexture) SDL_DestroyTexture(app->sheetTexture);
        
        app->sheetSurface = IMG_Load(app->image);
        if(!app->sheetSurface) {
            app->sheetSurface = SDL_CreateSurface(200, 200, SDL_PIXELFORMAT_RGBA8888);
        }
        app->sheetTexture = SDL_CreateTextureFromSurface(app->renderer, app->sheetSurface); 
        app->spriteCount = 0; 
        app->isBackgroundSet = false;
    }

    ImGui::Spacing();
    ImGui::InputText("'", app->imageBg, 64);
    ImGui::SameLine();
    if (ImGui::Button("LOAD BG")) {
        if (app->Bg.TexBg) SDL_DestroyTexture(app->Bg.TexBg);
        app->Bg.TexBg = IMG_LoadTexture(app->renderer, app->imageBg);
    }
    
    ImGui::Spacing();
    ImGui::SliderInt("TOLERANCE", &app->tolerance, 0, 150); 

    ImGui::Spacing();
    ImGui::InputText("Nom Save", saveBuffer, 64);
    
    if (ImGui::Button("SAUVEGARDER")) {
        SaveToTxt(app, saveBuffer);
        RefreshLibrary(app);
    }

    ImGui::Spacing();
    int nb_Image ;
    ImGui::InputText("Number of sprite", app->nb_Buffer, 3);
    ImGui::InputText("Name of sprite", app->buffer, 12);
    nb_Image = atoi(app->nb_Buffer);
    if ((ImGui::Button("SAVE IMAGE"))) {

        SDL_SaveBMP(app->surface[nb_Image], app->buffer);
        
    }
    
    if (ImGui::Button("RESET ALL")) {
        app->isPlaying = false;
        app->currentFrame = 0;
        for(int i = 0; i < app->spriteCount; i++) 
        SDL_DestroyTexture(app->spriteBank[i].texture);
        app->spriteCount = 0;
    }

    if (ImGui::Button("RESET FOND")) app->isBackgroundSet = false;

    ImGui::Spacing();
    if (ImGui::Button("ASTUCE")) {
        OpenURL("https://youtu.be/tjT1MSPKjZE?si=7HTbEroSoX2xXhSc");
    }


    ImGui::PopStyleVar(2); 
    ImGui::End();
}
