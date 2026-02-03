#include "settings.h"

// Valeurs par défauts

double probaSpawnCar = 0.005; // probabilité qu'une nouvelle voiture apparaisse
double probaSpawnTruck = 0.005;
double probaSpawnWood = 0.8; // probabilité de faire spawn un rondin de manière à ce que : proba faible -> l'écart moyen proche de ecartMax, proba forte -> écart moyen proche de ecartMin 
double probaSizeWood[3] = {0.1, 0.3, 0.6}; // proba que les rondins soient par groupes de 2, 3 ou 4 
double probaSpawnTrain = 0.005;
double probaChoiceCarTruck = 0.5;
int ecartMinVehicule = 10; // en pixels

int ecartMinLog = 20;
int ecartMaxLog = 40;
int nbMaxGroupsLogs = 3;

int nbTreeMax = 5;
double probaSpawnTree[5+1] = {0.3, 0.2, 0.15, 0.15, 0.1, 0.1}; // probaSpawnTree[i] = proba d'avoir i arbres sur la ligne

double waterProba = 0.114;
double routeProba = 0.499;
double trainProba = 0.045;
double grassProba = 0.342;

double probaContreSens = 0.5;

int waterSpeedMin = 6; //6
int waterSpeedMax = 14;

int routeSpeedMin = 4; //4
int routeSpeedMax = 12;

int trainSpeed = 30;

const int windowHeight = 680;
const int windowWidth = 680;

int routeHeight = 66; //pixels
int trainHeight = 66;
int waterHeight = 66;

int carHeight=50;
int carWidhth=75;

int tgvHeight=65; //hauteur train
int tgvWidth=250;

int logHeight=55;
int logWidth=60;

int treeHeight=60;
int treeWidth=40;

int truckHeight=60;
int truckWidth=160;

int player_width=50;
int player_height=40;