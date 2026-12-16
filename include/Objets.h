#pragma once
#include <Arduino.h>
#include <Obstacle.h>
#include <Jeton.h>

//**********************************************************
// Objets.h : tableaux des obstacles et des jetons, apparition,
// disparition et collisions avec la voiture. Les fonctions sont
// définies dans Objets.cpp.
//**********************************************************

#define NB_OBSTACLES 5        // obstacles sur la piste en même temps
#define NB_JETONS 8           // jetons sur la piste en même temps
#define JETONS_DEPART 3       // jetons placés tout de suite au début de la partie

// Un objet est dépassé quand il est entièrement derrière l'arrière de la voiture
#define DISTANCE_DEPASSE 6    // à moins de 6 pixels derrière la voiture
#define ECART_DEPASSE 6       // et à moins de 6 pixels sur le côté (même couloir de la piste)
#define TEMPS_DISPARITION 2000 // ms entre le dépassement d'un obstacle et sa disparition

// Positions et état des obstacles et des jetons (créés dans Objets.cpp)
extern int tiObstacleX[NB_OBSTACLES];
extern int tiObstacleY[NB_OBSTACLES];
extern bool tbObstacleActif[NB_OBSTACLES];
extern unsigned long tulObstacleDepasse[NB_OBSTACLES];
extern int tiJetonX[NB_JETONS];
extern int tiJetonY[NB_JETONS];
extern bool tbJetonActif[NB_JETONS];

void placerJetonsDepart();
void gerer_obstacles();
void gerer_jetons();
void verifierCoin();
void verifierObstacle();
bool positionLibre(int x, int y, int largeur, int hauteur);
bool toucheVoiture(int x, int y, int largeur, int hauteur);
