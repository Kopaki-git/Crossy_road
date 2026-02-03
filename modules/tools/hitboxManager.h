#ifndef HITBOX_H
#define HITBOX_H

#include "../components/components.h"
#include "stdbool.h"

typedef enum _COLLISION_TYPE {
    COLLISION_NONE,
    COLLISION_FATAL,
    COLLISION_BLOCKING,
    COLLISION_LOG
} COLLISION_TYPE;

Coordonnees getBottomRightCorner(Obstacle *o);
bool playerInCollision(Joueur *j, Obstacle *o);
COLLISION_TYPE checkHitbox(Joueur *j, Obstacle *o, Route *r);

#endif