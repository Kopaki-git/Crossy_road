#include "texture_defs.h"
#include "../../settings/settings.h"
#include "sdl_ressources.h"

//Textures routes
SDL_Rect grass;
SDL_Rect railroad;
SDL_Rect water;
SDL_Rect road;

//Textures objets
SDL_Rect train;
SDL_Rect right_blue_car;
SDL_Rect left_blue_car;
SDL_Rect right_red_car;
SDL_Rect left_red_car;
SDL_Rect right_truck;
SDL_Rect left_truck;
SDL_Rect log_texture;
SDL_Rect tree;

//texture de death screen
SDL_Rect death;
SDL_Rect endscreen;

void initTextureDefinitions(void){
        // ------------------------------------Découpe texture route------------------------------------
        grass.x = 0;
        grass.y = 95;
        grass.h = 120;
        grass.w = windowWidth;
    
        railroad.x = 0;
        railroad.y = 240;
        railroad.h = 120;
        railroad.w = windowWidth;
    
        water.x = 0;
        water.y = 390;
        water.h = 120;
        water.w = windowWidth;
    
        road.x = 0;
        road.y = 570;
        road.h = 120;
        road.w = windowWidth;
        //---------------------------------------------------------------------------------------------
        //----------------------------------Découpe texture objets-------------------------------------
        //
        train.x = 180;
        train.y=240;
        train.h=90;
        train.w=210;
    
        ///voiture
        right_blue_car.x=330;
        right_blue_car.y = 590;
        right_blue_car.h=75;
        right_blue_car.w=85;
    
        left_blue_car.x = 445;
        left_blue_car.y=590;
        left_blue_car.h=75;
        left_blue_car.w=80;
        
        SDL_Rect right_red_car;
        right_red_car.x=70;
        right_red_car.y =590;
        right_red_car.h=75;
        right_red_car.w=85;
    
        SDL_Rect left_red_car;
        left_red_car.x = 185;
        left_red_car.y=590;
        left_red_car.h=90;
        left_red_car.w=80;
        /////
    
        //camion qui va vers la droite
        right_truck.x=83;
        right_truck.y=700;
        right_truck.h=55;
        right_truck.w=170;
    
        left_truck.x=350;
        left_truck.y=700;
        left_truck.h=55;
        left_truck.w=170;
    
        log_texture.x= 390;
        log_texture.y= 420;
        log_texture.h=70;
        log_texture.w= 95;
        //
        tree.x = 260;
        tree.y = 100;
        tree.h= 75;
        tree.w= 60;
        //
        // texture boite de mort
        death.x=0;
        death.y=0;
        death.h=50;
        death.w=600;
        //
        endscreen.x=0;
        endscreen.y=0;
        endscreen.w=680;
        endscreen.h=200;
        //
}