#pragma once
#include <Arduino.h>
#include <Etats.h>

//**********************************************************
// Menu.h : les écrans de mon menu (début, niveau, couleur)
// Modif: (5 décembre): nouveau fichier
//**********************************************************

#define PIN_POTENTIOMETRE A6 // potentiomètre (vitesse de la voiture)

extern int choixDuNiveau;                 // le niveau que j'ai choisi (le jeu s'en sert)
extern int CouleurR, CouleurG, CouleurB;  // la couleur que j'ai choisie pour la voiture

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
