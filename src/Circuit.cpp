//**********************************************************

// Circuit.cpp : mes circuits (bitmaps 64x32) - Modif: (5 décembre): gardés dans l'EEPROM (voir MemoireEEPROM.h)

// 1 = mur, 0 = piste. Je dessine les lignes de départ/arrivée par-dessus.

//**********************************************************

#include <Arduino.h>

#include <Circuit.h>

#include <MOMO_RGB_Matrix.h>

#include <Voiture.h>      // Modif: (5 décembre): pour DIR_HAUT, DIR_BAS, DIR_GAUCHE et DIR_DROITE

#include <MemoireEEPROM.h> // Modif: (5 décembre): mes circuits sont dans l'EEPROM

extern MOMO_RGB_Matrix matrix;

bool bitmap_ligneEO[HAUTEUR_LIGNE_EO][LARGEUR_LIGNE_EO]{

    1, 1, 1, 1, 1, 1, 1, 1, 1,

};

bool bitmap_ligneEOB[HAUTEUR_LIGNE_EO][LARGEUR_LIGNE_EOB]{

    1, 1, 1, 1, 1, 1, 1, 1,

};

bool bitmap_ligneNS[HAUTEUR_LIGNE_NS][LARGEUR_LIGNE_NS]{

    1,

    1,

    1,

    1,

    1,

    1,

    1,

    1,

    1,

};


// Modif: (5 décembre): mes 2 circuits ne sont plus ici : ils sont dans l'EEPROM (1 bit par pixel).

// Je les ai déplacés dans MemoireEEPROM.cpp : ils sont écrits une seule fois dans l'EEPROM (ECRIRE_EEPROM à 1),

// puis je les relis avec lirePixelCircuit(). Ils ne prennent plus de place dans la Flash ni dans la RAM.

//constructeur par défaut : je commence au niveau 1 (cours 7 de Micro 2)

Circuit::Circuit(){

    niveau = 1;

    etatLigne = LIGNE_DEPART;   // Modif: (5 décembre): la ligne est blanche au départ

}

//constructeur avec le niveau en paramètre (this-> désigne l'attribut, cours 7 de Micro 2)

Circuit::Circuit(int niveau){

    this->niveau = niveau;

    this->etatLigne = LIGNE_DEPART;   // Modif: (5 décembre)

}

//Get

int Circuit::getNiveau(){

    return niveau;

}

// Modif: (5 décembre): Get de l'état de ma ligne

int Circuit::getEtatLigne(){

    return etatLigne;

}

//Set

void Circuit::setNiveau(int niveau){

    this->niveau = niveau;

}

// Modif: (5 décembre): Set de l'état de ma ligne (LIGNE_DEPART, LIGNE_TOUR ou LIGNE_FIN)

void Circuit::setEtatLigne(int etatLigne){

    this->etatLigne = etatLigne;

}

// Je dessine les murs du circuit du niveau actuel à partir de (x, y),

// puis les lignes de départ/arrivée. Modif: (5 décembre): au niveau 1, une seule ligne qui change de couleur (voir afficheLignes())

// Modif: (5 décembre): je l'appelle une seule fois au début de la partie (initJeu), plus à chaque loop()

void Circuit::afficheCircuit(int x, int y){

    unsigned int couleurMur = matrix.Color888(MUR_R, MUR_B, MUR_G); // Modif: (5 décembre): je calcule la couleur une seule fois au lieu de 2048 fois

    if(niveau == 1){

        for(int i = 0; i < HAUTEUR_CIRCUIT; i++){

            for(int j = 0; j < LARGEUR_CIRCUIT; j++){

                bool dansHUD = (i > 10 && i < 21 && j > 10 && j < 53); // Modif: (5 décembre): l'intérieur du rectangle, c'est mon HUD : je dessine seulement la bordure

                if(!dansHUD && lirePixelCircuit(ADR_CIRCUIT1, j, i)){ // Modif: (5 décembre): je lis le pixel dans l'EEPROM

                    matrix.drawPixel(x + j, y + i, couleurMur);

                }

            }

        }

        afficheLignes();   // Modif: (5 décembre): les lignes sont dans leur propre méthode

    }

    else if(niveau == 2){

        for(int i = 0; i < HAUTEUR_CIRCUIT; i++){

            for(int j = 0; j < LARGEUR_CIRCUIT; j++){

                if(lirePixelCircuit(ADR_CIRCUIT2, j, i)){ // Modif: (5 décembre): je lis le pixel dans l'EEPROM

                    matrix.drawPixel(x + j, y + i, couleurMur);

                }

            }

        }

        afficheLignes();   // Modif: (5 décembre): les lignes sont dans leur propre méthode

    }

}

// Modif: (5 décembre): Vrai si le pixel (x, y) est un mur du circuit actuel.

// En dehors de la matrice, je considère que c'est un mur (rien ne peut y aller).

bool Circuit::estMur(int x, int y){

    if(x < 0 || y < 0 || x >= LARGEUR_CIRCUIT || y >= HAUTEUR_CIRCUIT){

        return true;

    }

    if(niveau == 2){

        return lirePixelCircuit(ADR_CIRCUIT2, x, y);   // Modif: (5 décembre): dans l'EEPROM

    }

    return lirePixelCircuit(ADR_CIRCUIT1, x, y); // niveau 1 (et par défaut) - Modif: (5 décembre): dans l'EEPROM

}

//***************************************************************

// Modif: (5 décembre): le sens de la course.

// Niveau 1 : sens HORAIRE autour du rectangle du milieu.

//   piste du bas (y >= 22)    : je vais vers la GAUCHE, jamais vers la droite

//   côté gauche (x <= 9)      : je monte (HAUT), jamais vers le bas

//   piste du haut (y <= 9)    : je vais vers la DROITE, jamais vers la gauche

//   côté droit (x >= 54)      : je descends (BAS), jamais vers le haut

// Dans un coin, je suis dans deux zones en même temps : les deux interdictions

// s'appliquent, donc il me reste seulement le virage dans le bon sens.

// Comme ça, je ne peux pas faire demi-tour, même avec deux virages de 90°.

// Paramètres: x, y = centre de la voiture, dir = direction voulue

// Retour: vrai si la direction est permise

//***************************************************************

bool Circuit::sensPermis(int x, int y, int dir){

    if(niveau != 1){

        return true;                              // pas de sens imposé pour les autres niveaux

    }

    if(y >= 22 && dir == DIR_DROITE) return false;    // piste du bas : contresens

    if(x <= 9  && dir == DIR_BAS)    return false;    // côté gauche : contresens

    if(y <= 9  && dir == DIR_GAUCHE) return false;    // piste du haut : contresens

    if(x >= 54 && dir == DIR_HAUT)   return false;    // côté droit : contresens

    return true;

}

//***************************************************************

// Modif: (5 décembre): je dessine seulement les lignes de départ/arrivée.

// Je l'appelle à chaque loop() à la place de afficheCircuit() : les murs ne bougent jamais,

// mais ma voiture efface parfois un pixel de ligne en passant dessus.

// C'est beaucoup plus rapide que de relire les 2048 cases du circuit à chaque fois.

// Paramètres: aucun

// Retour: aucun

//***************************************************************

void Circuit::afficheLignes(){

    if(niveau == 1){

        // Modif: (5 décembre): une seule ligne en x = 26 (j'ai enlevé la ligne magenta en x = 34).

        // Sa couleur dépend de l'état de la course :

        //   LIGNE_DEPART : blanche solide

        //   LIGNE_TOUR   : jaune solide (la blanche disparaît)

        //   LIGNE_FIN    : blanche en pointillé (#, 0, #, ...) qui clignote aux 250 ms avec millis() (cours 9 de Micro 1)

        // (la librairie inverse le vert et le bleu : jaune = Color888(255, 0, 255))

        unsigned int couleurLigne = matrix.Color888(255, 255, 255);

        if(etatLigne == LIGNE_TOUR){

            couleurLigne = matrix.Color888(255, 0, 255);

        }

        bool allume = ((millis() / 250) % 2 == 0);

        for(int i = 0; i < HAUTEUR_LIGNE_NS; i++){

            for(int j = 0; j < LARGEUR_LIGNE_NS; j++){

                if(bitmap_ligneNS[i][j]){

                    if(etatLigne == LIGNE_FIN && (!allume || i % 2 == 1)){

                        matrix.drawPixel(26 + j, 22 + i, matrix.Color888(0, 0, 0));   // espace ou clignotement éteint

                    }

                    else{

                        matrix.drawPixel(26 + j, 22 + i, couleurLigne);

                    }

                }

            }

        }

    }

    else if(niveau == 2){

        for(int i = 0; i < HAUTEUR_LIGNE_EO; i++){

            for(int j = 0; j < LARGEUR_LIGNE_EO; j++){

                if(bitmap_ligneEO[i][j]){

                    matrix.drawPixel(54 + j, 6 + i, matrix.Color888(255, 0, 255));

                }

            }

        }

        for(int i = 0; i < HAUTEUR_LIGNE_EO; i++){

            for(int j = 0; j < LARGEUR_LIGNE_EOB; j++){

                if(bitmap_ligneEOB[i][j]){

                    matrix.drawPixel(1 + j, 24 + i, matrix.Color888(255, 255, 255));

                }

            }

        }

    }

}
 