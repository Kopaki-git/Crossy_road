#ifndef SDL_RESSOURCES_H
#define SDL_RESSOURCES_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

extern SDL_Window *window;
extern SDL_Renderer *renderer;
extern SDL_Surface *background_surface;
extern SDL_Texture *road_Texture;
extern SDL_Surface *spriteSurface;
extern SDL_Texture *spriteTexture;
extern SDL_Surface *objectSurface;
extern SDL_Texture *objectTexture;
extern SDL_Surface *deathSurface;
extern SDL_Texture *deathTexture;
extern TTF_Font* Sans;

void initSDL(void);

#endif