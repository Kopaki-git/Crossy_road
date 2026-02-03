#include <ncurses.h>
#include "../components/map.h"
#include "../../settings/settings.h"
#include "../terminal/display.h"
#include <stdlib.h> // aussi pour system(...)
#include <unistd.h> // Pour usleep
#include <string.h>

int main(void) {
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

    int wH, wW; // Dimensions de la fenêtre pour le terminal
    getmaxyx(stdscr, wH, wW); // Récupère la taille de la fenêtre

    if (wH < 24){
        endwin();
        fprintf(stderr, "Window height is too small. Minimum height is 24.\n");
        exit(-1);
    }

    // Génération de la carte
    Map *gameMap = generateMap(NULL, 20);
    if (gameMap == NULL) {
        endwin();
        fprintf(stderr, "Error in generating map\n");
        exit(-1);
    }

    // Initialisation du joueur
    Coordonnees *coos = createCoordonnees(wW / 2, wH - 9); // Commence en bas, au centre
    Joueur *joueur = createJoueur(coos);

    int running = 0; // Indique si le jeu est en cours
    int score = 0;
    int forward = 0; // Indique si le joueur avance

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
        // Met à jour les dimensions de la fenêtre
        getmaxyx(stdscr, wH, wW);
    
        spawnVehicule(gameMap); // Ajoute des véhicules à la carte

        // Gestion des entrées clavier
        int ch = getch();
        switch (ch) {
        case 'q': // Quitter le jeu
            running = 0;
            break;
        case KEY_DOWN:
            if (joueur->coos->y > wH - 10) joueur->coos->y--; // Limite en bas
            break;
        case KEY_UP:
            if (joueur->coos->y < wH - 1) {
                joueur->coos->y++;
                forward = 1; // Indique que le joueur avance
            }
            break;
        case KEY_LEFT:
            if (joueur->coos->x > 0) joueur->coos->x--; // Limite à gauche
            break;
        case KEY_RIGHT:
            if (joueur->coos->x < wW - 1) joueur->coos->x++; // Limite à droite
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
        if (forward && joueur->coos->y >= wH - 7) { // Vérifie que le joueur a avancé et qu'il se situe au bon endroit
            gameMap = generateMapTerminal(gameMap); // Ajoute une nouvelle route en haut et supprime une en bas
            spawnVehicule(gameMap); // Ajoute des véhicules à la carte
            forward = 0; // Réinitialise l'indicateur
            joueur->coos->y--; // Replace le joueur où il faut
            score++; // Augmente le score
        }
    
        // Mise à jour de la position des obstacles
        updatePosition(gameMap);
    
        // Vérifie les collisions
        MapParent *currentRoute = gameMap->firstRoute;
        while (currentRoute != NULL) {
            MapChild *currentChild = currentRoute->firstChild;
            while (currentChild != NULL) {
                if (joueur->coos->x == currentChild->element->coos->x &&
                    joueur->coos->y == currentChild->element->coos->y) {
                    running = 0; // Collision détectée
                }
                currentChild = currentChild->next;
            }
            currentRoute = currentRoute->next;
        }    
        // Affichage de la carte
        displayMap(gameMap, joueur, score, wH, wW);
    
        usleep(40000); // Pause pour contrôler la vitesse du jeu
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
