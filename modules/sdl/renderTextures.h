#ifndef RENDER_TEXTURES_H
#define RENDER_TEXTURES_H

#include <SDL2/SDL.h>
#include "texture_defs.h"
#include "../components/map.h"
#include "../../settings/settings.h"

void renderRoad(SDL_Renderer *renderer, SDL_Texture *road_texture, MapParent *r, SDL_Rect *tileRenderer);

void renderObject(SDL_Renderer *renderer, SDL_Texture *objectTexture, MapChild *c);
#endif