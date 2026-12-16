#pragma once

//**********************************************************
// Etats.h : états de la machine à états et couleurs du menu (enum, cours 6 de Micro 2).
// Les variables sont créées dans main.cpp et seulement déclarées ici avec extern.
//**********************************************************

// Couleur en cours de réglage dans le menu
enum Couleur{
  NOTHING,
  ROUGE,
  VERT,
  BLEU
};

// États de la machine à états du jeu
enum Etats
{
  Debut,
  Menu,
  ChoixNiveau,
  SelectionNiveau,
  ChoixCouleur,
  SelectionCouleur,
  GestionCouleur,
  Jeu,
  FinTour,
  Triche,
};

extern Couleur teinte;
extern Etats etatMachine;

void changerEtat(Etats nouvelEtat);