#include <ncurses.h>
#include "display.h"
#include "../components/components.h"
#include "../components/map.h"
#include "../../settings/settings.h"
#include <stdlib.h> // aussi pour system(...)
#include <unistd.h> // Pour usleep
#include <string.h>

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
    clear(); // Efface l'écran

    // Affiche le score
    printw("Score: %d Press 'p' to pause, press 'q' to quit.\n", score);

    MapParent *currentRoute = gameMap->lastRoute; // Commence par la dernière route
    int rows = wH - 1; // Laisser une ligne pour le score

    while (currentRoute != NULL && rows > 0) {
        bool charPrinted = false;

        for (int i = 0; i < wW; i++) {
            charPrinted = false;
        
            // Vérifie si un obstacle est à cette position
            MapChild *currentChild = currentRoute->firstChild;
            while (currentChild != NULL) {
                if (currentChild->element->coos->x == i) {
                    // Affiche l'obstacle
                    switch (currentChild->element->type) {
                        case CAR:
                            printw("C");
                            break;
                        case TRUCK:
                            printw("t");
                            break;
                        case LOG:
                            printw("W");
                            break;
                        case TRAIN:
                            printw("T");
                            break;
                        case TREE:
                            printw("A");
                            break;
                        default:
                            printw("?");
                            break;
                    }
                    charPrinted = true;
                    break; // Sort de la boucle des obstacles
                }
                currentChild = currentChild->next;
            }
        
            // Si aucun obstacle n'a été affiché, vérifie si le joueur est à cette position
            if (!charPrinted && joueur->coos->x == i && joueur->coos->y == rows) {
                printw("@"); // Affiche le joueur
                charPrinted = true;
            }
        
            // Si ni obstacle ni joueur n'ont été affichés, affiche la route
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
        currentRoute = currentRoute->prev; // Remonte à la route précédente
        rows--; // Passe à la ligne précédente
    }
    refresh();
}