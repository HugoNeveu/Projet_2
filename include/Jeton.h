#pragma once

#include <Arduino.h>

#include <Circuit.h>

//**********************************************************

// Jeton.h : mon jeton (coin) de 2x2 pixels, que j'ai fait comme mon Obstacle.

// Il apparaît au hasard sur la piste toutes les quelques secondes.

// Quand ma voiture le touche, je gagne un coin au lieu de perdre une vie.

// Modif: (5 décembre): nouvelle classe Jeton

//**********************************************************

#define HAUTEUR_JETON 2

#define LARGEUR_JETON 2

class Jeton{

    private:

    // Modif: (5 décembre): la position que je viens de tirer au hasard (le jeu la lit avec les Get, cours 7 de Micro 2)

    int nouveauX;

    int nouveauY;

    public:

    void afficher_jeton(int jetonX, int jetonY);   // dessine le jeton (jaune) à la position donnée

    void effacer_jeton(int jetonX, int jetonY);    // efface le jeton (en noir)

    bool touche_voiture(int jetonX, int jetonY);   // Modif: (5 décembre): collision pixel par pixel, comme check_kill() de MOMO_SPACE

    // Modif: (5 décembre): bool -> vrai quand un jeton vient d'être placé (comme l'obstacle)

    // Modif: (5 décembre): sans référence ni pointeur : je reçois l'ancienne position (pour l'effacer)

    // et la nouvelle reste dans mes attributs : le jeu la lit avec getNouveauX() et getNouveauY()

    bool spawn_jeton(int ancienX, int ancienY);

    int getNouveauX();

    int getNouveauY();

};
 