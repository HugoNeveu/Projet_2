#pragma once
#include <Arduino.h>
#include <Circuit.h>

//**********************************************************
// Obstacle.h : classe Obstacle, un carré rouge de 2x2 pixels qui
// apparaît au hasard sur la piste. Le toucher fait perdre une vie.
//**********************************************************

#define HAUTEUR_OBJ 2
#define LARGEUR_OBJ 2

class Obstacle{
    private:
    // Dernière position tirée au hasard (lue par le jeu avec les Get, cours 7 de Micro 2)
    int nouveauX;
    int nouveauY;

    public:
    void afficher_objet(int objetX, int objetY);   // dessine l'obstacle (rouge) à la position donnée
    void effacer_objet(int objetX, int objetY);    // efface l'obstacle (en noir)
    bool touche_voiture(int objetX, int objetY);   // collision pixel par pixel avec la voiture
    bool spawn_objet(int ancienX, int ancienY);    // vrai quand un nouvel obstacle vient d'être placé
    int getNouveauX();
    int getNouveauY();
};