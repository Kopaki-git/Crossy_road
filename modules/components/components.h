#ifndef COMPONENTS_H
#define COMPONENTS_H

typedef enum _ROUTE_TYPE {
    TRAIN_TRACK, //=0
    ROUTE, //=1
    WATER, //=2
    GRASS //=3
} ROUTE_TYPE;

typedef enum _OBSTACLE_TYPE {
    CAR, //=0
    TRUCK, //=1
    LOG, //=2
    TRAIN, //=3
    TREE //=4
} OBSTACLE_TYPE;


typedef struct _Coordonnees{
    int x;
    int y;
} Coordonnees;

typedef struct _Joueur{
    Coordonnees* coos;
} Joueur;

typedef struct _Route{
    ROUTE_TYPE type;
    int vitesse;
    int ligne;
} Route;

typedef struct _Obstacle{
    OBSTACLE_TYPE type;
    Coordonnees* coos;
    Route* route;
} Obstacle;

Obstacle* createObstacle(OBSTACLE_TYPE type, Coordonnees* coos, Route* route);
Route *createRoute(ROUTE_TYPE type, int vitesse, int ligne);
Coordonnees* createCoordonnees(int x, int y);
Joueur* createJoueur(Coordonnees* coos);
int route2height(ROUTE_TYPE type);
int obstacle2width(OBSTACLE_TYPE type);
int route2speed(ROUTE_TYPE type);

#endif 