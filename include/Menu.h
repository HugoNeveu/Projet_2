#pragma once
#include <Arduino.h>
#include <Etats.h>

//**********************************************************
// Menu.h : écrans du menu (début, menu principal, niveau, couleur).
// Les fonctions sont définies dans Menu.cpp.
//**********************************************************

#define PIN_POTENTIOMETRE A6 // potentiomètre (réglage de la couleur de 0 à 255)

extern int choixDuNiveau;                 // niveau choisi (utilisé par le jeu)
extern int CouleurR, CouleurG, CouleurB;  // couleur choisie pour la voiture

void couleurVoitureMenu();
void etatdebut();
void etatmenu();
void etatchoixNiveau();
void selectionNiveau();
void etetchoixCouleur();
void etatSelectionCouleur();
void EtatGestionCouleur();
void EtatRouge();
void EtatVert();
void EtatBleu();
