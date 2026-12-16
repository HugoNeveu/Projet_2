#pragma once

#include <Arduino.h>
#include <Circuit.h>
#include <Voiture.h>
#include <Obstacle.h>
#include <Jeton.h>

//**********************************************************
// Jeu.h : constantes, variables partagées et fonctions de la partie.
// But du jeu : ramasser NB_COINS_GAGNER coins en faisant le moins de
// tours possible, sans perdre toutes ses vies.
// Les fonctions sont définies dans Jeu.cpp. Les DEL (DEL.h), le HUD
// (HUD.h), les records (Records.h) et les obstacles et jetons
// (Objets.h) ont leurs propres fichiers.
//**********************************************************

#define TEMPS_FIN_TOUR 5000        // ms d'affichage de l'écran de fin, puis de l'écran du record
#define TEMPS_INVINCIBLE 1000      // ms sans pouvoir perdre une autre vie après un obstacle

// Position de départ de la voiture (coin en haut à gauche)
#define POSITION_INIT_X 30
#define POSITION_INIT_Y 25         // niveau 1 : piste du bas
#define POSITION_INIT_X_NIV2 3     // niveau 2 : couloir de gauche, sous la ligne blanche
#define POSITION_INIT_Y_NIV2 26

#define TEMPS_INTRO 3000           // ms du décompte 3-2-1 avant le départ

// Messages de test dans le moniteur série (1 = oui, 0 = non).
// À 9600 bauds, chaque caractère prend environ 1 ms et ralentit le jeu.
#define MESSAGES_SERIE 0

// Règles du jeu (constantes avec #define, cours 1 de Micro 2)
#define VIES_NIVEAU_1 5
#define VIES_NIVEAU_2 3
#define NB_COINS_GAGNER 20    // la partie est gagnée à 20 coins ; le record = le moins de tours, puis le moins de temps
#define COINS_FIN_PROCHE 17   // à partir de 17 coins, la ligne devient blanche pointillée et clignote

// Tunnel du niveau 2 : le haut du couloir de droite (x = 54 à 62)
// et le bas du couloir de gauche (x = 1 à 9) se connectent pour faire une boucle
#define TUNNEL_DECALAGE 53    // 54 - 1 : écart en x entre le couloir de droite et celui de gauche
#define TUNNEL_HAUT_Y 2       // en haut à droite : passage dans le tunnel quand y < 2
#define TUNNEL_BAS_Y 27       // en bas à gauche : passage dans le tunnel quand y > 27
#define SORTIE_BAS_Y 28       // sortie en bas à gauche : 32 - HAUTEUR_VOITURE_NS (rangées 28 à 31)
#define SORTIE_HAUT_Y 2       // sortie en haut à droite

extern Circuit carte;      // circuit de la partie (créé dans Jeu.cpp)
extern Voiture voiture;    // voiture du joueur (créée dans Jeu.cpp)

// Variables de la partie (créées dans Jeu.cpp)
extern int vies;                       // vies restantes
extern int coins;                      // coins ramassés
extern int tours;                      // tours complétés
extern bool checkpoint;                // vrai après le passage au checkpoint
extern unsigned long derniereSeconde;  // dernière seconde affichée dans le HUD
extern unsigned long tempsInvincible;  // millis() du dernier obstacle touché
extern unsigned long tempsFinPartie;   // millis() à la fin de la partie
extern unsigned long tempsIntro;       // millis() au début du décompte 3-2-1
extern bool introFinie;                // vrai quand le décompte est fini

void initJeu();
void etatJeu();
void finirPartie(bool gagne);
void etatFinTour();
