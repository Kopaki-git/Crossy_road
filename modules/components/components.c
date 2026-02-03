#include "components.h"
#include "../../settings/settings.h"
#include <stdlib.h>

// Crée un obstacle
Obstacle* createObstacle(OBSTACLE_TYPE type, Coordonnees* coos, Route* route){
    Obstacle *obstacle = malloc(sizeof(Obstacle));
    obstacle->type = type;
    obstacle->coos = coos;
    obstacle->route = route;
    return obstacle;
}

// Crée une route
Route *createRoute(ROUTE_TYPE type, int vitesse, int ligne){
    Route *route = malloc(sizeof(Route));
    route->type = type;
    route->vitesse = vitesse;
    route->ligne = ligne;

    return route;
}

// Crée des coordonnées
Coordonnees* createCoordonnees(int x, int y){
    Coordonnees* coos = malloc(sizeof(Coordonnees));
    coos->x = x;
    coos->y = y;
    return coos;
} 

Joueur* createJoueur(Coordonnees* coos){
    Joueur* joueur = malloc(sizeof(Joueur));
    joueur->coos = coos;
    return joueur;
}

int route2height(ROUTE_TYPE type){
    switch (type)
    {
    case TRAIN_TRACK:
        return trainHeight;
        break;
    
    case WATER:
        return waterHeight;
        break;
    case ROUTE:
        return routeHeight;
        break;
    default:
        return 0;
    }
}

int obstacle2width(OBSTACLE_TYPE type){
    switch (type) {
        case CAR:
            return carWidhth;
            break;
        case TRUCK:
            return truckWidth;
            break;
        case LOG:
            return logWidth;
            break;
        case TRAIN:
            return tgvWidth;
            break;
        case TREE:
            return treeWidth;
            break;
        default:
            return -1;
        }
        
}

int route2speed(ROUTE_TYPE type){
    switch (type)
    {
    case TRAIN_TRACK:
        return trainSpeed;
        break;
    case WATER:
        return waterSpeedMin + (rand() % (waterSpeedMax - waterSpeedMin + 1));
        break;
    case ROUTE:
        return routeSpeedMin + (rand() % (routeSpeedMax - routeSpeedMin + 1));
        break;
    default:
        return 0;
    }
}