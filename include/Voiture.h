#pragma once
#include <Arduino.h>

//**********************************************************
// Voiture.h : classe Voiture (position, direction, couleur,
// déplacement, virages et collisions avec les murs).
//**********************************************************

// Taille de la voiture
#define LARGEUR_VOITURE_NS 3 // Nord-Sud (vers le haut ou le bas)
#define HAUTEUR_VOITURE_NS 4
#define LARGEUR_VOITURE_EO 4 // Est-Ouest (vers la gauche ou la droite)
#define HAUTEUR_VOITURE_EO 3

// Directions de la voiture
#define ARRET 0
#define DIR_HAUT 1
#define DIR_BAS 2
#define DIR_GAUCHE 3
#define DIR_DROITE 4

#define NITRO 3000           // durée maximale du nitro en ms
#define RECHARGE_NITRO 3000  // durée de la recharge du nitro en ms

class Voiture {
    private:
    int couleurR;  // rouge de 0 à 255
    int couleurG;  // vert de 0 à 255
    int couleurB;  // bleu de 0 à 255
    int posX;        // position X du coin en haut à gauche de la voiture
    int posY;        // position Y du coin en haut à gauche de la voiture
    int direction;   // ARRET, DIR_HAUT, DIR_BAS, DIR_GAUCHE ou DIR_DROITE
    bool voitureNS;  // true si la voiture est en position Nord-Sud, false si Est-Ouest
    unsigned long ancienDeplacement; // millis() du dernier déplacement
    bool nitroEnCours;               // vrai pendant une période de nitro
    bool nitroCharge;                // vrai quand le nitro est prêt
    unsigned long debutNitro;        // millis() du début du nitro en cours
    unsigned long finNitro;          // millis() de la fin du dernier nitro (début de la recharge)
    unsigned long dernierNitro;      // millis() du dernier appel où le nitro était actif

    void afficher(int couleur);      // dessine la voiture avec le bitmap de sa direction

    public:
    Voiture();
    Voiture(int couleurR, int couleurG, int couleurB);

    int getCouleurR();
    void setCouleurR(int couleurR);
    int getCouleurG();
    void setCouleurG(int couleurG);
    int getCouleurB();
    void setCouleurB(int couleurB);
    int getPosX();
    int getPosY();
    int getDirection();

    bool avance();    // vrai si le bouton A est appuyé
    bool freine();    // vrai si le bouton B est appuyé
    bool nitro();     // vrai si le nitro est actif (C tenu, nitro chargé)
    void rechargerNitro(); // nitro chargé (début de partie)
    void orienter();  // lit les flèches et change la direction

    void placerDepart(int x, int y);  // place la voiture (arrêtée, Est-Ouest) et la dessine
    void changerDirection(int dir);   // tourne la voiture si elle a la place
    void deplacer();                  // lit les boutons et avance d'un pixel quand le temps est passé
    void dessiner();                  // dessine la voiture avec sa couleur
    void effacer();                   // efface la voiture (en noir)
    bool collision();                 // vrai si la voiture touche un mur
    void teleporter(int x, int y);    // change la position en gardant la direction (tunnel du niveau 2)
    bool pixelAllume(int x, int y);   // vrai si la voiture a un pixel allumé en (x, y)
};
