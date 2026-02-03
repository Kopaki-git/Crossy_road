#ifndef MAP_H
#include "components.h"
#include <stdbool.h>

#define MAP_H

typedef struct _MapChild {
    Obstacle *element;
    struct _MapChild *next;
    struct _MapChild *prev;
} MapChild;

typedef struct _MapParent {
    Route *element;
    MapChild *firstChild;       
    MapChild *lastChild;    
    struct _MapParent *next;
    struct _MapParent *prev;  
    int childCount;   
} MapParent;

typedef struct _Map {
    MapParent *firstRoute;
    MapParent *lastRoute;
    int routeCount;
} Map;

//Fonctions
Map *createMap(void);
MapParent* createParent(Route *r);
MapChild *createChild(Obstacle *o);
void appendChild(MapParent *p, MapChild *c);
void removeFirstParent(Map *m);
int isMapEmpty(Map *m);
void appendParent(Map *m, MapParent *p);
void updatePosition(Map* map);
void spawnVehicule(Map* map);
void spawnLogs(MapParent *route);
int determineLogGroupSize();
void spawnVehiclesOrTrains(MapParent *route);
bool canSpawnObstacle(MapParent *route, OBSTACLE_TYPE type, double probaSpawn);
double randomProba(void);
ROUTE_TYPE randomRoute(void);
Map *generateMap(Map *m, int n);
void genererPositionArbres(int *output, int N, int M);
void spawnTree(MapParent* route);
void ajouterArbresAleatoires(MapParent* route, int windowWidth);
void updateObstacleCoordinates(Map *map);
Map *generateMapTerminal(Map *m);
Map* copyMap(Map* m);
void deleteMap(Map* m);

#endif