#pragma once

#include <Arduino.h>

#include <Circuit.h>

#include <Voiture.h>

#include <Obstacle.h>

#include <Jeton.h>

//**********************************************************

// Jeu.h : ma partie (circuit, voiture, obstacle, jeton, HUD, vies, tours)

// Modif: (5 décembre): nouveau fichier

//**********************************************************

#define TEMPS_FIN_TOUR 5000        // ms d'affichage du temps et des coins

#define TEMPS_INVINCIBLE 1000      // ms sans perdre de coin après un obstacle

// Define voiture size

#define POSITION_INIT_X 30

#define POSITION_INIT_Y 25 // Modif: (5 décembre): je pars sur la piste du bas (à 15, j'étais dans le mur du milieu)

// Modif: (5 décembre): départ du niveau 2 : sous sa ligne blanche, en bas à gauche

#define POSITION_INIT_X_NIV2 3

#define POSITION_INIT_Y_NIV2 26

// Modif: (5 décembre): décompte 3-2-1 avant le départ (déplacé de main.cpp)

#define TEMPS_INTRO 3000           // ms de l'animation d'intro

// Modif: (5 décembre): messages de test dans le moniteur série (1 = oui, 0 = non).

// À 9600 bauds, chaque caractère prend environ 1 ms : ça ralentit le jeu.

#define MESSAGES_SERIE 0

// Modif: (5 décembre): mes 3 DEL RGB (déplacées de main.cpp) : elles montrent mes vies

#define DELR1 PG2

#define DELG1 PG1

#define DELB1 PG0

#define DELR2 PL7

#define DELG2 PL6

#define DELB2 PL5

#define DELR3 PL4

#define DELG3 PL3

#define DELB3 PL2

// Modif: (5 décembre): Mes règles du jeu et mon HUD (constantes avec #define, cours 1 de Micro 2)

#define VIES_NIVEAU_1 5

#define VIES_NIVEAU_2 3       // à ajuster selon la difficulté que je veux

#define NB_COINS_GAGNER 20    // je dois ramasser 20 coins pour gagner

#define COINS_FIN_PROCHE 17   // Modif: (5 décembre): à 17 coins (il m'en manque 3), ma ligne devient blanche pointillée et clignote

#define HUD_X 11              // intérieur du rectangle du niveau 1 (je garde la bordure)

#define HUD_Y 11

#define HUD_L 42

#define HUD_H 10

// Modif: (5 décembre): HUD du niveau 2 : sur la rangée du haut (y = 0), dans la bande x = 1 à 10

// à gauche du mur x = 11 (la rangée y = 1 est un mur : ma voiture ne peut pas y aller). 1 pixel par vie et par tour.

#define HUD2_Y 0

#define HUD2_VIES_X 1      

#define HUD2_TOURS_X 13       // mes tours partent de la gauche

#define HUD2_TOURS_MAX 6      // x = 1 à 6 (je garde x = 7 comme espace avant les vies)

// Modif: (5 décembre): tunnel du niveau 2 : le haut du couloir de droite (x = 54 à 62)

// et le bas du couloir de gauche (x = 1 à 9) se connectent pour faire une boucle

#define TUNNEL_DECALAGE 53    // 54 - 1 : écart en x entre le couloir de droite et celui de gauche

#define TUNNEL_HAUT_Y 2       // en haut à droite : je passe dans le tunnel quand y < 2

#define TUNNEL_BAS_Y 27       // en bas à gauche : je passe dans le tunnel quand y > 27

#define SORTIE_BAS_Y 28       // je ressors en bas à gauche : 32 - HAUTEUR_VOITURE_NS (rangées 28 à 31)

#define SORTIE_HAUT_Y 2       // je ressors en haut à droite

// Modif: (5 décembre): records dans l'EEPROM (pris du jeu MOMO_SPACE, déplacé de main.cpp)

// Pour chaque niveau, 4 cases : meilleurs tours (2 octets) puis temps de ce record (2 octets).

// Niveau 1 = cases 0 à 3, niveau 2 = cases 4 à 7.

#define ADRESSE_EEPROM_TEMPS 0     // adresse de départ des meilleurs temps dans l'EEPROM

#define TAILLE_RECORD 4            // nombre de cases EEPROM par niveau

// Modif: (5 décembre): plusieurs obstacles et plusieurs jetons en même temps

#define NB_OBSTACLES 5        // obstacles sur la piste en même temps

#define NB_JETONS 4           // jetons sur la piste en même temps

// Modif: (5 décembre): un objet dépassé disparaît (comme l'ennemi qui sort de l'écran dans MOMO_SPACE)

#define DISTANCE_DEPASSE 6    // l'objet est dépassé s'il est à moins de 6 pixels derrière ma voiture

#define ECART_DEPASSE 6       // et à moins de 6 pixels sur le côté (même couloir de la piste)

extern Circuit carte;

extern Voiture voiture;

void initJeu();

void etatJeu();

void etatFinTour();

// Modif: (5 décembre): pris du jeu MOMO_SPACE : records dans l'EEPROM

void ecrireHighScore(int adresse, int score);

int lireHighScore(int adresse);

// Modif: (5 décembre): vrai si un obstacle ou un jeton peut apparaître à (x, y)

bool positionLibre(int x, int y, int largeur, int hauteur);   // Modif: (5 décembre): j'utilise directement mon circuit carte (plus de référence)
 