#define _XOPEN_SOURCE 500
#include <ncurses.h>
#include <unistd.h>  // Pour usleep



// Fonction pour capturer les touches, prenant keyFunctions en paramètre
void captureKeys(void (*keyFunctions[256])(void)) {
    int pressedKey;

    initscr();            // initialisation ncurses
    cbreak();             // capturer les touches individuellement
    noecho();             // on n'affiche pas le caractère pressé
    keypad(stdscr, TRUE); // Active les touches spéciales (flèches, etc.)

    nodelay(stdscr, TRUE); //mode non bloquant (ne bloque pas l'affichage)

    printw("Appuyez sur des touches (q pour quitter)...\n");

    while (1) {
        pressedKey = getch();

        if (pressedKey != ERR) {
            if (keyFunctions[pressedKey] != NULL) {
                keyFunctions[pressedKey]();
            } 
            
            if (pressedKey == 'q') {
                break;
            }
        }

        usleep(10000);  // 10ms de pause
    }

    endwin();     // Nécessaire pour fermer proprement ncurses
}