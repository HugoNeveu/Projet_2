#pragma once
#include <Arduino.h>

//**********************************************************
// Boutons.h : boutons du port C, bouton de l'encodeur (PG5) et encodeur rotatif.
// Les variables d'appui sont partagées avec les autres fichiers grâce à extern.
// Les fonctions sont définies dans Boutons.cpp.
//**********************************************************

#define ENC_CHA_ARD 3 // broche Arduino du channel A de l'encodeur
#define ENC_CHA PE5   // bit du channel A de l'encodeur (port E)
#define ENC_CHB_ARD 5 // broche Arduino du channel B de l'encodeur
#define ENC_CHB PE3   // bit du channel B de l'encodeur (port E)

// Bits des boutons sur le port C, et du bouton de l'encodeur sur le port G
#define bH PC2
#define bBAS PC7
#define bG PC1
#define bD PC3
#define bA PC6
#define bB PC4
#define bC PC5
#define bE PG5

#define TEMPS_LECTURE_BOUTONS 20   // ms entre deux lectures des boutons (anti-rebond)

extern volatile long encoderVal;   // compte de l'encodeur, modifié par l'interruption

// Vraies seulement pendant la loop() où le bouton vient d'être appuyé (front)
extern bool appuiHaut, appuiBas, appuiGauche, appuiDroite;
extern bool appuiA, appuiB, appuiC, appuiEnc;

void ISR_encodeur();
long lireEncodeur();
void resetEncodeur();
void lireBoutons();