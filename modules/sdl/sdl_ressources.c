#include "sdl_ressources.h"
#include "stdio.h"
#include "stdlib.h"
#include "../../settings/settings.h"

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Surface *background_surface = NULL;
SDL_Texture *road_Texture = NULL;
SDL_Surface *spriteSurface = NULL;
SDL_Texture *spriteTexture = NULL;
SDL_Surface *objectSurface = NULL;
SDL_Texture *objectTexture = NULL;
SDL_Surface *deathSurface = NULL;
SDL_Texture *deathTexture = NULL;
TTF_Font* Sans = NULL;


void initSDL(void){
    if (SDL_Init(SDL_INIT_EVERYTHING))
    { // initialise tout
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s", SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    { // initialise les images
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s", IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    // Use the global variables instead of creating local ones
    window = SDL_CreateWindow("crossy window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              windowWidth, windowHeight, SDL_WINDOW_SHOWN);
    if (!window)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
        exit(-1);
    }

    background_surface = IMG_Load("./images/crossy_roads.png");
    if (!background_surface)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite surface init: %s", IMG_GetError());
        exit(-1);
    }

    road_Texture = SDL_CreateTextureFromSurface(renderer, background_surface);
    if (!road_Texture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite texture init: %s", SDL_GetError());
        exit(-1);
    }

    spriteSurface = IMG_Load("./images/crossy_chicken.png");
    if (!spriteSurface)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite surface init: %s", IMG_GetError());
        exit(-1);
    }

    spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
    if (!spriteTexture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in sprite texture init: %s", SDL_GetError());
        exit(-1);
    }
    
    objectSurface = IMG_Load("./images/crossy_objects.png");
    if (!objectSurface) // Fixed: was checking spriteSurface
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object surface init: %s", IMG_GetError());
        exit(-1);
    }

    objectTexture = SDL_CreateTextureFromSurface(renderer, objectSurface);
    if (!objectTexture) // Fixed: was checking spriteTexture
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object texture init: %s", SDL_GetError());
        exit(-1);
    }

    deathSurface = IMG_Load("./images/death screen.png");
    if (!deathSurface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object surface init: %s", IMG_GetError());
        exit(-1);
    }
    
    deathTexture = SDL_CreateTextureFromSurface(renderer, deathSurface);
    if (!deathTexture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in object texture init: %s", SDL_GetError());
        exit(-1);
    }

    //affichage dynamique score
    if (TTF_Init() == -1) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in TTF init: %s", TTF_GetError());
        exit(-1);
    }
    Sans = TTF_OpenFont("./modules/ttf/LH.ttf", 13);
    if (!Sans) {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error loading font: %s", TTF_GetError());
    exit(-1);
}
    //
}