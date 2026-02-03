#include "../modules/components/map.h"
#include "../modules/components/components.h"
#include "../settings/settings.h"
#include "../modules/ai/ai.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void test_createMap(void) {
    printf("Test createMap...\n");
    Map *map = createMap();
    assert(map != NULL);
    assert(map->firstRoute == NULL);
    assert(map->lastRoute == NULL);
    assert(map->routeCount == 0);
    free(map);
}

void test_createParent(void) {
    printf("Test createParent...\n");

    Route *route = createRoute(0,1,1);

    MapParent *parent = createParent(route);

    assert(parent != NULL);
    assert(parent->element == route);
    assert(parent->firstChild == NULL);
    assert(parent->lastChild == NULL);
    assert(parent->next == NULL);
    assert(parent->prev == NULL);
    assert(parent->childCount == 0);

    free(route);
    free(parent);
}

void test_appendParent(void){
    printf("Test appendParent...\n");
    Map *m = createMap();

    Route *route1 = createRoute(0,1,1);
    MapParent *p1 = createParent(route1);

    appendParent(m, p1);

    assert(m->firstRoute == p1);
    assert(m -> routeCount == 1);

    Route *route2 = createRoute(0,1,1);
    MapParent *p2 = createParent(route2);

    appendParent(m, p2);

    assert(m->firstRoute == p1);
    assert(m->firstRoute->next == p2);
    assert(m->firstRoute->next->prev == p1);
    assert(m -> routeCount == 2);

}

void test_isMapEmpty(void){
    printf("Test isMapEmpty...\n");
    Map *map = createMap();
    assert(isMapEmpty(map)==0);
}

void test_updatePosition(void){
    printf("Test updatePosition...\n");
    Map *map = createMap();

    Route *route = createRoute(0,1,1); // vitesse de 1px / frame
    Coordonnees* coosObstacle = createCoordonnees(0,10);
    Obstacle* voiture = createObstacle(CAR,coosObstacle,route);

    MapChild* child = createChild(voiture);
    MapParent* parent = createParent(route);
    appendChild(parent,child);
    appendParent(map,parent);

    // on avance de 3 frame
    updatePosition(map);
    updatePosition(map);
    updatePosition(map);

    // on accède au premier obstacle de la première route
    MapParent* r = map->firstRoute;
    MapChild* obstacle = r->firstChild;
    assert(obstacle->element->coos->x == 3); // position de 3px vers la droite
}

void test_spawnVehicule(void){
    printf("Test spawnVehicule\n");
    // test du respect de l'écart minimal
    
    //sauvegarde des probas
    double sProbaSpawnCar = probaSpawnCar;
    double sProbaSpawnTruck = probaSpawnTruck;
    double sProbaSpawnWood = probaSpawnWood;
    double sProbaSpawnTrain = probaSpawnTrain;
    double sProbaChoiceCarTruck = probaChoiceCarTruck;

    // On met les probas de spawn à 1 pour forcer l'ajout d'un véhicule
    probaSpawnCar = 1.0;
    probaSpawnTruck = 1.0;
    probaSpawnWood = 1.0;
    probaSpawnTrain = 1.0;
    probaChoiceCarTruck = 0.5;

    Map *map = createMap();
    Route *route = createRoute(ROUTE, 1, 1);
    MapParent *parent = createParent(route);
    appendParent(map, parent);

    // Premier spawn
    spawnVehicule(map);
    assert(map->firstRoute->childCount == 1); // on vérifie s'il y a bien 1 véhicule sur la map

    // Deuxième spawn
    spawnVehicule(map);
    assert(map->firstRoute->childCount == 1); // on vérifie qu'il ne se produit pas car l'écart minimal n'est pas respecté

    for(int i = 0;i<ecartMinVehicule+obstacle2width(map->firstRoute->lastChild->element->type)+1;i++){ // on avance d'une distance égale à l'écart minimal
        updatePosition(map);
    }

    // Troisième spawn
    spawnVehicule(map);
    assert(map->firstRoute->childCount == 2); // on vérifie que le véhicule a bien spawn cette fois-ci

    // On remet les probas comme il faut
    probaSpawnCar = sProbaSpawnCar;
    probaSpawnTruck = sProbaSpawnTruck;
    probaSpawnWood = sProbaSpawnWood;
    probaSpawnTrain = sProbaSpawnTrain;
    probaChoiceCarTruck = sProbaChoiceCarTruck;
}



int main(void) {
    printf("\nStarting Map tests...\n\n");
    
    test_createMap();
    test_createParent();
    test_appendParent();
    test_isMapEmpty();
    test_updatePosition();
    test_spawnVehicule();

    printf("\nAll tests passed successfully!\n");
    return 0;
}