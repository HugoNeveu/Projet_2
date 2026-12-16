//**********************************************************
// Obstacle.cpp : méthodes de la classe Obstacle.
// L'obstacle est un carré rouge de 2x2 pixels placé au hasard sur la
// piste. Plus le joueur a de coins, plus les obstacles apparaissent
// vite. Le toucher fait perdre une vie.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Obstacle.h>
#include <Circuit.h>
#include <Voiture.h>
#include <Jeu.h>        // l'objet voiture
#include <Objets.h>     // positionLibre()

extern MOMO_RGB_Matrix matrix;
extern int coins;   // coins du joueur (créés dans Jeu.cpp), pour la difficulté

// Forme de l'obstacle : un carré de 2x2 (tableau 2D, cours 2 de Micro 2)
bool bitmap_Obstacle[HAUTEUR_OBJ][LARGEUR_OBJ]{
    1, 1,
    1, 1,
};

//***************************************************************
// spawn_objet tire une position au hasard toutes les spawnInterval ms.
// Si positionLibre() accepte la position, l'ancien obstacle de cette
// case du tableau est effacé et le nouveau est dessiné. La nouvelle
// position est gardée dans nouveauX et nouveauY (lue avec les Get).
// L'intervalle diminue de 250 ms à chaque 5 coins (2000, 1750, 1500,
// 1250 ms), comme check_level() du jeu MOMO_SPACE.
// Appelée par : gerer_obstacles() (Objets.cpp)
// Paramètres: ancienX, ancienY = position de l'obstacle à remplacer
// Retour: vrai si un nouvel obstacle vient d'être placé
//***************************************************************
bool Obstacle::spawn_objet(int ancienX, int ancienY){
    static unsigned long lastSpawnTime = 0; // millis() du dernier spawn (static : garde sa valeur entre les appels, cours 1 de Micro 2)
    unsigned long currentTime = millis();
    unsigned long spawnInterval = 2000 - (coins / 5) * 250;

    // Intervalle écoulé : un essai d'apparition, à chaque loop() de l'état Jeu pour une case libre (spawn_objet())
    if (currentTime - lastSpawnTime >= spawnInterval) {
        lastSpawnTime = currentTime;
        // Position au hasard (random, cours 2 de Micro 2 : le max est exclu)
        int positionX = random(0, LARGEUR_CIRCUIT - LARGEUR_OBJ + 1);
        int positionY = random(0, HAUTEUR_CIRCUIT - HAUTEUR_OBJ + 1);
        // Murs + 1 pixel autour, voiture, autres obstacles et jetons
        bool espaceLibre = positionLibre(positionX, positionY, LARGEUR_OBJ, HAUTEUR_OBJ);
        // Position acceptée : ancien obstacle effacé, nouveau dessiné (spawn_objet())
        if (espaceLibre) {
            effacer_objet(ancienX, ancienY);
            nouveauX = positionX;
            nouveauY = positionY;
            afficher_objet(nouveauX, nouveauY);
            return true;
        }
    }
    return false;
}

//***************************************************************
// effacer_objet efface l'obstacle en le redessinant en noir.
// Appelée par : efface_obstacles() (Objets.cpp),
//               spawn_objet() (Obstacle.cpp)
// Paramètres: obstacleX, obstacleY = position de l'obstacle
// Retour: aucun
//***************************************************************
void Obstacle::effacer_objet(int obstacleX, int obstacleY){
    // Parcourt les 2 x 2 pixels du obstacle pour les effacer (effacer_objet())
    for(int i = 0; i < HAUTEUR_OBJ; i++){
        for(int j = 0; j < LARGEUR_OBJ; j++){
            if(bitmap_Obstacle[i][j]){
                matrix.drawPixel(obstacleX + j, obstacleY + i, matrix.Color888(0, 0, 0));
            }
        }
    }
}

//***************************************************************
// afficher_objet dessine l'obstacle en rouge (le rouge n'est pas
// touché par l'inversion vert/bleu de la librairie, cours 4 de Micro 2).
// Appelée par : affiche_obstacles() (Objets.cpp),
//               spawn_objet() (Obstacle.cpp)
// Paramètres: obstacleX, obstacleY = position de l'obstacle
// Retour: aucun
//***************************************************************
void Obstacle::afficher_objet(int obstacleX, int obstacleY){
    // Parcourt les 2 x 2 pixels du obstacle pour les dessiner (afficher_objet())
    for(int i = 0; i < HAUTEUR_OBJ; i++){
        for(int j = 0; j < LARGEUR_OBJ; j++){
            if(bitmap_Obstacle[i][j]){
                matrix.drawPixel(obstacleX + j, obstacleY + i, matrix.Color888(255, 0, 0));
            }
        }
    }
}

//***************************************************************
// getNouveauX donne la position X du dernier objet placé (méthode
// d'accès, cours 7 de Micro 2).
// Appelée par : gerer_obstacles() (Objets.cpp)
// Paramètres: aucun
// Retour: la coordonnée X
//***************************************************************
int Obstacle::getNouveauX(){
    return nouveauX;
}

//***************************************************************
// getNouveauY donne la position Y du dernier objet placé.
// Appelée par : gerer_obstacles() (Objets.cpp)
// Paramètres: aucun
// Retour: la coordonnée Y
//***************************************************************
int Obstacle::getNouveauY(){
    return nouveauY;
}

//***************************************************************
// touche_voiture vérifie la collision pixel par pixel (inspiré de
// check_kill() du jeu MOMO_SPACE) : pour chaque pixel allumé de
// l'obstacle, la voiture a-t-elle un pixel allumé au même endroit?
// Appelée par : verifierObstacle() (Objets.cpp)
// Paramètres: obstacleX, obstacleY = position de l'obstacle
// Retour: vrai si l'obstacle touche la voiture
//***************************************************************
bool Obstacle::touche_voiture(int obstacleX, int obstacleY){
    // Parcourt les 2 x 2 pixels du obstacle et cherche un pixel de la voiture au même endroit, à chaque loop() de l'état Jeu (touche_voiture())
    for(int i = 0; i < HAUTEUR_OBJ; i++){        // lignes
        for(int j = 0; j < LARGEUR_OBJ; j++){    // colonnes
            if(bitmap_Obstacle[i][j] == 1 && voiture.pixelAllume(obstacleX + j, obstacleY + i)){
                return true;
            }
        }
    }
    return false;
}
