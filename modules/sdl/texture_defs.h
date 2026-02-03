#ifndef TEXTURE_DEFS_H
#define TEXTURE_DEFS_H

#include <SDL2/SDL.h>

//Textures routes
extern SDL_Rect grass;
extern SDL_Rect railroad;
extern SDL_Rect water;
extern SDL_Rect road;

//Textures objets
extern SDL_Rect train;
extern SDL_Rect right_blue_car;
extern SDL_Rect left_blue_car;
extern SDL_Rect right_red_car;
extern SDL_Rect left_red_car;
extern SDL_Rect right_truck;
extern SDL_Rect left_truck;
extern SDL_Rect log_texture;
extern SDL_Rect tree;
//
extern SDL_Rect death;
extern SDL_Rect endscreen;

//Initialise toutes les textures 
void initTextureDefinitions(void);

#endif