#pragma once
#include <Arduino.h>

//**********************************************************
// Circuit.h : classe Circuit (murs des 2 niveaux, lignes de
// départ/arrivée et sens de la course). Les circuits sont lus
// dans l'EEPROM (voir MemoireEEPROM.h).
//**********************************************************

// Taille des lignes de départ/arrivée
#define HAUTEUR_LIGNE_EO 1
#define LARGEUR_LIGNE_EO 9
#define LARGEUR_LIGNE_EOB 9
#define HAUTEUR_LIGNE_NS 9
#define LARGEUR_LIGNE_NS 1

// États de la ligne de départ/arrivée du niveau 1
#define LIGNE_DEPART 0   // blanche solide : le départ n'est pas encore franchi
#define LIGNE_TOUR 1     // jaune solide : la course est partie, c'est la ligne de tour
#define LIGNE_FIN 2      // blanche pointillée qui clignote : la fin approche

// Couleur des murs (Jeu.cpp s'en sert aussi pour le HUD du niveau 2)
#define MUR_R 100
#define MUR_B 80
#define MUR_G 3

#define HAUTEUR_CIRCUIT 32
#define LARGEUR_CIRCUIT 64

class Circuit{
    private:
    int niveau;      // niveau du circuit : 1 ou 2
    int etatLigne;   // LIGNE_DEPART, LIGNE_TOUR ou LIGNE_FIN

    public:
    //constructeur
    Circuit();
    Circuit(int niveau);

    //Get
    int getNiveau();
    int getEtatLigne();

    //Set
    void setNiveau(int niveau);
    void setEtatLigne(int etatLigne);

    void afficheCircuit(int x, int y);       // dessine les murs et les lignes du niveau actuel
    void afficheLignes();                    // redessine seulement les lignes de départ/arrivée
    bool estMur(int x, int y);               // vrai si le pixel (x, y) est un mur (ou hors de l'écran)
    bool sensPermis(int x, int y, int dir);  // vrai si la direction dir respecte le sens de la course
};