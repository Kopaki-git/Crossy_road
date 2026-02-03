#include <ncurses.h>
#include "../components/map.h"
#include "../../settings/settings.h"
#include "../tools/hitboxManager.h"
#include <stdlib.h> // aussi pour system(...)
#include <unistd.h> // Pour usleep
#include <string.h>
#include <time.h>

#define TILE 66        // Taille d'une cellule en pixels
#define MAX_PIXEL_Y 594     // Position Y maximale en pixels
#define MAX_PIXEL_X 594     // Position X maximale en pixels

void closeTerminal(void) {
    #ifdef __APPLE__
        // macOS
        system("osascript -e 'tell application \"Terminal\" to close front window saving no'");
    #elif __linux__
        // Linux
        if (getenv("WSL_DISTRO_NAME")) {
            // WSL
            printf("Please close the terminal manually.\n");
        } else {
            // Linux (GNOME Terminal or similar)
            system("gnome-terminal -- bash -c 'exit'");
        }
    #else
        // Autres systèmes (par défaut, message générique)
        printf("Unsupported platform. Please close the terminal manually.\n");
    #endif
}

void displayHome(int highscore) {
    clear(); // Efface l'écran
    printw("Welcome to Crossy Road in your terminal !\n");
    printw("\n");
    printw("Highscore: %d\n", highscore);
    printw("\n");
    printw("Press 's' to start...\n");
    printw("Press 'q' to quit...\n");
    refresh();
}

void displayPause(void) {
    clear(); // Efface l'écran
    printw("PAUSED\n");
    printw("Press 'p' to continue...\n");
    printw("Press 'q' to quit...\n");
    refresh();
}

int readHighscore(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Si le fichier n'existe pas, retourne 0
    }

    int highscore;
    if (fscanf(file, "%d", &highscore) != 1) {
        highscore = 0; // Si le fichier est vide ou corrompu, retourne 0
    }

    fclose(file);
    return highscore;
}

void writeHighscore(const char *filename, int score) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to write highscore to file.\n");
        return;
    }

    fprintf(file, "%d\n", score);
    fclose(file);
}

void displayEndGame(int score, int highscore) {
    clear(); // Efface l'écran
    printw("Game Over!\n");
    printw("\n");
    printw("Your score: %d\n", score);
    printw("Highscore: %d\n", highscore);
    printw("Press 'q' to quit...\n");
    refresh();
}


void displayMap(Map *gameMap, Joueur *joueur, int score, int wH, int wW) {
    MapParent *currentRoute = gameMap->lastRoute;
    clear();
    printw("Score: %d Press 'p' to pause, press 'q' to quit.\n", score);

    int rows = 0;
    int playerGridX = joueur->coos->x / TILE;
    int playerGridY = joueur->coos->y / TILE;

    while (currentRoute != NULL && rows < 9) {
        for (int i = 0; i < wW; i++) {
            bool charPrinted = false;

            // D'abord vérifier le joueur
            if (playerGridX == i && playerGridY == rows) {
                printw("@");
                charPrinted = true;
            }

            // Ensuite vérifier les obstacles
            if (!charPrinted) {
                MapChild *currentChild = currentRoute->firstChild;
                while (currentChild != NULL && !charPrinted) {
                    int obstacleGridX = currentChild->element->coos->x / TILE;

                    // Pour les arbres et les LOG, vérifier exactement la position
                    if (currentChild->element->type == TREE || currentChild->element->type == LOG) {
                        if (i == obstacleGridX) {
                            printw(currentChild->element->type == TREE ? "A" : "W");
                            charPrinted = true;
                        }
                    } else {
                        // Pour les autres obstacles, utiliser la largeur
                        int obstacleWidth = obstacle2width(currentChild->element->type) / TILE;
                        if (i >= obstacleGridX && i < obstacleGridX + obstacleWidth) {
                            switch (currentChild->element->type) {
                                case CAR:
                                    printw("C");
                                    break;
                                case TRUCK:
                                    if (i == obstacleGridX) printw("T");
                                    else printw("t");
                                    break;
                                case LOG:
                                    printw("W");
                                    break;
                                case TRAIN:
                                    if (i == obstacleGridX) printw("L");
                                    else printw("l");
                                    break;
                                default:
                                    printw("?");
                                    break;
                            }
                            charPrinted = true;
                        }
                    }
                    currentChild = currentChild->next;
                }
            }

            // Si rien n'a été affiché, afficher la route
            if (!charPrinted) {
                switch (currentRoute->element->type) {
                    case GRASS:
                        printw(" ");
                        break;
                    case TRAIN_TRACK:
                        printw("=");
                        break;
                    case WATER:
                        printw("~");
                        break;
                    case ROUTE:
                        printw("-");
                        break;
                    default:
                        printw(" ");
                        break;
                }
            }
        }
        printw("\n");
        currentRoute = currentRoute->prev;
        rows++;
    }
    refresh();
}


int main(void) {
    srand(time(NULL));
    int running = 0; // Indique si le jeu est en cours
    int score = 0;
    int forward = 0; // Indique si le joueur avance
    int direction = 0;

    // Initialisation de ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    // Récupération du highscore
    const char *highscoreFile = "highscore.txt";
    int highscore = readHighscore(highscoreFile);

    if (highscore < 0) {
        endwin();
        fprintf(stderr, "Error reading highscore\n");
        exit(-1);
    }
     // Dimensions de la fenêtre pour le terminal
    int wH = 10;
    int wW = 10;

    // Génération de la carte
    Map *gameMap = generateMap(NULL,7);
    if (gameMap == NULL) {
        endwin();
        fprintf(stderr, "Error in generating map\n");
        exit(-1);
    }

    // Initialisation du joueur
    Coordonnees *coos = createCoordonnees(320, 594-66); // Commence en bas, au centre
    Joueur *joueur = createJoueur(coos);
    

    displayHome(highscore); // Affiche l'écran d'accueil
    // Attente de l'entrée utilisateur pour démarrer le jeu
    int ch;
    while (1) {
        ch = getch();
        if (ch == 's') {
            running = 1; // Démarre le jeu
            break;
        } else if (ch == 'q') {
            endwin();
            closeTerminal(); // Ferme le terminal
            return 0; // Quitte le jeu
        }
    }

    while (running) {
        spawnVehicule(gameMap); // Ajoute des véhicules à la carte
        updatePosition(gameMap); // Met à jour la position des obstacles
        
        // Sauvegarde de la position avant mouvement
        int savedX = joueur->coos->x;
        int savedY = joueur->coos->y;
        bool hasMoved = false;
        
        // Gestion des entrées clavier
        int ch = getch();
        switch (ch) {
        case 'q': // Quitter le jeu
            running = 0;
            break;
        case KEY_DOWN:
            if (joueur->coos->y < MAX_PIXEL_Y) {
                int newY = joueur->coos->y + TILE;
                MapParent *checkRoute = gameMap->lastRoute;
                bool canMove = true;
                int checkRows = 0;
                while (checkRoute != NULL && checkRows < 9) {
                    if (checkRows == newY / TILE) {
                        MapChild *checkChild = checkRoute->firstChild;
                        while (checkChild != NULL) {
                            if (checkChild->element->type == TREE &&
                                checkChild->element->coos->x / TILE == joueur->coos->x / TILE) {
                                canMove = false;
                                break;
                            }
                            checkChild = checkChild->next;
                        }
                    }
                    checkRoute = checkRoute->prev;
                    checkRows++;
                }
                if (canMove) {
                    joueur->coos->y = newY;
                    hasMoved = true;
                    direction = -1;
                }
            }
            break;
        case KEY_UP:
            if (joueur->coos->y > 0) {
                int newY = joueur->coos->y - TILE;
                MapParent *checkRoute = gameMap->lastRoute;
                bool canMove = true;
                int checkRows = 0;
                while (checkRoute != NULL && checkRows < 9) {
                    if (checkRows == newY / TILE) {
                        MapChild *checkChild = checkRoute->firstChild;
                        while (checkChild != NULL) {
                            if (checkChild->element->type == TREE &&
                                checkChild->element->coos->x / TILE == joueur->coos->x / TILE) {
                                canMove = false;
                                break;
                            }
                            checkChild = checkChild->next;
                        }
                    }
                    checkRoute = checkRoute->prev;
                    checkRows++;
                }
                if (canMove) {
                    joueur->coos->y = newY;
                    forward = 1;
                    hasMoved = true;
                    direction = 1;
                }
            }
            break;
        case KEY_LEFT:
            if (joueur->coos->x > 0) {
                joueur->coos->x -= TILE;
                hasMoved = true;
                direction = -2;
            }
            break;
        case KEY_RIGHT:
            if (joueur->coos->x < MAX_PIXEL_X) {
                joueur->coos->x += TILE;
                hasMoved = true;
                direction = 2;
            }
            break;
        case 'p': // Pause
            displayPause();
            nodelay(stdscr, FALSE);
            int ch2;
            while (ch2 != 'p' || ch2 != 'q') {
                ch2 = getch(); // permet de récupérer le caractère tapé au clavier
                if (ch2 == 'q') {
                    running = 0; // Quitte le jeu
                    break;
                } else if (ch2 == 'p') {
                    break; // Reprend le jeu
                }
            }
            nodelay(stdscr, TRUE);
            break;
        default:
            break;
        }
    
        // Vérifie si le joueur a avancé
        if (forward) {
            if (joueur->coos->y / TILE == 2) {
                gameMap = generateMap(gameMap,7);
                joueur->coos->y += TILE;
                score++;
            }
            forward = 0;
        }
        
    
        // Vérifie les collisions
        MapParent *currentRoute = gameMap->lastRoute;
        bool collision_detected = false;
        bool onLog = false; 
        int rows = 0;

        while (currentRoute != NULL && !collision_detected && rows < 9) {
            int playerGridY = joueur->coos->y / TILE;
            int playerGridX = joueur->coos->x / TILE;
            
            if (rows == playerGridY) {
                MapChild *currentChild = currentRoute->firstChild;
                bool onWater = currentRoute->element->type == WATER;
                onLog = false; 

                while (currentChild != NULL && !collision_detected) {
                    // Normalisation des coos
                    int obstacleGridX = currentChild->element->coos->x / TILE;
                    int obstacleWidth = obstacle2width(currentChild->element->type) / TILE;
                    
                    if (currentChild->element->type == LOG) {
                        // Vérifie si le joueur est dans la largeur du rondin
                        if (playerGridX >= obstacleGridX && 
                            playerGridX < obstacleGridX + 1) { // rondin 1 case de large
                            onLog = true;
                            joueur->coos->x += currentRoute->element->vitesse;
                            
                            if (joueur->coos->x < 0) {
                                joueur->coos->x = 0;
                            } else if (joueur->coos->x > MAX_PIXEL_X) {
                                joueur->coos->x = MAX_PIXEL_X;
                            }
                        }
                    }
                    // Pour les autres véhicules et les arbres, utiliser checkHitbox
                    else if (currentChild->element->type == TRUCK || 
                             currentChild->element->type == TRAIN ||
                             currentChild->element->type == TREE) {
                        COLLISION_TYPE collision = checkHitbox(joueur, currentChild->element, currentRoute->element);
                        if (collision == COLLISION_FATAL) {
                            running = 0;
                            collision_detected = true;
                            break;
                        }
                        else if (collision == COLLISION_BLOCKING) {
                            // Retour à la position précédente 
                            joueur->coos->x = savedX;
                            joueur->coos->y = savedY;
                            collision_detected = true;
                            break;
                        }
                    }
                    currentChild = currentChild->next;
                }
                
                // Si on est sur l'eau mais pas sur un rondin
                if (onWater && !onLog) {
                    running = 0;
                    collision_detected = true;
                }
            }
            currentRoute = currentRoute->prev;
            rows++;
        }    
        // Affichage de la carte
        displayMap(gameMap, joueur, score, wH, wW);
    
        usleep(20000); // Pause pour contrôler la vitesse du jeu
    }

    if (score > highscore) {
        writeHighscore(highscoreFile, score); // Écrit le nouveau highscore dans le fichier
        highscore = score; // Met à jour le highscore
    }

    // Affiche l'écran de fin de partie
    displayEndGame(score, highscore);
    // Attente de l'entrée utilisateur pour quitter
    nodelay(stdscr, FALSE); // Désactive le mode non-bloquant

    int ch3;
    while ((ch3 = getch()) != 'q') {
        break;
        // Attendre que l'utilisateur appuie sur 'q' pour quitter
    }
    closeTerminal(); // Ferme le terminal
    // Nettoyage
    endwin();
    free(joueur->coos);
    free(joueur);
    return 0;
}
