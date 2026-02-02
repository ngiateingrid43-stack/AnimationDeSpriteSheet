#include "../include/Utils.h"
#include "../include/Application.h" 
#include "../include/Ui.h"
#include "../include/Algorithme.h"

int main(int argc, char** argv) {
    // Initialisation SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return -1;
    }

    int w, h;
    
    AppState app;
    InitAppState(&app); 

    // Création fenêtre
    app.window = SDL_CreateWindow("SpriteBox", 1600, 900, SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED);

    SDL_GetWindowSize (app.window, &w, &h);

    app.renderer = SDL_CreateRenderer(app.window, NULL);
  
    // Initialisation ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;  
    ImGui_ImplSDL3_InitForSDLRenderer(app.window, app.renderer);
    ImGui_ImplSDLRenderer3_Init(app.renderer);

    // Chargement Assets
    SDL_Surface* icon = IMG_Load("assets/icone.jpg");
    if (icon) { SDL_SetWindowIcon(app.window, icon); SDL_DestroySurface(icon); }

    app.sheetSurface = IMG_Load(app.image);
    if (!app.sheetSurface) {
        std::cout <<"Attention: Image par defaut introuvable, creation surface vide.\n";
        app.sheetSurface = IMG_Load("assets/erro.png");
    }
    app.sheetTexture = SDL_CreateTextureFromSurface(app.renderer, app.sheetSurface);  
    app.Bg.TexBg = IMG_LoadTexture(app.renderer, app.imageBg);

    RefreshLibrary(&app); 

    // Variables de boucle
    bool running = true;
    bool showSpriteSheet = false;
    bool showInspector = true;

    char saveBuffer[64] = "Anim_01";
    color fond = {0, 0, 0, 255};
    Uint64 derniertemps = SDL_GetTicks() ;
    SDL_Event ev;

    while (running) {
        
        while (SDL_PollEvent(&ev)) {
            ImGui_ImplSDL3_ProcessEvent(&ev);
            if (ev.type == SDL_EVENT_QUIT) running = false;
            MovePositionSize(&app, &ev);
        }

        // Début frame ImGui
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // Affichage des fenêtres 
        Menu(&app, &showSpriteSheet, &showInspector);
        
        EditAnimation(&app, saveBuffer);
        SettingAnimation(&app);
        
        SpriteSheetDetection(&app, &showSpriteSheet);
        FrameInspector(&app, &showInspector);

        // Logique Animation
        if (app.isPlaying && app.spriteCount > 0) {
            Uint64 now = SDL_GetTicks();
            if (now - app.lastTime > (Uint64)(1000 / app.fps)) {
                app.currentFrame = (app.currentFrame + 1) % app.spriteCount;
                app.lastTime = now;
            }
        }

        // Rendu
        Uint64 Now = SDL_GetTicks();
        if( Now - derniertemps >= 1000 ) {
            
            fond.r = (fond.r + 1) % 255;
            fond.b = (fond.b + 5) % 255;
            fond.g = (fond.g + 2) % 255;
            derniertemps = Now;            
        }



        SDL_SetRenderDrawColor(app.renderer, fond.r, fond.g, fond.b, 230);
        SDL_RenderClear(app.renderer);
    
        Present(&app);
    }

    Clean(&app);
    
    return 0;
}