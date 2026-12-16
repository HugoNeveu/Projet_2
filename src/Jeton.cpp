//**********************************************************
// Jeton.cpp : méthodes de la classe Jeton.
// Le jeton est un coin jaune de 2x2 pixels placé au hasard sur la
// piste toutes les INTERVALLE_JETON ms (1 s, un seul jeton à la fois
// pour tout le tableau). 3 jetons sont placés dès le début de la partie
// (placerJetonsDepart(), Objets.cpp). Le toucher donne un coin au joueur.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Jeton.h>
#include <Obstacle.h>
#include <Circuit.h>
#include <Voiture.h>
#include <Jeu.h>        // l'objet voiture
#include <Objets.h>     // positionLibre()

extern MOMO_RGB_Matrix matrix;

// Forme du jeton : un carré de 2x2 (tableau 2D, cours 2 de Micro 2)
bool bitmap_Jeton[HAUTEUR_JETON][LARGEUR_JETON]{
    1, 1,
    1, 1,
};

//***************************************************************
// spawn_jeton tire une position au hasard toutes les spawnInterval ms.
// Le jeton apparaît seulement sur la piste, pas collé sur une bordure,
// un obstacle, un autre jeton ou la voiture (positionLibre()). Si la
// position est bonne, l'ancien jeton de cette case du tableau est
// effacé et le nouveau est dessiné. La nouvelle position est gardée
// dans nouveauX et nouveauY (lue avec les Get).
// Appelée par : gerer_jetons() (Objets.cpp)
// Paramètres: ancienX, ancienY = position du jeton à remplacer
// Retour: vrai si un nouveau jeton vient d'être placé
//***************************************************************
bool Jeton::spawn_jeton(int ancienX, int ancienY){
    static unsigned long lastSpawnTime = 0;     // millis() du dernier spawn (static : garde sa valeur, cours 1 de Micro 2)
    unsigned long currentTime = millis();
    unsigned long spawnInterval = INTERVALLE_JETON;   // le même intervalle pour tous les jetons (lastSpawnTime est partagé)

    // Intervalle écoulé : un essai d'apparition, à chaque loop() de l'état Jeu pour une case libre (spawn_jeton())
    if (currentTime - lastSpawnTime >= spawnInterval) {
        lastSpawnTime = currentTime;
        // Position au hasard (random, cours 2 de Micro 2 : le max est exclu)
        int positionX = random(0, LARGEUR_CIRCUIT - LARGEUR_JETON + 1);
        int positionY = random(0, HAUTEUR_CIRCUIT - HAUTEUR_JETON + 1);
        // Murs + 1 pixel autour, voiture, autres obstacles et jetons
        bool espaceLibre = positionLibre(positionX, positionY, LARGEUR_JETON, HAUTEUR_JETON);
        // Position acceptée : ancien jeton effacé, nouveau dessiné (spawn_jeton())
        if (espaceLibre) {
            effacer_jeton(ancienX, ancienY);
            nouveauX = positionX;
            nouveauY = positionY;
            afficher_jeton(nouveauX, nouveauY);
            return true;
        }
    }
    return false;
}

//***************************************************************
// effacer_jeton efface le jeton en le redessinant en noir.
// Appelée par : spawn_jeton() (Jeton.cpp), efface_jetons() (Objets.cpp)
// Paramètres: jetonX, jetonY = position du jeton
// Retour: aucun
//***************************************************************
void Jeton::effacer_jeton(int jetonX, int jetonY){
    // Parcourt les 2 x 2 pixels du jeton pour les effacer (effacer_jeton())
    for(int i = 0; i < HAUTEUR_JETON; i++){
        for(int j = 0; j < LARGEUR_JETON; j++){
            if(bitmap_Jeton[i][j]){
                matrix.drawPixel(jetonX + j, jetonY + i, matrix.Color888(0, 0, 0));
            }
        }
    }
}

//***************************************************************
// afficher_jeton dessine le jeton en jaune. La librairie inverse le
// vert et le bleu : Color888(rouge, bleu, vert) (cours 4 de Micro 2),
// donc le jaune (rouge + vert) s'écrit Color888(255, 0, 255).
// Appelée par : spawn_jeton() (Jeton.cpp),
//               affiche_jetons() (Objets.cpp)
// Paramètres: jetonX, jetonY = position du jeton
// Retour: aucun
//***************************************************************
void Jeton::afficher_jeton(int jetonX, int jetonY){
    // Parcourt les 2 x 2 pixels du jeton pour les dessiner (afficher_jeton())
    for(int i = 0; i < HAUTEUR_JETON; i++){
        for(int j = 0; j < LARGEUR_JETON; j++){
            if(bitmap_Jeton[i][j]){
                matrix.drawPixel(jetonX + j, jetonY + i, matrix.Color888(255, 0, 255));
            }
        }
    }
}

//***************************************************************
// getNouveauX donne la position X du dernier objet placé (méthode
// d'accès, cours 7 de Micro 2).
// Appelée par : gerer_jetons() (Objets.cpp)
// Paramètres: aucun
// Retour: la coordonnée X
//***************************************************************
int Jeton::getNouveauX(){
    return nouveauX;
}

//***************************************************************
// getNouveauY donne la position Y du dernier objet placé.
// Appelée par : gerer_jetons() (Objets.cpp)
// Paramètres: aucun
// Retour: la coordonnée Y
//***************************************************************
int Jeton::getNouveauY(){
    return nouveauY;
}

//***************************************************************
// touche_voiture vérifie la collision pixel par pixel (inspiré de
// check_kill() du jeu MOMO_SPACE) : pour chaque pixel allumé du
// jeton, la voiture a-t-elle un pixel allumé au même endroit?
// Appelée par : verifierCoin() (Objets.cpp)
// Paramètres: jetonX, jetonY = position du jeton
// Retour: vrai si le jeton touche la voiture
//***************************************************************
bool Jeton::touche_voiture(int jetonX, int jetonY){
    // Parcourt les 2 x 2 pixels du jeton et cherche un pixel de la voiture au même endroit, à chaque loop() de l'état Jeu (touche_voiture())
    for(int i = 0; i < HAUTEUR_JETON; i++){        // lignes
        for(int j = 0; j < LARGEUR_JETON; j++){    // colonnes
            if(bitmap_Jeton[i][j] == 1 && voiture.pixelAllume(jetonX + j, jetonY + i)){
                return true;
            }
        }
    }
    return false;
}
