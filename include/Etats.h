#pragma once

//**********************************************************

// Etats.h : les états de ma machine à états et les couleurs du menu (enum, cours 6 de Micro 2)

// Je crée les variables dans main.cpp, ici je les déclare seulement avec extern.

// Modif: (5 décembre): nouveau fichier, les enum étaient avant dans main.cpp

//**********************************************************

enum Couleur{

  NOTHING,

  ROUGE,

  VERT,

  BLEU

};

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
 