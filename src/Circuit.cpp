//**********************************************************
// Circuit.cpp : méthodes de la classe Circuit.
// Les murs des 2 circuits (1 = mur, 0 = piste) sont lus dans l'EEPROM
// avec lirePixelCircuit() (voir MemoireEEPROM.h). Les lignes de
// départ/arrivée sont dessinées par-dessus.
// bitmap_Circuit1 et bitmap_Circuit2 (dans MemoireEEPROM.cpp) prennent
// 1024 octets de SRAM (2 tableaux de 32 x 8 int de 2 octets) et servent
// à remettre les circuits dans l'EEPROM à chaque démarrage.
//**********************************************************

#include <Arduino.h>
#include <Circuit.h>
#include <MOMO_RGB_Matrix.h>
#include <Voiture.h>       // DIR_HAUT, DIR_BAS, DIR_GAUCHE et DIR_DROITE
#include <MemoireEEPROM.h> // lirePixelCircuit(), ADR_CIRCUIT1 et ADR_CIRCUIT2

extern MOMO_RGB_Matrix matrix;

// Ligne horizontale de 9 pixels (checkpoint magenta du niveau 2)
bool bitmap_ligneEO[HAUTEUR_LIGNE_EO][LARGEUR_LIGNE_EO]{
    1, 1, 1, 1, 1, 1, 1, 1, 1,
};

// Ligne horizontale de 8 pixels (ligne d'arrivée blanche du niveau 2)
bool bitmap_ligneEOB[HAUTEUR_LIGNE_EO][LARGEUR_LIGNE_EOB]{
    1, 1, 1, 1, 1, 1, 1, 1, 1,
};

// Ligne verticale de 9 pixels (ligne de départ/arrivée du niveau 1)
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

//***************************************************************
// Constructeur par défaut (cours 7 de Micro 2) : niveau 1, ligne de
// départ blanche.
// Appelée par : la création de l'objet carte (Jeu.cpp)
//***************************************************************
Circuit::Circuit(){
    niveau = 1;
    etatLigne = LIGNE_DEPART;
}

//***************************************************************
// Constructeur avec le niveau en paramètre (this-> désigne
// l'attribut, cours 7 de Micro 2).
// Appelée par : aucune fonction pour l'instant
// Paramètres: niveau = 1 ou 2
//***************************************************************
Circuit::Circuit(int niveau){
    this->niveau = niveau;
    this->etatLigne = LIGNE_DEPART;
}

//***************************************************************
// getNiveau donne le niveau du circuit (Get, cours 7 de Micro 2).
// Appelée par : aucune fonction pour l'instant
// Paramètres: aucun
// Retour: le niveau (1 ou 2)
//***************************************************************
int Circuit::getNiveau(){
    return niveau;
}

//***************************************************************
// getEtatLigne donne l'état de la ligne de départ/arrivée.
// Appelée par : verifierTour() (Jeu.cpp)
// Paramètres: aucun
// Retour: LIGNE_DEPART, LIGNE_TOUR ou LIGNE_FIN
//***************************************************************
int Circuit::getEtatLigne(){
    return etatLigne;
}

//***************************************************************
// setNiveau change le niveau du circuit (Set, cours 7 de Micro 2).
// Appelée par : initJeu() (Jeu.cpp)
// Paramètres: niveau = 1 ou 2
// Retour: aucun
//***************************************************************
void Circuit::setNiveau(int niveau){
    this->niveau = niveau;
}

//***************************************************************
// setEtatLigne change l'état de la ligne de départ/arrivée pendant
// la course.
// Appelée par : initJeu() (Jeu.cpp), verifierTour() (Jeu.cpp),
//               verifierCoin() (Objets.cpp)
// Paramètres: etatLigne = LIGNE_DEPART, LIGNE_TOUR ou LIGNE_FIN
// Retour: aucun
//***************************************************************
void Circuit::setEtatLigne(int etatLigne){
    this->etatLigne = etatLigne;
}

//***************************************************************
// afficheCircuit dessine les murs du circuit du niveau actuel à
// partir de (x, y), puis les lignes de départ/arrivée. Elle est
// appelée une seule fois au début de la partie (initJeu()).
// Au niveau 1, l'intérieur du rectangle du milieu sert de HUD : seule
// sa bordure est dessinée.
// Appelée par : initJeu() (Jeu.cpp)
// Paramètres: x, y = position du coin en haut à gauche du circuit
// Retour: aucun
//***************************************************************
void Circuit::afficheCircuit(int x, int y){
    unsigned int couleurMur = matrix.Color888(MUR_R, MUR_B, MUR_G); // couleur calculée une seule fois
    // Murs du niveau 1, une seule fois au début de la partie (afficheCircuit())
    if(niveau == 1){
        // Parcourt les 32 lignes et les 64 colonnes du circuit 1 (afficheCircuit(), niveau 1)
        for(int i = 0; i < HAUTEUR_CIRCUIT; i++){
            for(int j = 0; j < LARGEUR_CIRCUIT; j++){
                bool dansHUD = (i > 10 && i < 21 && j > 10 && j < 53); // intérieur du rectangle du milieu (HUD)
                // Mur hors du HUD : pixel dessiné (afficheCircuit())
                if(!dansHUD && lirePixelCircuit(ADR_CIRCUIT1, j, i)){
                    matrix.drawPixel(x + j, y + i, couleurMur);
                }
            }
        }
        afficheLignes();
    }
    // Murs du niveau 2, une seule fois au début de la partie (afficheCircuit())
    else if(niveau == 2){
        // Parcourt les 32 lignes et les 64 colonnes du circuit 2 (afficheCircuit(), niveau 2)
        for(int i = 0; i < HAUTEUR_CIRCUIT; i++){
            for(int j = 0; j < LARGEUR_CIRCUIT; j++){
                // Mur : pixel dessiné (afficheCircuit())
                if(lirePixelCircuit(ADR_CIRCUIT2, j, i)){
                    matrix.drawPixel(x + j, y + i, couleurMur);
                }
            }
        }
        afficheLignes();
    }
}

//***************************************************************
// afficheLignes dessine seulement les lignes de départ/arrivée. Elle
// est appelée à chaque loop() : les murs ne bougent pas, mais la
// voiture efface parfois un pixel de ligne en passant dessus.
// Niveau 1 : une ligne verticale en x = 26, dont la couleur dépend de
// l'état de la course :
//   LIGNE_DEPART : blanche solide
//   LIGNE_TOUR   : jaune solide
//   LIGNE_FIN    : blanche en pointillé (#, 0, #, ...) qui clignote
//                  aux 250 ms avec millis() (cours 9 de Micro 1)
// Niveau 2 : checkpoint magenta en haut à droite et ligne blanche en
// bas à gauche.
// La librairie inverse le vert et le bleu : jaune = Color888(255, 0, 255).
// Appelée par : afficheCircuit() (Circuit.cpp), etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Circuit::afficheLignes(){
    // Ligne du niveau 1, à chaque loop() de l'état Jeu (afficheLignes())
    if(niveau == 1){
        unsigned int couleurLigne = matrix.Color888(255, 255, 255);
        // Ligne jaune après le départ (afficheLignes(), niveau 1)
        if(etatLigne == LIGNE_TOUR){
            couleurLigne = matrix.Color888(255, 0, 255);
        }
        bool allume = ((millis() / 250) % 2 == 0);
        // Parcourt les 9 pixels de la ligne verticale x = 26 (afficheLignes(), niveau 1)
        for(int i = 0; i < HAUTEUR_LIGNE_NS; i++){
            for(int j = 0; j < LARGEUR_LIGNE_NS; j++){
                if(bitmap_ligneNS[i][j]){
                    // Fin proche : un pixel sur deux éteint, et toute la ligne éteinte une fois sur deux (afficheLignes())
                    if(etatLigne == LIGNE_FIN && (!allume || i % 2 == 1)){
                        matrix.drawPixel(26 + j, 22 + i, matrix.Color888(0, 0, 0));   // espace du pointillé ou clignotement éteint
                    }
                    else{
                        matrix.drawPixel(26 + j, 22 + i, couleurLigne);
                    }
                }
            }
        }
    }
    // Lignes du niveau 2, à chaque loop() de l'état Jeu (afficheLignes())
    else if(niveau == 2){
        // Parcourt les 9 pixels du checkpoint magenta, x = 54 à 62, y = 6 (afficheLignes(), niveau 2)
        for(int i = 0; i < HAUTEUR_LIGNE_EO; i++){
            for(int j = 0; j < LARGEUR_LIGNE_EO; j++){
                if(bitmap_ligneEO[i][j]){
                    matrix.drawPixel(54 + j, 6 + i, matrix.Color888(255, 0, 255));
                }
            }
        }
        // Parcourt les 9 pixels de la ligne blanche, x = 1 à 9, y = 24 (afficheLignes(), niveau 2)
        for(int i = 0; i < HAUTEUR_LIGNE_EO; i++){
            for(int j = 0; j < LARGEUR_LIGNE_EOB; j++){
                if(bitmap_ligneEOB[i][j]){
                    matrix.drawPixel(1 + j, 24 + i, matrix.Color888(255, 255, 255));
                }
            }
        }
    }
}

//***************************************************************
// estMur vérifie si le pixel (x, y) est un mur du circuit actuel.
// Hors de la matrice, la réponse est toujours « mur » (rien ne peut y
// aller).
// Appelée par : afficheHUD() (HUD.cpp), positionLibre() (Objets.cpp),
//               estDepasse() (Objets.cpp), collision() (Voiture.cpp)
// Paramètres: x, y = position du pixel
// Retour: vrai si c'est un mur
//***************************************************************
bool Circuit::estMur(int x, int y){
    // Hors de la matrice : toujours un mur (estMur())
    if(x < 0 || y < 0 || x >= LARGEUR_CIRCUIT || y >= HAUTEUR_CIRCUIT){
        return true;
    }
    // Circuit du niveau actuel (estMur())
    if(niveau == 2){
        return lirePixelCircuit(ADR_CIRCUIT2, x, y);
    }
    return lirePixelCircuit(ADR_CIRCUIT1, x, y); // niveau 1 (et par défaut)
}

//***************************************************************
// sensPermis applique le sens de la course.
// Niveau 2 : serpentin de 7 couloirs. Couloirs 1, 3, 5 et 7 : vers le
// haut seulement ; couloirs 2, 4 et 6 : vers le bas seulement ; jamais
// vers la gauche. Le couloir est trouvé avec le centre x de la voiture
// (murs en x = 10, 18, 27, 36, 45 et 53).
// Niveau 1 : sens horaire autour du rectangle du milieu.
//   piste du bas (y >= 22)    : vers la gauche, jamais vers la droite
//   côté gauche (x <= 9)      : vers le haut, jamais vers le bas
//   piste du haut (y <= 9)    : vers la droite, jamais vers la gauche
//   côté droit (x >= 54)      : vers le bas, jamais vers le haut
// Dans un coin, les deux interdictions s'appliquent : il ne reste que
// le virage dans le bon sens. Un demi-tour est donc impossible, même
// avec deux virages de 90°.
// Appelée par : deplacer() (Voiture.cpp),
//               changerDirection() (Voiture.cpp)
// Paramètres: x, y = centre de la voiture, dir = direction voulue
// Retour: vrai si la direction est permise
//***************************************************************
bool Circuit::sensPermis(int x, int y, int dir){
    // Niveau 2 : sens du serpentin, à chaque virage et à chaque déplacement demandé (sensPermis())
    if(niveau == 2){
        if(dir == DIR_GAUCHE) return false;    // d'un couloir à l'autre, toujours vers la droite
        bool couloirMonte = (x <= 9) || (x >= 18 && x <= 26) || (x >= 36 && x <= 44) || (x >= 53);   // couloirs 1, 3, 5 et 7
        if(couloirMonte && dir == DIR_BAS) return false;     // couloirs 1, 3, 5, 7 : on monte
        if(!couloirMonte && dir == DIR_HAUT) return false;   // couloirs 2, 4, 6 : on descend
        return true;
    }
    // Autre niveau que 1 et 2 : pas de sens imposé (sensPermis())
    if(niveau != 1){
        return true;
    }
    // Niveau 1 : sens horaire, une interdiction par côté du circuit (sensPermis())
    if(y >= 22 && dir == DIR_DROITE) return false;    // piste du bas : contresens
    if(x <= 9  && dir == DIR_BAS)    return false;    // côté gauche : contresens
    if(y <= 9  && dir == DIR_GAUCHE) return false;    // piste du haut : contresens
    if(x >= 54 && dir == DIR_HAUT)   return false;    // côté droit : contresens
    return true;
}
