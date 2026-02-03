#include "./components.h"
#include "./map.h"
#include "../../settings/settings.h"
#include <stdlib.h>
#include <time.h>
#include "stdio.h"
#include <stdbool.h>

double randomProba(void){
    return (double)rand() / (double)RAND_MAX;
}

//Crée l'objet map qui contient les routes : eau, route, train, ...
Map *createMap(void){
    Map *map = malloc(sizeof(Map));
    map->firstRoute = NULL;
    map->lastRoute = NULL;
    map->routeCount = 0;
    return map;
}

//Crée la route : eau, route, train, ...
MapParent* createParent(Route *r){
    MapParent *parent = malloc(sizeof(MapParent));
    parent->element = r;
    parent->firstChild = NULL;
    parent->lastChild = NULL;
    parent->next = NULL;
    parent->prev = NULL;
    parent->childCount = 0;

    return parent;
}

int isMapEmpty(Map *m){
    if (m->routeCount == 0){
        return 0;
    }
    return 1;
}

//Ajoute une route au sein de la map
void appendParent(Map *m, MapParent *p){
    if(isMapEmpty(m) == 0){
        m->firstRoute = p;
    }else{
        MapParent *old_prevElem = m->lastRoute;
        p->prev = old_prevElem;
        old_prevElem->next = p;
    }

    m->lastRoute = p;
    m->routeCount++;
}

//Crée les elements au sein d'une route : voitures, bois, train, ...
MapChild *createChild(Obstacle *o){
    MapChild *child = malloc(sizeof(MapChild));
    child->element=o;
    child->prev = NULL;
    child->next = NULL;

    return child;
}

//Ajoute un element au sein d'une route
void appendChild(MapParent *p, MapChild *c){
    if (p->childCount == 0){
        p->firstChild = c;
    }else{
        MapChild *old_child = p->lastChild;
        c->prev=old_child;
        old_child->next = c;
    }

    p->lastChild = c;
    p->childCount++;
}

//Enleve la premiere route de la map
void removeFirstParent(Map *m){
    if (m->firstRoute == NULL){
        return;
    }

    MapParent *first = m->firstRoute;

    MapChild *child = first->firstChild;
    while (child != NULL) {
        MapChild *nextChild = child->next;
        free(child->element->coos);
        free(child->element);
        free(child);
        child = nextChild;
    }

    m->firstRoute = first->next;
    free(first);
    m->routeCount--;

    if (m->firstRoute !=NULL){
        m->firstRoute->prev = NULL;
    }else{
        m->lastRoute = NULL;
    }
}

bool updateObstaclePosition(MapParent* route, MapChild* obstacle) {
    if (!route || !obstacle || !route->element || !obstacle->element) {
        return false;
    }

    // on met à jour la position
    obstacle->element->coos->x += route->element->vitesse;

    int obstacleWidth = obstacle2width(obstacle->element->type);

    // vérifie si l'obstacle est sorti de l'écran
    if ((route->element->vitesse > 0 && obstacle->element->coos->x > windowWidth) || 
        (route->element->vitesse < 0 && obstacle->element->coos->x + obstacleWidth < 0)) {
        return false; 
    }

    return true;  // l'obstacle reste dans le jeu
}

void recycleObstacle(MapParent* route, MapChild* obstacle) {
    if (!route || !obstacle || !route->element || !obstacle->element) {
        return;
    }

    if (route->element->type == WATER && obstacle->element->type == LOG) {
        // On compte les groupes et on trouve le dernier X
        int lastGroupX = -windowWidth;
        MapChild* current = route->firstChild;
        
        while (current != NULL) {
            if (current->element->type == LOG && current != obstacle) {
                if (current->element->coos->x > lastGroupX) {
                    lastGroupX = current->element->coos->x;
                }
            }
            current = current->next;
        }

        // On recycle à la position appropriée
        if (route->element->vitesse > 0) {
            obstacle->element->coos->x = -logWidth;
        } else {
            obstacle->element->coos->x = windowWidth;
        }
    } 
}

void updatePosition(Map* map){
    if (!map || !map->firstRoute) return;
    
    MapParent* route = map->firstRoute;
    while (route != NULL) {
        if (!route->element) {
            route = route->next;
            continue;
        }
        
        MapChild* obstacle = route->firstChild;
        while (obstacle != NULL) {
            MapChild* nextObstacle = obstacle->next;
            
            // Mise à jour de la position avec vérification des collisions
            if (!updateObstaclePosition(route, obstacle)) {
                // Gérer le cas où l'objet doit être recyclé au lieu d'être supprimé
                recycleObstacle(route, obstacle);
            }
            
            obstacle = nextObstacle;
        }
        route = route->next;
    }
}

// Ajoute des véhicules sur les routes, les trains sur les rails et les rondins sur l'eau
void spawnVehicule(Map *map) {
    MapParent *route = map->firstRoute;

    while (route != NULL) {
        // Gestion des rondins sur l'eau
        if (route->element->type == WATER) {
            spawnLogs(route);
        }

        // Gestion des véhicules (CAR, TRUCK) et des trains (TRAIN)
        if (route->element->type == ROUTE || route->element->type == TRAIN_TRACK) {
            spawnVehiclesOrTrains(route);
        }
        route = route->next;
    }
}

// Génère des rondins sur l'eau
void spawnLogs(MapParent *route) {
    if (route->lastChild == NULL) {
        // Premier spawn : générer des groupes de rondins
        int totalWidth = windowWidth + 2 * logWidth;
        int minSpacing = ecartMinLog + logWidth; // Écart minimal entre les groupes
        int maxGroups = (totalWidth - logWidth) / minSpacing; // Nombre max de groupes possible
        
        // On prend le minimum entre nbMaxGroupsLogs et maxGroups
        int actualMaxGroups = (nbMaxGroupsLogs < maxGroups) ? nbMaxGroupsLogs : maxGroups;
        int spacing = totalWidth / actualMaxGroups;

        int currentX = -logWidth;
        
        for (int group = 0; group < actualMaxGroups; group++) {
            if (randomProba() < probaSpawnWood) {
                int nbLogs = determineLogGroupSize();
                
                // Vérifie si le groupe peut tenir dans l'espace disponible
                int groupWidth = nbLogs * logWidth;
                if (currentX + groupWidth + ecartMinLog <= windowWidth) {
                    for (int i = 0; i < nbLogs; i++) {
                        Coordonnees *coos = createCoordonnees(currentX + i * logWidth, route->element->ligne);
                        Obstacle *log = createObstacle(LOG, coos, route->element);
                        MapChild *child = createChild(log);
                        appendChild(route, child);
                    }
                }
            }
            currentX += spacing;
        }
    }
}

// Détermine la taille du groupe de rondins (2, 3 ou 4 rondins)
int determineLogGroupSize() {
    double p = randomProba();
    double cumulative = 0;

    for (int i = 0; i < 3; i++) {
        cumulative += probaSizeWood[i];
        if (p < cumulative) {
            return i + 2; // Groupes de 2, 3 ou 4 rondins
        }
    }

    return 2; // Par défaut, groupe de 2 rondins
}

// Génère des véhicules 
void spawnVehiclesOrTrains(MapParent *route) {
    double probaSpawn;
    OBSTACLE_TYPE obstacleType;

    // Détermine le type d'obstacle et la probabilité
    if (route->element->type == TRAIN_TRACK) {
        probaSpawn = probaSpawnTrain;
        obstacleType = TRAIN;
    } else if (route->element->type == ROUTE) {
        if (randomProba() < probaChoiceCarTruck) { // Choix entre voiture et camion
            probaSpawn = probaSpawnCar;
            obstacleType = CAR;
        } else {
            probaSpawn = probaSpawnTruck;
            obstacleType = TRUCK;
        }
    } else {
        return; // Type de route non pris en charge
    }

    // Vérifie si un nouvel obstacle peut être généré
    if (canSpawnObstacle(route, obstacleType, probaSpawn)) {
        Coordonnees *coos = createCoordonnees((route->element->vitesse > 0) ? -obstacle2width(obstacleType) : windowWidth, route->element->ligne); // Position initiale
        Obstacle *obstacle = createObstacle(obstacleType, coos, route->element);
        MapChild *child = createChild(obstacle);
        appendChild(route, child);
    }
}

// Vérifie si un nouvel obstacle peut être généré
bool canSpawnObstacle(MapParent *route, OBSTACLE_TYPE type, double probaSpawn) {
    if (randomProba() >= probaSpawn) {
        return false; // Probabilité de spawn non respectée
    }

    if (route->lastChild == NULL) {
        return true; // Aucun obstacle, peut toujours spawn
    }

    int obstacleWidth = obstacle2width(type);
    int lastObstacleX = route->lastChild->element->coos->x;
    int lastObstacleWidth = obstacle2width(route->lastChild->element->type);

    // Vérifie l'écart minimal
    if (route->element->vitesse > 0) {
        // Pour les véhicules allant vers la droite
        if (lastObstacleX < ecartMinVehicule) {
            return false;
        }
    } else {
        // Pour les véhicules allant vers la gauche
        if ((lastObstacleX + lastObstacleWidth) > (windowWidth - ecartMinVehicule)) {
            return false;
        }
    }

    return true;
}

ROUTE_TYPE randomRoute(void){
    double randValue = randomProba();
    
    if (randValue < trainProba) {
        return TRAIN_TRACK;
    } else if (randValue < trainProba + waterProba) {
        return WATER;
    } else if (randValue < trainProba + waterProba + routeProba) {
        return ROUTE;
    } else {
        return GRASS;
    }
}

Map *generateMap(Map *m, int n){
    //si aucune map n'est fournie on génère une map entière (n routes)
    if (m == NULL){
        m = createMap();
    
        int currentHeight = 600;

         // Première route GRASS
        Route *route1 = malloc(sizeof(Route));
        route1->type = GRASS;
        route1->vitesse = 0;
        route1->ligne = currentHeight;
        MapParent *parent1 = createParent(route1);
        appendParent(m, parent1);
        currentHeight -= 66;

        // Deuxième route GRASS
        Route *route2 = malloc(sizeof(Route));
        route2->type = GRASS;
        route2->vitesse = 0;
        route2->ligne = currentHeight;
        MapParent *parent2 = createParent(route2);
        appendParent(m, parent2);
        currentHeight -= 66;

        // Troisième route GRASS
        Route *route3 = malloc(sizeof(Route));
        route3->type = GRASS;
        route3->vitesse = 0;
        route3->ligne = currentHeight;
        MapParent *parent3 = createParent(route3);
        appendParent(m, parent3);
        currentHeight -= 66;
    
        for(int i = 0; i <= n; i++){
            Route *route = malloc(sizeof(Route));
            route->type=randomRoute();
            int sens = (randomProba() < probaContreSens)? -1 : 1;

            route->vitesse = sens*route2speed(route->type);
            route->ligne = currentHeight;
            
            currentHeight -= 66;
            
            MapParent *parent = createParent(route);
            if(route->type == GRASS){
                spawnTree(parent);
            }
            appendParent(m, parent);
            
        }
    }else{ //sinon la map est déjà existante, donc on supprime la première route (celle du bas) et on ajoute une nouvelle en haut
        updateObstacleCoordinates(m); // Met à jour les coordonnées des obstacles sur les routes
        removeFirstParent(m);

        MapParent *current = m->firstRoute;
        int currentHeight = 600;

        while(current != NULL){
            current->element->ligne = currentHeight;
            currentHeight -= 66;
            current=current->next;
        }

        Route *route = malloc(sizeof(Route));
        route->type=randomRoute();

        int sens = (randomProba() < probaContreSens)? -1 : 1;

        route->vitesse = sens*route2speed(route->type);
        route->ligne = currentHeight;

        MapParent *parent = createParent(route);
        if(route->type == GRASS){
            spawnTree(parent);
        }

        appendParent(m, parent);
        

    }

    return m;
}


void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// renvoie N entiers distincts dans l'intervalle [0,M] (Fisher-Yates)
void genererPositionArbres(int *output, int N, int M) {
    int tempArray[M + 1];

    for (int i = 0; i <= M; i++) {
        tempArray[i] = i;
    }

    for (int i = M; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&tempArray[i], &tempArray[j]);
    }

    for (int i = 0; i < N; i++) {
        output[i] = tempArray[i];
    }
}

void spawnTree(MapParent* route) {
    // Vérification que la route est bien de type GRASS
    if (route->element->type != GRASS) {
        return;
    }

    int N;
    double p = randomProba();
    double s = 0;
    for (int i = 0; i < 6; i++) {
        s += probaSpawnTree[i];
        if (p < s) {
            N = i;
            break;
        }
    }

    int positionsObstacles[N];
    int nbObstacles = N;

    genererPositionArbres(positionsObstacles, N, 9);
    for (int i = 0; i < nbObstacles; i++) {

        Coordonnees* coos = createCoordonnees(positionsObstacles[i]*(player_width/2+treeWidth), route->element->ligne);
        Obstacle* obstacle = createObstacle(TREE, coos, route->element);
        MapChild* child = createChild(obstacle);
        appendChild(route, child);
    }
    
}

// Pour tester l'affichage dans le terminal, on ajoute des arbres aléatoires sur les routes
void ajouterArbresAleatoires(MapParent* route, int largeurCarte) {
    for (int i = 0; i < 20; i++) {
        // Générer une position aléatoire sur la largeur de la carte
        int positionX = rand() % largeurCarte;

        // Créer les coordonnées de l'arbre
        Coordonnees* coos = createCoordonnees(positionX, route->element->ligne);

        // Créer l'obstacle de type arbre
        Obstacle* vehicule = createObstacle(TREE, coos, route->element);

        // Ajouter l'arbre à la route
        MapChild* child = createChild(vehicule);
        appendChild(route, child);
    }
}
void updateObstacleCoordinates(Map *map) {
    MapParent *currentRoute = map->firstRoute;

    while (currentRoute != NULL) {
        MapChild *currentObstacle = currentRoute->firstChild;

        while (currentObstacle != NULL) {
            // Met à jour la coordonnée y de l'obstacle pour correspondre à la ligne de la route
            currentObstacle->element->coos->y += routeHeight;
 
            currentObstacle = currentObstacle->next;
        }

        currentRoute = currentRoute->next;
    }
}

Map *generateMapTerminal(Map *m){
    //si aucune map n'est fournie on génère une map entière (10 routes)
    if (m == NULL){
        m = createMap();
    
        int currentHeight = 600;

        Route *route = malloc(sizeof(Route));
        route->type=GRASS;
        route->vitesse = 0;
        route->ligne = currentHeight;

        currentHeight -= 66;

        MapParent *parent = createParent(route);
        appendParent(m, parent);
        spawnTree(parent);
    
        for(int i = 0; i < 9; i++){
            Route *route = malloc(sizeof(Route));
            route->type=randomRoute();
            int sens = (randomProba() < probaContreSens)? -1 : 1;

            if (route->type == GRASS){
                route->vitesse = 0;
            } else {
                route->vitesse = sens;
            }
            route->ligne = currentHeight;
            
            currentHeight -= 66;
            
            MapParent *parent = createParent(route);
            if(route->type == GRASS){
                spawnTree(parent);
            }
            appendParent(m, parent);
            
        }
    }else{ //sinon la map est déjà existante, donc on supprime la première route (celle du bas) et on ajoute une nouvelle en haut
        updateObstacleCoordinates(m); // Met à jour les coordonnées des obstacles sur les routes
        removeFirstParent(m);

        MapParent *current = m->firstRoute;
        int currentHeight = 600;

        while(current != NULL){
            current->element->ligne = currentHeight;
            currentHeight -= 66;
            current=current->next;
        }

        Route *route = malloc(sizeof(Route));
        route->type=randomRoute();

        int sens = (randomProba() < probaContreSens)? -1 : 1;

        if (route->type == GRASS){
            route->vitesse = 0;
        } else {
            route->vitesse = sens;
        }
        route->ligne = currentHeight;

        MapParent *parent = createParent(route);
        if(route->type == GRASS){
            ajouterArbresAleatoires(parent, windowWidth);
        }

        appendParent(m, parent);
    }

    return m;
}

Map* copyMap(Map* m) {

    Map* nvMap = createMap();

    MapParent* currentParent = m->firstRoute;
    while (currentParent != NULL) {
        // Copie de la route
        Route* newRoute = malloc(sizeof(Route));
        newRoute->type = currentParent->element->type;
        newRoute->vitesse = currentParent->element->vitesse;
        newRoute->ligne = currentParent->element->ligne;

        MapParent* newParent = createParent(newRoute);

        // Copie des obstacles
        MapChild* currentChild = currentParent->firstChild;
        while (currentChild != NULL) {
            // Copie des coordonnées
            Coordonnees* newCoos = createCoordonnees(
                currentChild->element->coos->x,
                currentChild->element->coos->y
            );

            // Copie de l'obstacle
            Obstacle* newObstacle = createObstacle(
                currentChild->element->type,
                newCoos,
                newRoute  // On lie l'obstacle à la nouvelle route
            );

            MapChild* newChild = createChild(newObstacle);
            appendChild(newParent, newChild);

            currentChild = currentChild->next;
        }

        // Ajout du parent à la nouvelle map
        appendParent(nvMap, newParent);
        currentParent = currentParent->next;
    }

    return nvMap;
}

void deleteMap(Map *m) {

    MapParent *currentParent = m->firstRoute;
    while (currentParent != NULL) {
        MapParent *nextParent = currentParent->next;

        // Supprime tous obstacles du parent courant
        MapChild *currentChild = currentParent->firstChild;
        while (currentChild != NULL) {
            MapChild *nextChild = currentChild->next;
            
            if (currentChild->element != NULL) {
                if (currentChild->element->coos != NULL) {
                    free(currentChild->element->coos);
                }
                free(currentChild->element);
            }
            
            free(currentChild);
            
            currentChild = nextChild;
        }

        // Libère la mémoire pour la route
        if (currentParent->element != NULL) {
            free(currentParent->element);
        }
        
        // Libère la mémoire pour le parent
        free(currentParent);
        
        currentParent = nextParent;
    }

    // Libère la mémoire pour la map elle-même
    free(m);
}