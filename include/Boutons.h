#pragma once
#include <Arduino.h>

//**********************************************************
// Boutons.h : mes boutons (port C), le bouton de l'encodeur (PG5) et l'encodeur.
// Je partage les appuis avec les autres fichiers grâce à extern.
// Modif: (5 décembre): nouveau fichier
//**********************************************************

#define ENC_CHA_ARD 3//Pin de l'encodeur channel A Arduino
#define ENC_CHA PE5   // pin de l'encodeur channel A
#define ENC_CHB_ARD 5 // pin de l'encodeur channel B Arduino
#define ENC_CHB PE3   // pin de l'encodeur channel B

#define bH PC2
#define bBAS PC7
#define bG PC1
#define bD PC3
#define bA PC6
#define bB PC4
#define bC PC5
#define bE PG5

#define TEMPS_LECTURE_BOUTONS 20   // ms entre deux lectures des boutons (anti-rebond)

extern volatile long encoderVal;

//Variable vraie seulement pendant la loop() où le bouton vient d'être appuyé
extern bool appuiHaut, appuiBas, appuiGauche, appuiDroite;
extern bool appuiA, appuiB, appuiC, appuiEnc;

void ISR_encodeur();
long lireEncodeur();
void resetEncodeur();
void lireBoutons();
