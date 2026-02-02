#include "../include/Algorithme.h"
#include <cstdlib>
#include <cmath>

bool IsBackground(SDL_Surface* s, int x, int y, Uint8 br, Uint8 bg, Uint8 bb, int tolerance) {
    if (x < 0 || y < 0 || x >= s->w || y >= s->h) return true;
    
    Uint8 r, g, b, a;
    Uint32* p = (Uint32*)s->pixels;
    // Accès pixel sécurisé
    SDL_GetRGBA(p[y * (s->pitch / 4) + x], SDL_GetPixelFormatDetails(s->format), NULL, &r, &g, &b, &a);

    if (a < 10) return true; // Transparent = fond

    if (abs((int)r - br) < tolerance && 
        abs((int)g - bg) < tolerance && 
        abs((int)b - bb) < tolerance) {
        return true;
    }
    return false;
}

SDL_Rect DetectBox(SDL_Surface* s, int sx, int sy, Uint8 br, Uint8 bg, Uint8 bb, int tolerance) {
    // 1. Vérif immédiate
    if (IsBackground(s, sx, sy, br, bg, bb, tolerance)) 
        return { 0,0,0,0 };

    int minX = sx, maxX = sx, minY = sy, maxY = sy;

    // 2. ALLOCATION DYNAMIQUE MANUELLE (Remplacement du vector)
    // La taille max possible de la pile est le nombre total de pixels.
    // On alloue cela sur le tas (heap) pour éviter le Stack Overflow.
    long maxPixels = s->w * s->h;
    SDL_Point* stack = (SDL_Point*)malloc(maxPixels * sizeof(SDL_Point));
    
    int stackTop = 0; // Index du haut de la pile
    stack[stackTop++] = { sx, sy }; // Push initial

    // 3. Tableau de visite
    bool* visited = (bool*)calloc(maxPixels, sizeof(bool));
    if (!visited) {
        free(stack);
        return {0,0,0,0};
    }

    visited[sy * s->w + sx] = true;

    // 4. Boucle Flood Fill
    while (stackTop > 0) {
        // Pop
        SDL_Point curr = stack[--stackTop];

        // Mise à jour des bornes
        if (curr.x < minX) minX = curr.x; 
        if (curr.x > maxX) maxX = curr.x;
        if (curr.y < minY) minY = curr.y; 
        if (curr.y > maxY) maxY = curr.y;

        // Voisins (8 directions)
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;

                int nx = curr.x + dx;
                int ny = curr.y + dy;

                if (nx >= 0 && nx < s->w && ny >= 0 && ny < s->h) {
                    long index = ny * s->w + nx;
                    
                    if (!visited[index] && !IsBackground(s, nx, ny, br, bg, bb, tolerance)) {
                        visited[index] = true;
                        // Push
                        stack[stackTop++] = { nx, ny };
                    }
                }
            }
        }
    }
    
    // 5. Nettoyage mémoire manuelle
    free(visited);
    free(stack);

    return { minX, minY, maxX - minX + 1, maxY - minY + 1 };
}