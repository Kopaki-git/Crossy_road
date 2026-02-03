#include "../../settings/settings.h"
#include "../components/components.h"
#include "stdbool.h"
#include "hitboxManager.h"
#include <stdlib.h>
#include <stdio.h>

//recupère le point en bas à droite de l'obstacle pour générer sa hitbox avec le point haut gauche (coord x,y)
Coordonnees getBottomRightCorner(Obstacle *o){
    const int x = o->coos->x;
    const int y = o->coos->y;

    Coordonnees bottomRightCorner;
    switch(o->type){
        case CAR:
        bottomRightCorner.x = x + carWidhth;
        bottomRightCorner.y = y + carHeight;
        break;

        case TRAIN:
        bottomRightCorner.x = x + tgvWidth;
        bottomRightCorner.y = y + tgvHeight;
        break;

        case TRUCK:
        bottomRightCorner.x = x + truckWidth;
        bottomRightCorner.y = y + truckHeight;
        break;

        case LOG:
        bottomRightCorner.x = x + logWidth;
        bottomRightCorner.y = y + logHeight;
        break;

        case TREE:
        bottomRightCorner.x = x + treeWidth;
        bottomRightCorner.y = y + treeHeight;
        break;
    }

    return bottomRightCorner;
}

//regarde simplement si le joueur touche un obstacle, pour hitbox voir plus bas
bool playerInCollision(Joueur *j, Obstacle *o){
    Coordonnees playerBottomRightCorner = {j->coos->x+ player_width - 15 , j->coos->y+player_height - 15};
    Coordonnees playerTopLeftCorner = *(j->coos);

    Coordonnees obstacleTopLeftCorner = *(o->coos);
    Coordonnees obstacleBottomRightCorner = getBottomRightCorner(o);

    //les objets sont séparés horizontalement
    if (playerBottomRightCorner.x < obstacleTopLeftCorner.x || obstacleBottomRightCorner.x < playerTopLeftCorner.x){
        return false;
    }

    //les objets sont séparés verticalement
    if(playerBottomRightCorner.y < obstacleTopLeftCorner.y || obstacleBottomRightCorner.y < playerTopLeftCorner.y){
        return false;
    }

    return true;
}

/*
Cette fonction détermine le type d'interaction entre le joueur et un obstacle en fonction du type d'obstacle et du type de route.

Types de collisions:
 - COLLISION_FATAL: collision mortelle (véhicules, eau sans rondin)
 - COLLISION_BLOCKING: collision qui bloque le mouvement (arbres)
 - COLLISION_LOG: collision avec un rondin sur lequel le joueur peut se déplacer
 - COLLISION_NONE: pas de collision

 /!\ en général la route n'est pas obligatoire -> mettre NULL à la place SAUF pour cas où le joueur est sur une route de type WATER pour voir s'il nage ou marche sur rondin
*/

COLLISION_TYPE checkHitbox(Joueur *j, Obstacle *o, Route *r) {
    bool isPlayerInCollision = playerInCollision(j, o);
    
    //printf("Checking collision with obstacle type: %d at position (%d,%d)\n", 
          // o->type, o->coos->x, o->coos->y);

    // Rondins en premier
    if(o->type == LOG) {
        if(isPlayerInCollision) {
            //printf("Player is on LOG\n");
            return COLLISION_LOG;
        }
        return COLLISION_NONE;
    }

    // Véhicules
    if(o->type == CAR || o->type == TRUCK || o->type == TRAIN) {
        if(isPlayerInCollision) {
            return COLLISION_FATAL;
        }
        return COLLISION_NONE;
    }

    // Arbres
    if(o->type == TREE) {
        if(isPlayerInCollision) {
            return COLLISION_BLOCKING;
        }
        return COLLISION_NONE;
    }

    // Test de l'eau (seulement si on n'est sur aucun obstacle)
    if(r != NULL && r->type == WATER && !isPlayerInCollision) {
        //printf("Checking water collision\n");
        return COLLISION_FATAL;
    }

    return COLLISION_NONE;
}
