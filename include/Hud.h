#pragma once
#include <Arduino.h>

//**********************************************************
// HUD.h : affichage des informations de la partie (temps, coins,
// vies, tours) et du décompte 3-2-1. Les fonctions sont définies dans
// HUD.cpp.
//**********************************************************

// HUD du niveau 1 : intérieur du rectangle du milieu (la bordure reste)
#define HUD_X 11
#define HUD_Y 11
#define HUD_L 42
#define HUD_H 10

// HUD du niveau 2 : rangée du haut (y = 0) du circuit 2, où les murs sont à x = 0, 11, 53 et 63.
// La rangée y = 1 est un mur : la voiture ne peut pas atteindre y = 0. 1 pixel par tour.
#define HUD2_Y 0
#define HUD2_VIES_X 1         // début de la zone des vies (barres de 2 pixels en x = 2-3, 5-6, 8-9)
#define HUD2_TOURS_X 13       // premier pixel des tours, à droite du mur x = 11
#define HUD2_TOURS_MAX 6      // tours affichés de x = 13 à 18

void initHUD();
void afficheDecompte();
void afficheHUD();
void afficheTemps(unsigned long secondes);
