//**********************************************************

// Jeton.cpp : mon jeton (coin) de 2x2 pixels, fait comme mon Obstacle

// Modif: (5 décembre): nouvelle classe Jeton

//**********************************************************

#include <Arduino.h>

#include <MOMO_RGB_Matrix.h>

#include <Jeton.h>

#include <Obstacle.h>

#include <Circuit.h>

#include <Voiture.h>

#include <Jeu.h>        // Modif: (5 décembre): pour positionLibre()

extern MOMO_RGB_Matrix matrix;

// La forme de mon jeton : un carré de 2x2 (tableau 2D, cours 2 de Micro 2)

bool bitmap_Jeton[HAUTEUR_JETON][LARGEUR_JETON]{

    1, 1,

    1, 1,

};

// Je dessine le jeton à (jetonX, jetonY).

// La librairie inverse le vert et le bleu : Color888(rouge, bleu, vert) (cours 4 de Micro 2).

// Donc pour du JAUNE (rouge + vert), j'écris Color888(255, 0, 255).

void Jeton::afficher_jeton(int jetonX, int jetonY){

    for(int i = 0; i < HAUTEUR_JETON; i++){

        for(int j = 0; j < LARGEUR_JETON; j++){

            if(bitmap_Jeton[i][j]){

                matrix.drawPixel(jetonX + j, jetonY + i, matrix.Color888(255, 0, 255));

            }

        }

    }

}

// J'efface le jeton à (jetonX, jetonY) en le redessinant en noir

void Jeton::effacer_jeton(int jetonX, int jetonY){

    for(int i = 0; i < HAUTEUR_JETON; i++){

        for(int j = 0; j < LARGEUR_JETON; j++){

            if(bitmap_Jeton[i][j]){

                matrix.drawPixel(jetonX + j, jetonY + i, matrix.Color888(0, 0, 0));

            }

        }

    }

}

// Même fonctionnement que mon Obstacle::spawn_objet :

// toutes les spawnInterval ms, je tire une position au hasard.

// Le jeton apparaît seulement sur la piste, pas collé sur une bordure, sur un obstacle,

// sur un autre jeton ou sur ma voiture. Si la position est bonne, j'efface le plus vieux jeton.

bool Jeton::spawn_jeton(int ancienX, int ancienY){

    static unsigned long lastSpawnTime = 0;     // millis() du dernier spawn (static : garde sa valeur, cours 1 de Micro 2)

    unsigned long currentTime = millis();

    unsigned long spawnInterval = 5000;   // ms entre les spawns (plus long que l'obstacle pour que j'aie le temps de l'attraper)

    if (currentTime - lastSpawnTime >= spawnInterval) {

        lastSpawnTime = currentTime;

        // Je tire une position au hasard (random, cours 2 de Micro 2 : le max est exclu)

        int positionX = random(0, LARGEUR_CIRCUIT - LARGEUR_JETON + 1);

        int positionY = random(0, HAUTEUR_CIRCUIT - HAUTEUR_JETON + 1);

        // Modif: (5 décembre): même vérification que l'obstacle : murs + 1 pixel autour, voiture, autres obstacles et jetons

        bool espaceLibre = positionLibre(positionX, positionY, LARGEUR_JETON, HAUTEUR_JETON);

        if (espaceLibre) {

            effacer_jeton(ancienX, ancienY);   // Modif: (5 décembre): j'efface le plus vieux jeton (celui de cette case du tableau)

            nouveauX = positionX;              // Modif: (5 décembre): je garde la nouvelle position dans mes attributs

            nouveauY = positionY;

            afficher_jeton(nouveauX, nouveauY);

            return true;  // Modif: (5 décembre): un jeton a été placé

        }

    }

    return false;         // Modif: (5 décembre): rien de placé cette fois-ci

}

// Modif: (5 décembre): Get de la position que je viens de placer (méthodes d'accès, cours 7 de Micro 2)

int Jeton::getNouveauX(){

    return nouveauX;

}

int Jeton::getNouveauY(){

    return nouveauY;

}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (check_kill)

// Comme pour la balle qui touche un ennemi dans MOMO_SPACE, je vérifie pixel par pixel :

// pour chaque pixel allumé de le jeton, je regarde si ma voiture a un pixel allumé au même endroit.

// Paramètres: jetonX, jetonY = position de le jeton

// Retour: vrai si le jeton touche ma voiture

//***************************************************************

bool Jeton::touche_voiture(int jetonX, int jetonY){

    for(int i = 0; i < HAUTEUR_JETON; i++){        // lignes

        for(int j = 0; j < LARGEUR_JETON; j++){    // colonnes

            if(bitmap_Jeton[i][j] == 1 && voiture.pixelAllume(jetonX + j, jetonY + i)){

                return true;

            }

        }

    }

    return false;

}
 