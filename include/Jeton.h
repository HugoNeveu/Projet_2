#pragma once
#include <Arduino.h>
#include <Circuit.h>

//**********************************************************
// Jeton.h : classe Jeton, un coin jaune de 2x2 pixels qui apparaît
// au hasard sur la piste. Le toucher donne un coin au joueur.
// Les méthodes sont définies dans Jeton.cpp.
//**********************************************************

#define HAUTEUR_JETON 2
#define LARGEUR_JETON 2
#define INTERVALLE_JETON 1000   // ms entre l'apparition de deux jetons (pour tous les jetons)

class Jeton{
    private:
    // Dernière position tirée au hasard (lue par le jeu avec les Get, cours 7 de Micro 2)
    int nouveauX;
    int nouveauY;

    public:
    void afficher_jeton(int jetonX, int jetonY);   // dessine le jeton (jaune) à la position donnée
    void effacer_jeton(int jetonX, int jetonY);    // efface le jeton (en noir)
    bool touche_voiture(int jetonX, int jetonY);   // collision pixel par pixel avec la voiture
    bool spawn_jeton(int ancienX, int ancienY);    // vrai quand un nouveau jeton vient d'être placé
    int getNouveauX();
    int getNouveauY();
};
