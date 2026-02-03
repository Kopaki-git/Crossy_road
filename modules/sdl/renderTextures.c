#include "renderTextures.h"

void renderRoad(SDL_Renderer *renderer, SDL_Texture *road_texture, MapParent *r, SDL_Rect *tileRenderer)
{
    SDL_Rect sourceTile;

    // Sélection de la texture appropriée selon le type de route
    switch (r->element->type)
    {
    case GRASS:
        sourceTile = grass;
        break;
    case TRAIN_TRACK:
        sourceTile = railroad;
        break;
    case WATER:
        sourceTile = water;
        break;
    case ROUTE:
        sourceTile = road;
        break;
    default:
        // Si aucun type reconnu, on utilise l'herbe par défaut
        sourceTile = grass;
        break;
    }

    SDL_RenderCopy(renderer, road_texture, &sourceTile, tileRenderer);
}

void renderObject(SDL_Renderer *renderer, SDL_Texture *objectTexture, MapChild *c)
{

    SDL_Rect sourceObject;
    SDL_Rect sourceTile;

    sourceObject.x = c->element->coos->x;
    sourceObject.y = c->element->coos->y;

    switch (c->element->type)
    {
    case CAR:
        sourceObject.h = carHeight;
        sourceObject.w = carWidhth;

        if (c->element->route->vitesse > 0) // vitesse positive la voiture va de droite a gauche
        {
            sourceTile = right_blue_car;
        }
        else
        {
            sourceTile = left_blue_car;
        }
        break;
    case TRAIN:
        sourceObject.h = tgvHeight;
        sourceObject.w = tgvWidth;
        sourceTile = train;
        break;
    case LOG:
        sourceObject.h = logHeight;
        sourceObject.w = logWidth;
        sourceTile = log_texture;
        break;
    case TREE:
        sourceObject.h = treeHeight;
        sourceObject.w = treeWidth;
        sourceTile = tree;
        break;
    case TRUCK:
        sourceObject.h = truckHeight;
        sourceObject.w = truckWidth;
        if (c->element->route->vitesse > 0) // vitesse positive la voiture va de droite a gauche
        {
            sourceTile = right_truck;
        }
        else
        {
            sourceTile = left_truck;
        }
        break;
    }

    SDL_RenderCopy(renderer, objectTexture, &sourceTile, &sourceObject);
}