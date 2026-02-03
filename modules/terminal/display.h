#ifndef DISPLAY_H
#define DISPLAY_H
#ifndef TERMINAL_DISPLAY_H
#define TERMINAL_DISPLAY_H

#include "../components/map.h"
#include "../../settings/settings.h"
#include "../components/components.h"

void closeTerminal(void);
void displayHome(int highscore);
void displayPause(void);
int readHighscore(const char *filename);
void writeHighscore(const char *filename, int highscore);
void displayEndGame(int score, int highscore);
void displayMap(Map *gameMap, Joueur *joueur, int score, int wH, int wW);

#endif
#endif