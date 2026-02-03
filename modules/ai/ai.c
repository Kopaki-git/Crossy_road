#include "ai.h"
#include <time.h>
#include "../components/components.h"

// 1->vers le haut 
// -1-> vers le bas 
// 2->vers la droite 
// -2->vers la gauche
// 3->attendre

// détermine tous les mouvements possibles à une profondeur de 1
// directions à initaliser avec : int directions[5] = {1,-1,2,-2,3};

int avancerBonus = 4;
int reculerBonus = -2;
int lateralBonus = 1;
int attendreBonus = 2;

void possibleMoves(Joueur *player, Map* map, int *directions){
    //Vérifie les bords de la map
    if (player->coos->y == 600){
        directions[1] = 0;
    }
    if (player->coos->x == 584-66){
        directions[2] = 0;
    }
    if (player->coos->x == -10){
        directions[3] = 0;
    }

    for(int i = 0; i < 5; i++){
        if (directions[i] == 0) continue; 

        Map* copie = copyMap(map);
        Coordonnees savedPos = {player->coos->x, player->coos->y};

        // Calcul de la ligne actuelle
        int currentLine = (600 - player->coos->y) / 66;

        // Applique le déplacement
        if(directions[i] == 1){
            if (player->coos->y > 468){
                player->coos->y -= 66;
                currentLine = (600 - player->coos->y) / 66;  // Recalcul après déplacement
            } else {
                copie = generateMap(copie,1);
                currentLine = (600 - player->coos->y) / 66;  // Puis recalcule la ligne
            }
        } else if (directions[i] == -1){
            player->coos->y += 66;
            currentLine--;
        } else if (directions[i] == 2){
            player->coos->x += 66;
        } else if (directions[i] == -2){
            player->coos->x -= 66;
        }

        updatePosition(copie);

        bool moveIsValid = true;
        bool onWater = false;
        bool onLog = false;

        // On trouve la route correspondant à la position du joueur
        MapParent *currentRoute = copie->firstRoute;
        for(int j = 0; j < currentLine && currentRoute != NULL; j++){
            currentRoute = currentRoute->next;
        }

        // Vérification des collisions uniquement sur la route actuelle
        if(currentRoute != NULL){
            if (currentRoute->element->type == WATER) {
                onWater = true;
            }

            MapChild *currentObject = currentRoute->firstChild;
            while (currentObject != NULL && moveIsValid) {
                COLLISION_TYPE collisionType = checkHitbox(player, currentObject->element, currentRoute->element);
                
                switch (collisionType) {
                    case COLLISION_LOG:
                        onLog = true;
                        break;
                    case COLLISION_FATAL:
                        moveIsValid = false;
                        break;
                    case COLLISION_BLOCKING:
                        moveIsValid = false;
                        break;
                    default:
                        break;
                }
                currentObject = currentObject->next;
            }

            if (onWater && !onLog) {
                moveIsValid = false;
            }
        }

         if (!moveIsValid) {
            directions[i] = 0;
        }

        player->coos->x = savedPos.x;
        player->coos->y = savedPos.y;

        deleteMap(copie);
    }
}

int TREE_PENALTY = 100;
int VEHICULE_PENALTY = 500;
int CENTER_BONUS = 30;
const int SAFE_DISTANCE = 30;
const int MAP_CENTER = 292;

int exploreDepth(Joueur* player, Map* map, int depth, int* firstMove) {
    if (depth == 0) return 0;

    int directions[5] = {1, -1, 2, -2, 3};
    possibleMoves(player, map, directions);
    int bestScore = -1000;
    int originalX = player->coos->x;
    int originalY = player->coos->y;


    for (int d = 0; d < 5; d++) {
        if (directions[d] == 0) continue;
        
        Map* newMap = copyMap(map);
        int currentScore = 0;

        // Scores de base des mouvements
        switch(directions[d]) {
            case 1: currentScore = 100; player->coos->y -= 66; break;
            case -1: currentScore = 0; player->coos->y += 66; break;
            case 2: currentScore = 20; player->coos->x += 66; break;
            case -2: currentScore = 20; player->coos->x -= 66; break;
            case 3: currentScore = 10; break;
        }


        for (int i = 0;i<3;i++){
            updatePosition(newMap);
        }
        
        // Calcul du bonus de position centrale
        int distanceFromCenter = abs(player->coos->x - MAP_CENTER);
        currentScore += CENTER_BONUS * (1.0 - (float)(distanceFromCenter/MAP_CENTER));

        int currentLine = (600 - player->coos->y) / 66;
        MapParent *currentRoute = newMap->firstRoute;
        
        for(int j = 0; j < currentLine && currentRoute != NULL; j++){
            currentRoute = currentRoute->next;
        }

        if(currentRoute != NULL) {
            // Évaluation de la ligne courante
            MapChild *currentObject = currentRoute->firstChild;
            bool playerIsDead = false;
            bool nearVehicle = false;

            while (currentObject != NULL && !playerIsDead) {
                OBSTACLE_TYPE type = currentObject->element->type;
                COLLISION_TYPE collisionType = checkHitbox(player, currentObject->element, currentRoute->element);

                // Vérification des arbres
                if(type == TREE && player->coos->y < currentObject->element->coos->y) {
                    if((currentObject->element->coos->y + obstacle2width(TREE) - player->coos->y) < 66) {
                        currentScore -= TREE_PENALTY;
                    }
                }

                // Vérification des véhicules
                if (type == CAR || type == TRUCK || type == TRAIN) {
                    int distance = abs(player->coos->x - currentObject->element->coos->x);
                    int vehicleWidth = obstacle2width(type);
                    int speed = currentObject->element->route->vitesse;
                    
                    // Calcul de la zone de danger en fonction de la direction et de la vitesse
                    int dangerZone = 132; // Zone de base
                    if (speed > 0) { // Véhicule allant vers la droite
                        if (player->coos->x > currentObject->element->coos->x) {
                            dangerZone += abs(speed) * 30; // Augmente la zone de danger devant
                        }
                    } else { // Véhicule allant vers la gauche
                        if (player->coos->x < currentObject->element->coos->x) {
                            dangerZone += abs(speed) * 30; // Augmente la zone de danger devant
                        }
                    }

                    if (distance < dangerZone) {
                        // Pénalité progressive selon la proximité
                        float penaltyMultiplier = 1.0 - (float)distance / dangerZone;
                        currentScore -= VEHICULE_PENALTY * penaltyMultiplier;
                    }
                }

                if (collisionType == COLLISION_FATAL) {
                    playerIsDead = true;
                }
                currentObject = currentObject->next;
            }

            // Évaluation de la ligne suivante
            // if(currentRoute->next != NULL && !playerIsDead) {
            //     MapChild *nextObject = currentRoute->next->firstChild;
            //     int savedY = player->coos->y;
            //     player->coos->y -= 66;

            //     while(nextObject != NULL) {
            //         if(nextObject->element->type == TREE) {
            //             int treeX = nextObject->element->coos->x;
            //             if(abs(player->coos->x - treeX) < 66) {
            //                 currentScore -= TREE_PENALTY / 2;
            //             }
            //         }
            //         nextObject = nextObject->next;
            //     }
            //     player->coos->y = savedY;
            // }

            if (playerIsDead) {
                currentScore = -100000;
            } else {
                int futureScore = exploreDepth(player, newMap, depth - 1, NULL);
                currentScore += futureScore;
            }
        }

        if (currentScore > bestScore) {
            bestScore = currentScore;
            if (firstMove != NULL) *firstMove = directions[d];
        }

        player->coos->x = originalX;
        player->coos->y = originalY;
        deleteMap(newMap);
    }

    return bestScore;
}

// Modifier choix3 pour augmenter la profondeur d'exploration
int choix3(Joueur* player, Map* map) {
    int bestMove = 3;  
    exploreDepth(player, map, 5, &bestMove);  // Augmenter la profondeur de 5 à 7
    return bestMove;
}


