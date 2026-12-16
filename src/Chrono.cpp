//**********************************************************
// Chrono.cpp : chronomètre de la course avec le Timer3, en mode normal
// avec interruption au débordement (cours 10 de Micro 2).
// Les registres sont réglés avec setBit (bits_manip, cours 3 de Micro 2).
//**********************************************************

#include <Arduino.h>
#include <bits_manip.h> // setBit pour les registres du Timer3
#include <Chrono.h>

// volatile : la variable change dans l'interruption (cours 9 de Micro 2)
volatile unsigned long secondesChrono = 0;

//***************************************************************
// initChrono règle le Timer3 : mode normal, prédiviseur 256
// (CS30 = 0, CS31 = 0, CS32 = 1) et interruption au débordement.
// TCCR3A et TCCR3B sont d'abord mis à 0, car Arduino règle le Timer3
// en PWM au démarrage. Avec TCCR3A à 0, les broches 2, 3 et 5 restent
// libres (l'encodeur est sur les broches 3 et 5).
// Appelée par : setup() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void initChrono()
{
  TCCR3A = 0;
  TCCR3B = 0;
  TCNT3 = CHRONO_DEPART;            // 62 500 coups avant le premier débordement
  secondesChrono = 0;
  TIMSK3 = setBit(TIMSK3, TOIE3);   // interruption au débordement du Timer3
  TCCR3B = setBit(TCCR3B, CS32);    // prédiviseur 256 : le Timer3 démarre
}

//***************************************************************
// ISR du Timer3 : appelée une fois par seconde, au débordement.
// TCNT3 est remis à sa valeur de départ pour que la prochaine
// seconde dure aussi 62 500 coups.
// Appelée par : le Timer3 (interruption au débordement)
//***************************************************************
ISR(TIMER3_OVF_vect)
{
  TCNT3 = CHRONO_DEPART;
  secondesChrono++;
}

//***************************************************************
// remettreChrono remet le chronomètre à 0 seconde. Les interruptions
// sont bloquées pendant le changement, pour que l'ISR ne modifie pas
// TCNT3 et secondesChrono en même temps (cours 9 de Micro 2).
// Appelée par : initJeu() (Jeu.cpp), afficheDecompte() (HUD.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void remettreChrono()
{
  noInterrupts();
  TCNT3 = CHRONO_DEPART;   // la première seconde dure une seconde complète
  secondesChrono = 0;
  interrupts();
}

//***************************************************************
// lireChrono retourne les secondes de la course. La lecture se fait
// avec les interruptions bloquées, comme lireEncodeur() : un unsigned
// long prend 4 octets et l'ISR pourrait le changer au milieu de la
// lecture.
// Appelée par : etatJeu() (Jeu.cpp), finirPartie() (Jeu.cpp),
//               afficheHUD() (HUD.cpp)
// Paramètres: aucun
// Retour: secondes écoulées depuis le départ de la course
//***************************************************************
unsigned long lireChrono()
{
  noInterrupts();
  unsigned long secondes = secondesChrono;
  interrupts();
  return secondes;
}
