#ifndef SETTINGS_H
#define SETTINGS_H

extern double probaSpawnCar; // probabilité qu'une nouvelle voiture apparaisse
extern double probaSpawnTruck;
extern double probaSpawnWood;
extern double probaSizeWood[3];
extern double probaSpawnTrain;
extern double probaChoiceCarTruck;
extern int ecartMinVehicule; // en pixels
extern int ecartMaxLog;
extern int ecartMinLog;
extern int nbMaxGroupsLogs;
extern int nbTreeMax;
extern double probaSpawnTree[6];

extern double probaContreSens;

extern double waterProba;
extern double routeProba;
extern double trainProba;

extern int trainSpeed;
extern int waterSpeedMin;
extern int waterSpeedMax;
extern int routeSpeedMin;
extern int routeSpeedMax;

extern const int windowHeight;
extern const int windowWidth;

extern int routeHeight; //pixels
extern int trainHeight;
extern int waterHeight;

extern int carHeight;
extern int carWidhth;

extern int tgvHeight; //hauteur train
extern int tgvWidth;

extern int logHeight;
extern int logWidth;

extern int treeHeight;
extern int treeWidth;

extern int truckHeight;
extern int truckWidth;

extern int player_width;
extern int player_height;

#endif