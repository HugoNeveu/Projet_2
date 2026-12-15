//**********************************************************

// Obstacle.cpp : mon obstacle rouge de 2x2 pixels qui change de place

// toutes les 2 secondes. Si je le touche, je perds une vie.

//**********************************************************

#include <Arduino.h>

#include <MOMO_RGB_Matrix.h>

#include <Obstacle.h>

#include <Circuit.h>

#include <Voiture.h>

#include <Jeu.h>        // Modif: (5 décembre): pour positionLibre()

extern MOMO_RGB_Matrix matrix;

extern int coins;   // Modif: (5 décembre): mes coins (créés dans Jeu.cpp) pour la difficulté

// La forme de mon obstacle : un carré de 2x2 (tableau 2D, cours 2 de Micro 2)

bool bitmap_Obstacle[HAUTEUR_OBJ][LARGEUR_OBJ]{

    1, 1,

    1, 1,

};

// Je dessine l'obstacle en rouge à (obstacleX, obstacleY)

void Obstacle::afficher_objet(int obstacleX, int obstacleY){

    for(int i = 0; i < HAUTEUR_OBJ; i++){

        for(int j = 0; j < LARGEUR_OBJ; j++){

            if(bitmap_Obstacle[i][j]){ // Modif: (5 décembre): je teste la case [i][j] du bitmap

                matrix.drawPixel(obstacleX + j, obstacleY + i, matrix.Color888(255, 0, 0)); // Modif: (5 décembre): rouge (le rouge n'est pas touché par l'inversion vert/bleu, cours 4 de Micro 2)

            }

        }

    }

}

// J'efface l'obstacle à (obstacleX, obstacleY) en le redessinant en noir

void Obstacle::effacer_objet(int obstacleX, int obstacleY){

    for(int i = 0; i < HAUTEUR_OBJ; i++){

        for(int j = 0; j < LARGEUR_OBJ; j++){

            if(bitmap_Obstacle[i][j]){ // Modif: (5 décembre): je teste la case [i][j] du bitmap

                matrix.drawPixel(obstacleX + j, obstacleY + i, matrix.Color888(0, 0, 0));

            }

        }

    }

}

// Spawn les objets, en utilisant la bitmap Circuit pour déterminer les positions où les obstacles peuvent apparaître. 

// Les obstacles apparaissent à des intervalles de temps définis par spawnInterval, il apparait seulement sur les 0, 

// si l'espace est libre, sans depasser les limites de la matrice.

bool Obstacle::spawn_objet(int ancienX, int ancienY){

    static unsigned long lastSpawnTime = 0; // millis() du dernier spawn (static : garde sa valeur entre les appels, cours 1 de Micro 2)

    unsigned long currentTime = millis();   // temps actuel

    // Modif: (5 décembre): comme check_level() de MOMO_SPACE : plus j'ai de coins, plus les obstacles

    // apparaissent vite (-250 ms à chaque 5 coins : 2000, 1750, 1500, 1250 ms)

    unsigned long spawnInterval = 2000 - (coins / 5) * 250;

    if (currentTime - lastSpawnTime >= spawnInterval) {

        lastSpawnTime = currentTime;

        // Modif: (5 décembre): Je tire une position au hasard (random, cours 2 de Micro 2 : le max est exclu)

        int positionX = random(0, LARGEUR_CIRCUIT - LARGEUR_OBJ + 1); // Modif: (5 décembre): je garde l'ancienne position

        int positionY = random(0, HAUTEUR_CIRCUIT - HAUTEUR_OBJ + 1); // tant que la nouvelle n'est pas validée

        // Vérifie si l'espace est libre pour spawn l'obstacle

        // Modif: (5 décembre): la vérification (murs + 1 pixel autour, voiture, autres obstacles et jetons)

        // est maintenant dans positionLibre() de Jeu.cpp, la même pour les obstacles et les jetons

        bool espaceLibre = positionLibre(positionX, positionY, LARGEUR_OBJ, HAUTEUR_OBJ);

        if (espaceLibre) {

            effacer_objet(ancienX, ancienY); // Modif: (5 décembre): j'efface le plus vieil obstacle (celui de cette case du tableau)

            nouveauX = positionX;            // Modif: (5 décembre): je garde la nouvelle position dans mes attributs

            nouveauY = positionY;

            afficher_objet(nouveauX, nouveauY);

            return true;  // Modif: (5 décembre): un obstacle a été placé

        }

    }

    return false;         // Modif: (5 décembre): rien de placé cette fois-ci

}

// Modif: (5 décembre): Get de la position que je viens de placer (méthodes d'accès, cours 7 de Micro 2)

int Obstacle::getNouveauX(){

    return nouveauX;

}

int Obstacle::getNouveauY(){

    return nouveauY;

}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (check_kill)

// Comme pour la balle qui touche un ennemi dans MOMO_SPACE, je vérifie pixel par pixel :

// pour chaque pixel allumé de l'obstacle, je regarde si ma voiture a un pixel allumé au même endroit.

// Paramètres: obstacleX, obstacleY = position de l'obstacle

// Retour: vrai si l'obstacle touche ma voiture

//***************************************************************

bool Obstacle::touche_voiture(int obstacleX, int obstacleY){

    for(int i = 0; i < HAUTEUR_OBJ; i++){        // lignes

        for(int j = 0; j < LARGEUR_OBJ; j++){    // colonnes

            if(bitmap_Obstacle[i][j] == 1 && voiture.pixelAllume(obstacleX + j, obstacleY + i)){

                return true;

            }

        }

    }

    return false;

}
 