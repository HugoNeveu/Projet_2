#pragma once

#include <Arduino.h>

#define HAUTEUR_LIGNE_EO 1

#define LARGEUR_LIGNE_EO 9

#define LARGEUR_LIGNE_EOB 8

#define HAUTEUR_LIGNE_NS 9

#define LARGEUR_LIGNE_NS 1

// Modif: (5 décembre): les 3 états de ma ligne de départ/arrivée (niveau 1)

#define LIGNE_DEPART 0   // blanche solide : je n'ai pas encore franchi le départ

#define LIGNE_TOUR 1     // jaune solide : la course est partie, c'est ma ligne de tour

#define LIGNE_FIN 2      // blanche pointillée qui clignote : la fin approche

// Modif: (5 décembre): la couleur de mes murs (Jeu.cpp s'en sert aussi pour le HUD du niveau 2)

#define MUR_R 100

#define MUR_B 80

#define MUR_G 3

#define HAUTEUR_CIRCUIT 32

#define LARGEUR_CIRCUIT 64

class Circuit{

    private:

    int niveau;

    int etatLigne;   // Modif: (5 décembre): LIGNE_DEPART, LIGNE_TOUR ou LIGNE_FIN

    public:

    //constructeur

    Circuit();

    Circuit(int niveau);

    //Get

    int getNiveau();

    int getEtatLigne();   // Modif: (5 décembre)

    //Set

    void setNiveau(int niveau);

    void setEtatLigne(int etatLigne);   // Modif: (5 décembre): Jeu.cpp change l'état de ma ligne pendant la course

    void afficheCircuit(int x, int y);

    void afficheLignes();   // Modif: (5 décembre): redessine seulement les lignes de départ/arrivée

    // Modif: (5 décembre): vrai si le pixel (x, y) est un mur dans le circuit du niveau actuel.

    // Je m'en sers pour placer l'obstacle et le jeton sur la piste, et pour les collisions de ma voiture.

    bool estMur(int x, int y);

    // Modif: (5 décembre): vrai si la direction dir est permise quand le centre de la voiture est en (x, y).

    // Niveau 1 : la course se fait dans le sens horaire, je ne peux pas aller à contresens.

    bool sensPermis(int x, int y, int dir);

};
 