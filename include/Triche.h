#pragma once
#include <Arduino.h>

//**********************************************************
// Triche.h : code de triche (ouvert depuis le menu). Quand la triche
// est activée, le nitro et les vies sont infinis.
// Les fonctions sont définies dans Triche.cpp.
//**********************************************************

// Animation de l'écran de triche : 75 images de 40 ms = 3 secondes
#define NB_IMAGES_TRICHE 75
#define TEMPS_IMAGE_TRICHE 40

// Icônes de l'animation (dessineIcone())
#define ICONE_ECLAIR 0
#define ICONE_COEUR 1
#define ICONE_INFINI 2

// Taille des bitmaps des icônes
#define LARGEUR_ECLAIR 6
#define HAUTEUR_ECLAIR 9
#define LARGEUR_COEUR 7
#define HAUTEUR_COEUR 6
#define LARGEUR_INFINI 11
#define HAUTEUR_INFINI 5

extern bool triche_active;   // vrai quand la triche est activée (créé dans Triche.cpp)

void etat_triche();
void code_triche();
void animationTricheOn(int temps);
void animationTricheOff(int temps);
void dessineBordure(int decalage, bool arcEnCiel);
void pixelBordure(int position, unsigned int couleur);
void afficheMotTriche(int temps, bool arcEnCiel);
void dessineIcone(int icone, int x, int y, unsigned int couleur);
bool pixelIcone(int icone, int i, int j);
