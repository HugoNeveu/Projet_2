#pragma once
#include <Arduino.h>
#include <Circuit.h>

#define HAUTEUR_OBJ 2
#define LARGEUR_OBJ 2

class Obstacle{
    public:
    void afficher_objet(int objetX, int objetY);
    void effacer_objet(int objetX, int objetY);
    bool touche_voiture(int objetX, int objetY);   // Modif: (5 décembre): collision pixel par pixel, comme check_kill() de MOMO_SPACE
    // Modif: (5 décembre): je passe le circuit en paramètre pour savoir où sont les murs
    // Modif: (5 décembre): avec & (référence), la position tirée au hasard revient dans ObstacleX / ObstacleY
    // (même idée que le passage par adresse du cours 6)
    // Modif: (5 décembre): bool -> vrai quand un obstacle vient d'être placé (le jeu passe alors à la case suivante du tableau)
    bool spawn_objet(int &objetX, int &objetY, Circuit &circuit);
};
