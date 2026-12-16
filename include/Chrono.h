#pragma once
#include <Arduino.h>

//**********************************************************
// Chrono.h : chronomètre de la course avec le Timer3 (cours 10 et 11
// de Micro 2). Le Timer3 déborde une fois par seconde et son
// interruption ajoute 1 à secondesChrono.
// Le Timer0 reste à millis() (déplacements, nitro, boutons, jetons,
// clignotements) et le Timer1 reste à la librairie de la matrice
// (ISR(TIMER1_OVF_vect) dans MOMO_RGB_Matrix.cpp).
// Les fonctions sont définies dans Chrono.cpp.
//**********************************************************

// Calcul du cours 10 de Micro 2 pour 1 seconde :
//   16 000 000 / 256 (prédiviseur) = 62 500 coups par seconde
//   Timer3 = 16 bits, donc 65 536 valeurs : 65 536 - 62 500 = 3036
#define CHRONO_DEPART 3036    // valeur de départ de TCNT3 : débordement après 1 seconde

extern volatile unsigned long secondesChrono; // secondes de la course, modifiées par l'interruption

void initChrono();
void remettreChrono();
unsigned long lireChrono();
