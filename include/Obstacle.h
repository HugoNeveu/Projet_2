#pragma once

#include <Arduino.h>

#include <Circuit.h>

#define HAUTEUR_OBJ 2

#define LARGEUR_OBJ 2

class Obstacle{

    private:

    // Modif: (5 décembre): la position que je viens de tirer au hasard (le jeu la lit avec les Get, cours 7 de Micro 2)

    int nouveauX;

    int nouveauY;

    public:

    void afficher_objet(int objetX, int objetY);

    void effacer_objet(int objetX, int objetY);

    bool touche_voiture(int objetX, int objetY);   // Modif: (5 décembre): collision pixel par pixel, comme check_kill() de MOMO_SPACE

    // Modif: (5 décembre): bool -> vrai quand un obstacle vient d'être placé (le jeu passe alors à la case suivante du tableau)

    // Modif: (5 décembre): sans référence ni pointeur : je reçois l'ancienne position (pour l'effacer)

    // et la nouvelle reste dans mes attributs : le jeu la lit avec getNouveauX() et getNouveauY()

    bool spawn_objet(int ancienX, int ancienY);

    int getNouveauX();

    int getNouveauY();

};
 