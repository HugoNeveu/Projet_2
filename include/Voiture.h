#pragma once

#include <Arduino.h>

// Taille de la voiture

#define LARGEUR_VOITURE_NS 3 // Nord-Sud (vers le haut ou le bas)

#define HAUTEUR_VOITURE_NS 4 // Modif: (5 décembre): nouvelle forme de l'auto (4 de long au lieu de 5)

#define LARGEUR_VOITURE_EO 4 // Est-Ouest (vers la gauche ou la droite) - Modif: (5 décembre): 4 au lieu de 5

#define HAUTEUR_VOITURE_EO 3

// Directions de la voiture

#define ARRET 0

#define DIR_HAUT 1

#define DIR_BAS 2

#define DIR_GAUCHE 3

#define DIR_DROITE 4

#define NITRO 3000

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

    void afficher(int couleur);                    // dessine la voiture avec le bon bitmap

    //bool dansLaMatrice(int x, int y, bool nordSud); // vrai si la voiture reste dans l'écran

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

    bool avance();    // vrai si btn_a est appuyé

    bool freine();    // vrai si btn_b est appuyé

    bool nitro();     // vrai si btn_c est appuyé

    void orienter();  // lit les flèches et change l'orientation

    void placerDepart(int x, int y);  // place la voiture (arrêtée, Est-Ouest) et la dessine

    void changerDirection(int dir);   // tourne la voiture (si elle a la place)

    void deplacer();                  // lit les boutons et avance d'un pixel quand le temps (millis) est passé

    void dessiner();                  // dessine la voiture avec sa couleur

    void effacer();                   // efface la voiture (en noir)

    bool collision();                 // Modif: (5 décembre): vrai si ma voiture touche un mur

    void teleporter(int x, int y);    // Modif: (5 décembre): tunnel du niveau 2 : je change de place en gardant ma direction

    bool pixelAllume(int x, int y);   // Modif: (5 décembre): vrai si ma voiture a un pixel allumé en (x, y) (pour les collisions comme MOMO_SPACE)

};
 