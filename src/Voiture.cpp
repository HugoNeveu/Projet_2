//**********************************************************
// Voiture.cpp : méthodes de la classe Voiture.
// La voiture est dessinée avec un bitmap par direction (1 = avant,
// 2 = côtés/milieu, 3 = arrière, 0 = vide). Elle avance d'un pixel à
// la fois avec millis(), tourne si elle a la place, respecte le sens
// de la course et s'arrête contre les murs du circuit.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Voiture.h>
#include <bits_manip.h>
#include <Circuit.h>
#include <Triche.h>        // triche_active (nitro infini)

extern MOMO_RGB_Matrix matrix;
extern Circuit carte; // circuit créé dans Jeu.cpp, utilisé pour les murs et le sens de la course

// Bits des boutons sur le port C
#define BTN_HAUT PC2
#define BTN_BAS PC7
#define BTN_GAUCHE PC1
#define BTN_DROITE PC3
#define BTN_A PC6  // avancer
#define BTN_B PC4  // freiner
#define BTN_C PC5  // nitro

#define LARGEUR_MATRICE 64
#define HAUTEUR_MATRICE 32

#define TEMPS_DEPLACEMENT_LENT 200 // ms entre deux déplacements (vitesse normale)
#define TEMPS_DEPLACEMENT_RAPIDE 40 // ms entre deux déplacements (nitro)

// Valeurs des bitmaps : 0 = vide, 1 = devant, 2 = côté/milieu, 3 = arrière

// Voiture qui monte (DIR_HAUT) : avant en haut
int bitmap_voitureNordSud[HAUTEUR_VOITURE_NS][LARGEUR_VOITURE_NS] = {
    {0, 1, 0},
    {2, 2, 2},
    {0, 2, 0},
    {3, 3, 3}};

// Voiture qui descend (DIR_BAS) : avant en bas
int bitmap_VoitureSud[HAUTEUR_VOITURE_NS][LARGEUR_VOITURE_NS] = {
    {3, 3, 3},
    {0, 2, 0},
    {2, 2, 2},
    {0, 1, 0}};

// Voiture qui va à droite (DIR_DROITE) : avant à droite
int bitmap_voitureEstOuest[HAUTEUR_VOITURE_EO][LARGEUR_VOITURE_EO] = {
    {3, 0, 2, 0},
    {3, 2, 2, 1},
    {3, 0, 2, 0}};

// Voiture qui va à gauche (DIR_GAUCHE) : avant à gauche
int bitmap_voitureOuestEst[HAUTEUR_VOITURE_EO][LARGEUR_VOITURE_EO] = {
    {0, 2, 0, 3},
    {1, 2, 2, 3},
    {0, 2, 0, 3}};

// Prototype : limite255() est utilisée par les Set avant d'être écrite
int limite255(int valeur);

//***************************************************************
// Constructeur par défaut (cours 7 de Micro 2) : voiture blanche,
// arrêtée en (0, 0), en position Est-Ouest.
// Appelée par : la création de l'objet voiture (Jeu.cpp)
//***************************************************************
Voiture::Voiture(){
    this->couleurR = 255;
    this->couleurG = 255;
    this->couleurB = 255;
    this->posX = 0;
    this->posY = 0;
    this->direction = ARRET;
    this->voitureNS = false;
    this->ancienDeplacement = 0;
    rechargerNitro();
}

//***************************************************************
// Constructeur avec la couleur en paramètre. Les Set gardent chaque
// valeur entre 0 et 255.
// Appelée par : aucune fonction pour l'instant
// Paramètres: couleurR, couleurG, couleurB = couleur de 0 à 255
//***************************************************************
Voiture::Voiture(int couleurR, int couleurG, int couleurB){
    setCouleurR(couleurR);
    setCouleurG(couleurG);
    setCouleurB(couleurB);
    this->posX = 0;
    this->posY = 0;
    this->direction = ARRET;
    this->voitureNS = false;
    this->ancienDeplacement = 0;
    rechargerNitro();
}

//***************************************************************
// rechargerNitro remet le nitro chargé et prêt (pas de nitro en
// cours ni de recharge).
// Appelée par : initJeu() (Jeu.cpp),
//               le constructeur Voiture() (Voiture.cpp),
//               le constructeur Voiture(int couleurR, int couleurG,
//               int couleurB) (Voiture.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Voiture::rechargerNitro(){
    nitroEnCours = false;
    nitroCharge = true;
    debutNitro = 0;
    finNitro = 0;
    dernierNitro = 0;
}

//***************************************************************
// setCouleurR change le rouge de la voiture (Set, cours 7 de Micro 2) :
// la valeur est gardée entre 0 et 255 (encapsulation).
// Appelée par : initJeu() (Jeu.cpp), couleurVoitureMenu() (Menu.cpp),
//               le constructeur Voiture(int couleurR, int couleurG,
//               int couleurB) (Voiture.cpp)
// Paramètres: couleurR = rouge de 0 à 255
// Retour: aucun
//***************************************************************
void Voiture::setCouleurR(int couleurR){
    this->couleurR = limite255(couleurR);
}

//***************************************************************
// setCouleurG change le vert de la voiture, gardé entre 0 et 255.
// Appelée par : initJeu() (Jeu.cpp), couleurVoitureMenu() (Menu.cpp),
//               le constructeur Voiture(int couleurR, int couleurG,
//               int couleurB) (Voiture.cpp)
// Paramètres: couleurG = vert de 0 à 255
// Retour: aucun
//***************************************************************
void Voiture::setCouleurG(int couleurG){
    this->couleurG = limite255(couleurG);
}

//***************************************************************
// setCouleurB change le bleu de la voiture, gardé entre 0 et 255.
// Appelée par : initJeu() (Jeu.cpp), couleurVoitureMenu() (Menu.cpp),
//               le constructeur Voiture(int couleurR, int couleurG,
//               int couleurB) (Voiture.cpp)
// Paramètres: couleurB = bleu de 0 à 255
// Retour: aucun
//***************************************************************
void Voiture::setCouleurB(int couleurB){
    this->couleurB = limite255(couleurB);
}

//***************************************************************
// limite255 garde une valeur entre 0 et 255 avec constrain(valeur,
// min, max) d'Arduino (cours 12 de Micro 1).
// Appelée par : setCouleurR() (Voiture.cpp),
//               setCouleurG() (Voiture.cpp),
//               setCouleurB() (Voiture.cpp)
// Paramètres: valeur = valeur à limiter
// Retour: la valeur limitée entre 0 et 255
//***************************************************************
int limite255(int valeur){
    return constrain(valeur, 0, 255);
}

//***************************************************************
// getCouleurR donne le rouge de la voiture (Get, cours 7 de Micro 2).
// Appelée par : aucune fonction pour l'instant
// Paramètres: aucun
// Retour: rouge de 0 à 255
//***************************************************************
int Voiture::getCouleurR(){
    return couleurR;
}

//***************************************************************
// getCouleurG donne le vert de la voiture.
// Appelée par : aucune fonction pour l'instant
// Paramètres: aucun
// Retour: vert de 0 à 255
//***************************************************************
int Voiture::getCouleurG(){
    return couleurG;
}

//***************************************************************
// getCouleurB donne le bleu de la voiture.
// Appelée par : aucune fonction pour l'instant
// Paramètres: aucun
// Retour: bleu de 0 à 255
//***************************************************************
int Voiture::getCouleurB(){
    return couleurB;
}

//***************************************************************
// getPosX donne la position X du coin en haut à gauche de la voiture.
// Appelée par : testDeplacementV() (Jeu.cpp), verifierTour() (Jeu.cpp),
//               boucle_circuit_2_H() (Jeu.cpp),
//               boucle_circuit_2_B() (Jeu.cpp),
//               toucheVoiture() (Objets.cpp), estDepasse() (Objets.cpp)
// Paramètres: aucun
// Retour: position X
//***************************************************************
int Voiture::getPosX(){
    return posX;
}

//***************************************************************
// getPosY donne la position Y du coin en haut à gauche de la voiture.
// Appelée par : testDeplacementV() (Jeu.cpp),
//               boucle_circuit_2_H() (Jeu.cpp),
//               boucle_circuit_2_B() (Jeu.cpp),
//               toucheVoiture() (Objets.cpp), estDepasse() (Objets.cpp)
// Paramètres: aucun
// Retour: position Y
//***************************************************************
int Voiture::getPosY(){
    return posY;
}

//***************************************************************
// getDirection donne la direction de la voiture.
// Appelée par : testDeplacementV() (Jeu.cpp),
//               boucle_circuit_2_H() (Jeu.cpp),
//               boucle_circuit_2_B() (Jeu.cpp),
//               toucheVoiture() (Objets.cpp), estDepasse() (Objets.cpp)
// Paramètres: aucun
// Retour: ARRET, DIR_HAUT, DIR_BAS, DIR_GAUCHE ou DIR_DROITE
//***************************************************************
int Voiture::getDirection(){
    return direction;
}

//***************************************************************
// placerDepart place la voiture à (x, y), arrêtée et en position
// Est-Ouest, puis la dessine.
// Appelée par : initJeu() (Jeu.cpp), bouge_voiture_titre() (Menu.cpp)
// Paramètres: x, y = position du coin en haut à gauche
// Retour: aucun
//***************************************************************
void Voiture::placerDepart(int x, int y){
    posX = x;
    posY = y;
    direction = ARRET;  // la voiture part à la première flèche
    voitureNS = false;  // position Est-Ouest au départ
    ancienDeplacement = millis();
    dessiner();
}

//***************************************************************
// teleporter déplace la voiture d'un coup à (x, y) en gardant sa
// direction et son orientation (tunnel du niveau 2) : elle continue
// de rouler à la sortie du tunnel.
// Appelée par : boucle_circuit_2_H() (Jeu.cpp),
//               boucle_circuit_2_B() (Jeu.cpp)
// Paramètres: x, y = nouvelle position (coin en haut à gauche)
// Retour: aucun
//***************************************************************
void Voiture::teleporter(int x, int y){
    effacer();          // effacement à l'ancienne position
    posX = x;
    posY = y;
    dessiner();         // dessin à la nouvelle position
}

//***************************************************************
// deplacer lit les boutons, puis avance la voiture d'un pixel dans sa
// direction quand le temps est passé (millis()) :
//   - flèches : changent la direction (orienter())
//   - A tenu  : la voiture avance (TEMPS_DEPLACEMENT_LENT ms par pixel)
//   - A + C   : nitro (TEMPS_DEPLACEMENT_RAPIDE ms par pixel)
//   - B tenu  : frein, la voiture n'avance pas même si A est appuyé
// La voiture n'avance pas à contresens ni dans un mur.
// Appelée par : testDeplacementV() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Voiture::deplacer(){
    orienter();

    // Voiture arrêtée, A relâché ou frein : pas de déplacement (deplacer(), à chaque loop() de l'état Jeu)
    if(direction == ARRET || !avance() || freine()){
        return;
    }

    unsigned long tempsDeplacement = TEMPS_DEPLACEMENT_LENT;
    // Nitro actif : déplacement plus rapide (deplacer())
    if(nitro()){
        tempsDeplacement = TEMPS_DEPLACEMENT_RAPIDE;
    }

    // Pas encore le temps du prochain pixel (deplacer())
    if(millis() - ancienDeplacement < tempsDeplacement){
        return;
    }
    ancienDeplacement = millis();

    int nouveauX = posX;
    int nouveauY = posY;
    // Nouvelle position, 1 pixel dans la direction (deplacer())
    if(direction == DIR_HAUT) nouveauY--;
    else if(direction == DIR_BAS) nouveauY++;
    else if(direction == DIR_GAUCHE) nouveauX--;
    else if(direction == DIR_DROITE) nouveauX++;

    // Pas de déplacement si le centre de la nouvelle position est à contresens
    int centreX = nouveauX + LARGEUR_VOITURE_EO / 2;
    int centreY = nouveauY + HAUTEUR_VOITURE_EO / 2;
    // Centre de la voiture en position Nord-Sud (deplacer())
    if(voitureNS){
        centreX = nouveauX + LARGEUR_VOITURE_NS / 2;
        centreY = nouveauY + HAUTEUR_VOITURE_NS / 2;
    }
    if(!carte.sensPermis(centreX, centreY, direction)){
        return;
    }

    int ancienX = posX; // ancienne position, gardée en cas de mur
    int ancienY = posY;
    effacer();
    posX = nouveauX;
    posY = nouveauY;
    // Mur à la nouvelle position (deplacer())
    if(collision()){    // mur : retour à l'ancienne position
        posX = ancienX;
        posY = ancienY;
        Serial.println("Collision détectée !");
    }
    dessiner();
}

//***************************************************************
// orienter lit les flèches et demande le changement de direction
// correspondant. Le bitmap suit la direction : 1 toujours à l'avant
// et 3 toujours à l'arrière.
// Appelée par : deplacer() (Voiture.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Voiture::orienter(){
    // Une flèche à la fois, à chaque loop() de l'état Jeu (orienter())
    if(isBitSet(PINC, BTN_HAUT) == LOW){
        changerDirection(DIR_HAUT);
    }
    else if(isBitSet(PINC, BTN_BAS) == LOW){
        changerDirection(DIR_BAS);
    }
    else if(isBitSet(PINC, BTN_GAUCHE) == LOW){
        changerDirection(DIR_GAUCHE);
    }
    else if(isBitSet(PINC, BTN_DROITE) == LOW){
        changerDirection(DIR_DROITE);
    }
}

//***************************************************************
// changerDirection tourne la voiture vers dir si c'est permis :
//   - pas de demi-tour direct (DROITE <-> GAUCHE, HAUT <-> BAS)
//   - pas de contresens (niveau 1 : sens horaire)
//   - la voiture tournée ne touche pas un mur et peut avancer d'au
//     moins 1 pixel
// Au virage, l'avant de la voiture reste à sa place. Si la position
// calculée est bloquée, 2 autres essais sont faits 1 et 2 pixels plus
// loin dans la nouvelle direction. Sinon, la direction ne change pas.
// Appelée par : initJeu() (Jeu.cpp), orienter() (Voiture.cpp)
// Paramètres: dir = DIR_HAUT, DIR_BAS, DIR_GAUCHE ou DIR_DROITE
// Retour: aucun
//***************************************************************
void Voiture::changerDirection(int dir){
    // Même direction ou ARRET : rien à faire (changerDirection())
    if(dir == direction || dir == ARRET){
        return;
    }

    // Demi-tour direct interdit (au départ, ARRET, toutes les directions sont permises)
    if((direction == DIR_DROITE && dir == DIR_GAUCHE) || (direction == DIR_GAUCHE && dir == DIR_DROITE) ||
       (direction == DIR_HAUT && dir == DIR_BAS) || (direction == DIR_BAS && dir == DIR_HAUT)){
        return;
    }

    // Sens de la course vérifié avec le centre actuel de la voiture
    int centreX = posX + LARGEUR_VOITURE_EO / 2;
    int centreY = posY + HAUTEUR_VOITURE_EO / 2;
    // Centre de la voiture en position Nord-Sud (changerDirection())
    if(voitureNS){
        centreX = posX + LARGEUR_VOITURE_NS / 2;
        centreY = posY + HAUTEUR_VOITURE_NS / 2;
    }
    // Contresens (changerDirection())
    if(!carte.sensPermis(centreX, centreY, dir)){
        return;   // contresens : la voiture garde sa direction
    }

    bool nouveauNS = (dir == DIR_HAUT || dir == DIR_BAS);
    int nouveauX = posX;
    int nouveauY = posY;

    // Position après le virage : le bord avant de la voiture reste à sa place
    if(nouveauNS && !voitureNS){        // Est-Ouest -> Nord-Sud
        if(direction == DIR_DROITE) nouveauX = posX + LARGEUR_VOITURE_EO - LARGEUR_VOITURE_NS;   // bord droit (l'avant) gardé
        else if(direction == DIR_GAUCHE) nouveauX = posX;     // bord gauche (l'avant) gardé
        else nouveauX = posX;                                 // départ (ARRET) : bord gauche gardé
        if(dir == DIR_HAUT) nouveauY = posY + HAUTEUR_VOITURE_EO - HAUTEUR_VOITURE_NS;           // bas gardé, allongement vers le haut
        else nouveauY = posY;                                 // haut gardé, allongement vers le bas
    }
    else if(!nouveauNS && voitureNS){   // Nord-Sud -> Est-Ouest
        if(direction == DIR_BAS) nouveauY = posY + HAUTEUR_VOITURE_NS - HAUTEUR_VOITURE_EO;      // bas (l'avant) gardé
        else nouveauY = posY;                                 // haut (l'avant) gardé
        if(dir == DIR_GAUCHE) nouveauX = posX + LARGEUR_VOITURE_NS - LARGEUR_VOITURE_EO;         // bord droit gardé, allongement vers la gauche
        else nouveauX = posX;                                 // bord gauche gardé, allongement vers la droite
    }

    // Pas d'un essai à l'autre : 1 pixel dans la nouvelle direction (jamais en arrière)
    int pasX = 0;
    int pasY = 0;
    if(dir == DIR_HAUT) pasY = -1;
    else if(dir == DIR_BAS) pasY = 1;
    else if(dir == DIR_GAUCHE) pasX = -1;
    else if(dir == DIR_DROITE) pasX = 1;

    // État actuel, remis en place après chaque essai
    int ancienX = posX;
    int ancienY = posY;
    bool ancienNS = voitureNS;
    int ancienneDirection = direction;
    bool trouve = false;

    // Essaie le virage à la position calculée, puis 1 et 2 pixels plus loin, à chaque changement de direction demandé (changerDirection())
    for(int essai = 0; essai <= 2 && !trouve; essai++){
        int essaiX = nouveauX + essai * pasX;
        int essaiY = nouveauY + essai * pasY;

        // Centre de la voiture après le virage, pour le sens de la course
        int nouveauCentreX = essaiX + LARGEUR_VOITURE_EO / 2;
        int nouveauCentreY = essaiY + HAUTEUR_VOITURE_EO / 2;
        // Centre après le virage en position Nord-Sud (changerDirection())
        if(nouveauNS){
            nouveauCentreX = essaiX + LARGEUR_VOITURE_NS / 2;
            nouveauCentreY = essaiY + HAUTEUR_VOITURE_NS / 2;
        }

        // Sens permis après le virage : test des murs (changerDirection())
        if(carte.sensPermis(nouveauCentreX, nouveauCentreY, dir)){
            // Essai temporaire : collision() teste la voiture tournée (avec le bitmap de dir),
            // puis la même voiture avancée d'un pixel
            posX = essaiX;
            posY = essaiY;
            voitureNS = nouveauNS;
            direction = dir;
            bool mur = collision();
            // Pas de mur : la voiture doit aussi pouvoir avancer d'un pixel (changerDirection())
            if(!mur){
                posX = essaiX + pasX;
                posY = essaiY + pasY;
                mur = collision();
            }
            posX = ancienX;
            posY = ancienY;
            voitureNS = ancienNS;
            direction = ancienneDirection;
            // Essai réussi : position gardée (changerDirection())
            if(!mur){
                nouveauX = essaiX;
                nouveauY = essaiY;
                trouve = true;
            }
        }
    }

    // Aucun essai réussi : la direction ne change pas (changerDirection())
    if(!trouve){
        return; // pas la place de tourner ici
    }

    effacer();          // effacement avec l'ancien bitmap, avant le changement de direction
    posX = nouveauX;
    posY = nouveauY;
    voitureNS = nouveauNS;
    direction = dir;
    dessiner();
}

//***************************************************************
// avance vérifie le bouton A (appuyé = niveau bas).
// Appelée par : deplacer() (Voiture.cpp)
// Paramètres: aucun
// Retour: vrai si A est appuyé
//***************************************************************
bool Voiture::avance(){
    // A appuyé (niveau bas) (avance(), à chaque loop() de l'état Jeu)
    if(isBitSet(PINC, BTN_A) == LOW){
        return true;
    }
    return false;
}

//***************************************************************
// freine vérifie le bouton B (appuyé = niveau bas).
// Appelée par : deplacer() (Voiture.cpp)
// Paramètres: aucun
// Retour: vrai si B est appuyé
//***************************************************************
bool Voiture::freine(){
    // B appuyé (niveau bas) (freine(), à chaque loop() de l'état Jeu)
    if(isBitSet(PINC, BTN_B) == LOW){
        return true;
    }
    return false;
}

//***************************************************************
// nitro gère le nitro avec millis() (cours 9 de Micro 1) :
//   - C tenu (avec A) : le nitro dure au maximum NITRO ms
//   - après ces NITRO ms, ou si C est relâché avant, le nitro se
//     recharge pendant RECHARGE_NITRO ms ; pendant la recharge, la
//     fonction retourne faux même si C est tenu
//   - après la recharge, le nitro repart dès que C est tenu
//   - si triche_active est vrai : vrai tant que C est tenu, sans
//     limite et sans recharge
// nitro() n'est appelée que pendant que la voiture roule (A tenu, pas
// de frein). Si elle n'a pas été appelée depuis plus de
// TEMPS_DEPLACEMENT_LENT ms, le nitro est considéré comme interrompu,
// comme si C avait été relâché au dernier appel.
// Appelée par : deplacer() (Voiture.cpp)
// Paramètres: aucun
// Retour: vrai si le nitro est actif
//***************************************************************
bool Voiture::nitro(){
    bool boutonC = (isBitSet(PINC, BTN_C) == LOW);
    unsigned long maintenant = millis();

    // Triche : nitro infini tant que C est tenu (nitro(), à chaque déplacement demandé)
    if(triche_active){
        return boutonC;
    }

    // Nitro interrompu : C relâché, ou plus d'appel depuis TEMPS_DEPLACEMENT_LENT ms (nitro())
    if(nitroEnCours && (!boutonC || maintenant - dernierNitro > TEMPS_DEPLACEMENT_LENT)){
        nitroEnCours = false;
        finNitro = dernierNitro;           // la recharge part du dernier moment où le nitro était actif
    }

    // Nitro terminé après NITRO ms (nitro())
    if(nitroEnCours && maintenant - debutNitro >= NITRO){
        nitroEnCours = false;
        finNitro = debutNitro + NITRO;
    }

    // Recharge terminée après RECHARGE_NITRO ms (nitro())
    if(!nitroEnCours && !nitroCharge && maintenant - finNitro >= RECHARGE_NITRO){
        nitroCharge = true;
    }

    // Nouveau nitro : C tenu et nitro chargé (nitro())
    if(boutonC && nitroCharge && !nitroEnCours){
        nitroEnCours = true;
        nitroCharge = false;
        debutNitro = maintenant;
    }

    // Nitro actif : le moment est gardé pour détecter une interruption (nitro())
    if(nitroEnCours){
        dernierNitro = maintenant;
        return true;
    }
    return false;
}

//***************************************************************
// collision vérifie chaque pixel allumé de la voiture (selon sa
// position, son orientation et sa direction) : s'il tombe sur un mur
// du circuit, il y a collision. Hors de l'écran compte comme un mur
// (Circuit::estMur()), donc la voiture ne sort pas de l'écran.
// Voiture:: est l'opérateur de portée (cours 7 de Micro 2) : la
// méthode a accès à posX et posY.
// Appelée par : deplacer() (Voiture.cpp),
//               changerDirection() (Voiture.cpp)
// Paramètres: aucun
// Retour: vrai si la voiture touche un mur
//***************************************************************
bool Voiture::collision(){
    // Voiture en position Nord-Sud ou Est-Ouest (collision(), à chaque déplacement et à chaque essai de virage)
    if(voitureNS){
        // Parcourt les 4 x 3 pixels de la voiture Nord-Sud (collision())
        for(int i = 0; i < HAUTEUR_VOITURE_NS; i++){
            for(int j = 0; j < LARGEUR_VOITURE_NS; j++){
                if(pixelAllume(posX + j, posY + i) && carte.estMur(posX + j, posY + i)){
                    return true;
                }
            }
        }
    }
    else{
        // Parcourt les 3 x 4 pixels de la voiture Est-Ouest (collision())
        for(int i = 0; i < HAUTEUR_VOITURE_EO; i++){
            for(int j = 0; j < LARGEUR_VOITURE_EO; j++){
                if(pixelAllume(posX + j, posY + i) && carte.estMur(posX + j, posY + i)){
                    return true;
                }
            }
        }
    }
    return false;
}

//***************************************************************
// pixelAllume vérifie si la voiture a un pixel allumé (1, 2 ou 3 dans
// le bitmap de sa direction) à la position (x, y) de la matrice. Les
// cases vides (0) ne comptent pas. Sert aux collisions pixel par pixel
// (inspiré de check_kill() du jeu MOMO_SPACE).
// Appelée par : touche_voiture() (Jeton.cpp),
//               touche_voiture() (Obstacle.cpp),
//               collision() (Voiture.cpp)
// Paramètres: x, y = position du pixel à vérifier sur la matrice
// Retour: vrai si un pixel de la voiture est allumé à cet endroit
//***************************************************************
bool Voiture::pixelAllume(int x, int y){
    int i = y - posY;   // ligne dans le bitmap
    int j = x - posX;   // colonne dans le bitmap

    // Voiture en position Nord-Sud (pixelAllume(), à chaque test de collision)
    if(voitureNS){
        if(i < 0 || i >= HAUTEUR_VOITURE_NS || j < 0 || j >= LARGEUR_VOITURE_NS){
            return false;   // en dehors de la voiture
        }
        if(direction == DIR_BAS){
            return bitmap_VoitureSud[i][j] != 0;
        }
        return bitmap_voitureNordSud[i][j] != 0;
    }

    // Voiture Est-Ouest : en dehors de la voiture (pixelAllume())
    if(i < 0 || i >= HAUTEUR_VOITURE_EO || j < 0 || j >= LARGEUR_VOITURE_EO){
        return false;
    }
    if(direction == DIR_GAUCHE){
        return bitmap_voitureOuestEst[i][j] != 0;
    }
    return bitmap_voitureEstOuest[i][j] != 0;
}

//***************************************************************
// dessiner dessine la voiture avec la couleur choisie dans le menu.
// La librairie inverse le vert et le bleu : Color888(rouge, bleu, vert).
// Appelée par : etatJeu() (Jeu.cpp), verifierCoin() (Objets.cpp),
//               verifierObstacle() (Objets.cpp),
//               placerDepart() (Voiture.cpp),
//               teleporter() (Voiture.cpp), deplacer() (Voiture.cpp),
//               changerDirection() (Voiture.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Voiture::dessiner(){
    afficher(matrix.Color888(couleurR, couleurB, couleurG));
}

//***************************************************************
// effacer efface la voiture en la redessinant en noir.
// Appelée par : bouge_voiture_titre() (Menu.cpp),
//               teleporter() (Voiture.cpp), deplacer() (Voiture.cpp),
//               changerDirection() (Voiture.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Voiture::effacer(){
    afficher(matrix.Color888(0, 0, 0));
}

//***************************************************************
// afficher dessine les pixels allumés du bitmap qui correspond à la
// direction de la voiture (1 toujours à l'avant).
// Appelée par : dessiner() (Voiture.cpp), effacer() (Voiture.cpp)
// Paramètres: couleur = couleur des pixels (0 = noir, pour effacer)
// Retour: aucun
//***************************************************************
void Voiture::afficher(int couleur){
    // Bitmap selon l'orientation et la direction, à chaque dessin ou effacement (afficher())
    if(voitureNS){
        // Parcourt les 4 x 3 pixels de la voiture Nord-Sud (afficher())
        for(int i = 0; i < HAUTEUR_VOITURE_NS; i++){
            for(int j = 0; j < LARGEUR_VOITURE_NS; j++){
                int pixel;
                if(direction == DIR_BAS){
                    pixel = bitmap_VoitureSud[i][j];
                }
                else{
                    pixel = bitmap_voitureNordSud[i][j];
                }
                if(pixel){
                    matrix.drawPixel(posX + j, posY + i, couleur);
                }
            }
        }
    }
    else{
        // Parcourt les 3 x 4 pixels de la voiture Est-Ouest (afficher())
        for(int i = 0; i < HAUTEUR_VOITURE_EO; i++){
            for(int j = 0; j < LARGEUR_VOITURE_EO; j++){
                int pixel;
                if(direction == DIR_GAUCHE){
                    pixel = bitmap_voitureOuestEst[i][j];
                }
                else{
                    pixel = bitmap_voitureEstOuest[i][j];
                }
                if(pixel){
                    matrix.drawPixel(posX + j, posY + i, couleur);
                }
            }
        }
    }
}
