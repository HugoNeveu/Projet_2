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
    public:
    void afficher_jeton(int jetonX, int jetonY);   // dessine le jeton (jaune) à la position donnée
    void effacer_jeton(int jetonX, int jetonY);    // efface le jeton (en noir)
    bool touche_voiture(int jetonX, int jetonY);   // Modif: (5 décembre): collision pixel par pixel, comme check_kill() de MOMO_SPACE
    // avec & (référence), la position que je tire au hasard revient dans JetonX / JetonY du jeu
    // (même idée que le passage par adresse du cours 6)
    // Modif: (5 décembre): bool -> vrai quand un jeton vient d'être placé (comme l'obstacle)
    bool spawn_jeton(int &jetonX, int &jetonY, Circuit &circuit);
};
