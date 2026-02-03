#ifndef AI_H
#define AI_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../components/components.h"
#include "../components/map.h"
#include "../tools/hitboxManager.h"

typedef struct _Chemin{
    int d1;
    int d2;
    int score;
} Chemin;

void possibleMoves(Joueur* player, Map* map, int* directions);
int choix1(Joueur* player, Map* map, int* directions);
int choix2(Joueur* player, Map* map, int* directions);
int choix3(Joueur* player, Map* map);
int evaluateScore(int d);

extern int avancerBonus;
extern int reculerBonus;
extern int lateralBonus;
extern int attendreBonus;

#endif