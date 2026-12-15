#include <Arduino.h>

#include <MOMO_RGB_Matrix.h>

#include <Voiture.h>

#include <bits_manip.h>

#include <Circuit.h>

extern MOMO_RGB_Matrix matrix;

extern Circuit carte; // Modif: (5 décembre): le circuit est créé dans Jeu.cpp, je m'en sers pour les collisions

#define BTN_HAUT PC2

#define BTN_BAS PC7

#define BTN_GAUCHE PC1

#define BTN_DROITE PC3

#define BTN_A PC6  // avancer

#define BTN_B PC4  // freiner

#define BTN_C PC5  // nitro

#define LARGEUR_MATRICE 64

#define HAUTEUR_MATRICE 32

#define TEMPS_DEPLACEMENT_LENT 200 // ms entre deux déplacements (le plus lent)

#define TEMPS_DEPLACEMENT_RAPIDE 40 // ms entre deux déplacements (le plus rapide)

unsigned long appuiBC = 0;

// 0 = Vide

// 1 = Devant

// 2 = Cote/Milieu

// 3 = Arriere

// Voiture qui monte (DIR_HAUT) : avant en haut

// Modif: (5 décembre): nouvelle forme de l'auto (la même tournée pour aller vers le haut)

int bitmap_voitureNordSud[HAUTEUR_VOITURE_NS][LARGEUR_VOITURE_NS] = { // Modif: (5 décembre): dans la SRAM, en int comme mon bitmap de départ

    {0, 1, 0},

    {2, 2, 2},

    {0, 2, 0},

    {3, 3, 3}};

// Voiture qui descend (DIR_BAS) : avant en bas

// Modif: (5 décembre): nouvelle forme de l'auto (avant en bas)

int bitmap_VoitureSud[HAUTEUR_VOITURE_NS][LARGEUR_VOITURE_NS] = { // Modif: (5 décembre): dans la SRAM, en int comme mon bitmap de départ

    {3, 3, 3},

    {0, 2, 0},

    {2, 2, 2},

    {0, 1, 0}};

// Voiture qui va à droite (DIR_DROITE) : avant à droite

// Modif: (5 décembre): nouvelle forme de l'auto : 3 = arrière, 2 = côtés, 1 = avant

//   3 0 2 0

//   3 2 2 1

//   3 0 2 0

int bitmap_voitureEstOuest[HAUTEUR_VOITURE_EO][LARGEUR_VOITURE_EO] = { // Modif: (5 décembre): dans la SRAM, en int comme mon bitmap de départ

    {3, 0, 2, 0},

    {3, 2, 2, 1},

    {3, 0, 2, 0}};

// Voiture qui va à gauche (DIR_GAUCHE) : avant à gauche

// Modif: (5 décembre): nouvelle forme de l'auto, vue dans le miroir (avant à gauche)

int bitmap_voitureOuestEst[HAUTEUR_VOITURE_EO][LARGEUR_VOITURE_EO] = { // Modif: (5 décembre): dans la SRAM, en int comme mon bitmap de départ

    {0, 2, 0, 3},

    {1, 2, 2, 3},

    {0, 2, 0, 3}};


// Garde une valeur entre 0 et 255

// Modif: (5 décembre): pris du jeu MOMO_SPACE : constrain(valeur, min, max) d'Arduino (cours 12 de Micro 1) fait la même chose que mes deux if

int limite255(int valeur){

    return constrain(valeur, 0, 255);

}

//constructeur par défaut : ma voiture est blanche, arrêtée en (0, 0) (cours 7 de Micro 2)

Voiture::Voiture(){

    this->couleurR = 255; // voiture blanche au départ

    this->couleurG = 255;

    this->couleurB = 255;

    this->posX = 0;

    this->posY = 0;

    this->direction = ARRET;

    this->voitureNS = false;

    this->ancienDeplacement = 0;

}

//constructeur avec la couleur en paramètre : je passe par les Set pour garder chaque valeur entre 0 et 255

Voiture::Voiture(int couleurR, int couleurG, int couleurB){

    setCouleurR(couleurR);

    setCouleurG(couleurG);

    setCouleurB(couleurB);

    this->posX = 0;

    this->posY = 0;

    this->direction = ARRET;

    this->voitureNS = false;

    this->ancienDeplacement = 0;

}

// Si btn_a est appuyé, le véhicule avance

bool Voiture::avance(){

    if(isBitSet(PINC, BTN_A) == LOW){

        return true;

    }

    return false;

}

// Si btn_b est appuyé, le véhicule freine

bool Voiture::freine(){

    if(isBitSet(PINC, BTN_B) == LOW){

        return true;

    }

    return false;

}

// Si btn_c est appuyé, le véhicule utilise le nitro

bool Voiture::nitro(){
    if(isBitSet(PINC, BTN_C) == LOW){
        if(millis() - appuiBC >= NITRO){
            appuiBC = millis();
            return false;
        }

        return true;

    }

    return false;

}

// Si HAUT, BAS, DROITE ou GAUCHE est appuyé, le véhicule se met dans l'orientation voulue.

// Le bitmap suit la direction : 1 toujours à l'avant et 3 toujours à l'arrière.

void Voiture::orienter(){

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

//Get et Set de la couleur (accesseurs et mutateurs, cours 7 de Micro 2) : mes Set gardent la valeur entre 0 et 255 (encapsulation)

int Voiture::getCouleurR(){

    return couleurR;

}

void Voiture::setCouleurR(int couleurR){

    this->couleurR = limite255(couleurR);

}

int Voiture::getCouleurG(){

    return couleurG;

}

void Voiture::setCouleurG(int couleurG){

    this->couleurG = limite255(couleurG);

}

int Voiture::getCouleurB(){

    return couleurB;

}

void Voiture::setCouleurB(int couleurB){

    this->couleurB = limite255(couleurB);

}

//Get de la position et de la direction

int Voiture::getPosX(){

    return posX;

}

int Voiture::getPosY(){

    return posY;

}

int Voiture::getDirection(){

    return direction;

}

// Dessine la voiture avec le bitmap qui correspond à sa direction (1 toujours à l'avant).

// Avec couleur = 0 (noir), ça efface la voiture.

void Voiture::afficher(int couleur){

    if(voitureNS){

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

// Couleur choisie dans le menu par le joueur, elle s'applique par la suite

// La librairie inverse le vert et le bleu : Color888(rouge, bleu, vert).

void Voiture::dessiner(){

    afficher(matrix.Color888(couleurR, couleurB, couleurG));

}

// J'efface la voiture en la redessinant en noir

void Voiture::effacer(){

    afficher(matrix.Color888(0, 0, 0));

}

// Vrai si la voiture (à la position x, y) reste au complet dans l'écran.

// Les murs du circuit, je les vérifie dans collision().

/* bool Voiture::dansLaMatrice(int x, int y, bool nordSud){

    int largeur = LARGEUR_VOITURE_EO;

    int hauteur = HAUTEUR_VOITURE_EO;

    if(nordSud){

        largeur = LARGEUR_VOITURE_NS;

        hauteur = HAUTEUR_VOITURE_NS;

    }

    return x >= 0 && y >= 0 && x + largeur <= LARGEUR_MATRICE && y + hauteur <= HAUTEUR_MATRICE;

}

*/

// Modif: (5 décembre): plus besoin de dansLaMatrice() : estMur() du circuit dit déjà qu'en dehors de l'écran,

// c'est un mur. collision() empêche donc ma voiture de sortir de l'écran.

// Je place la voiture au départ : arrêtée, couchée (Est-Ouest), puis je la dessine

void Voiture::placerDepart(int x, int y){

    posX = x;

    posY = y;

    direction = ARRET;  // la voiture part à la première flèche

    voitureNS = false;  // couchée (Est-Ouest) au départ

    ancienDeplacement = millis();

    dessiner();

}

// Change la direction. Quand la voiture tourne (Nord-Sud <-> Est-Ouest),

// je la recentre d'un pixel. Si elle n'a pas la place de tourner, elle garde sa direction.

void Voiture::changerDirection(int dir){

    if(dir == direction || dir == ARRET){

        return;

    }

    // Modif: (5 décembre): je ne peux pas reculer : pas de demi-tour direct

    // (DROITE <-> GAUCHE ou HAUT <-> BAS). Au départ (ARRET), toutes les directions sont permises.

    if((direction == DIR_DROITE && dir == DIR_GAUCHE) || (direction == DIR_GAUCHE && dir == DIR_DROITE) ||

       (direction == DIR_HAUT && dir == DIR_BAS) || (direction == DIR_BAS && dir == DIR_HAUT)){

        return;

    }

    // Modif: (5 décembre): je respecte le sens de la course du circuit (niveau 1 : sens horaire).

    // Je donne le centre de ma voiture au circuit pour savoir dans quelle partie de la piste je suis.

    int centreX = posX + LARGEUR_VOITURE_EO / 2;

    int centreY = posY + HAUTEUR_VOITURE_EO / 2;

    if(voitureNS){

        centreX = posX + LARGEUR_VOITURE_NS / 2;

        centreY = posY + HAUTEUR_VOITURE_NS / 2;

    }

    if(!carte.sensPermis(centreX, centreY, dir)){

        return;   // contresens : la voiture garde sa direction

    }

    bool nouveauNS = (dir == DIR_HAUT || dir == DIR_BAS);

    int nouveauX = posX;

    int nouveauY = posY;

    // Modif: (5 décembre): je tourne en gardant l'AVANT de ma voiture à sa place.

    // Avant, je tournais autour du centre : la voiture reculait d'un pixel à chaque virage.

    if(nouveauNS && !voitureNS){        // Est-Ouest -> Nord-Sud

        if(direction == DIR_DROITE) nouveauX = posX + LARGEUR_VOITURE_EO - LARGEUR_VOITURE_NS;   // je garde le bord droit (l'avant) - Modif: (5 décembre): calculé avec les #define

        else if(direction == DIR_GAUCHE) nouveauX = posX;     // je garde le bord gauche (l'avant)

        else nouveauX = posX;                                 // au départ (ARRET) : je garde le bord gauche (la course part vers la gauche)

        if(dir == DIR_HAUT) nouveauY = posY + HAUTEUR_VOITURE_EO - HAUTEUR_VOITURE_NS;           // je garde le bas et je m'allonge vers le haut

        else nouveauY = posY;                                 // je garde le haut et je m'allonge vers le bas

    }

    else if(!nouveauNS && voitureNS){   // Nord-Sud -> Est-Ouest

        if(direction == DIR_BAS) nouveauY = posY + HAUTEUR_VOITURE_NS - HAUTEUR_VOITURE_EO;      // je garde le bas (l'avant)

        else nouveauY = posY;                                 // je garde le haut (l'avant)

        if(dir == DIR_GAUCHE) nouveauX = posX + LARGEUR_VOITURE_NS - LARGEUR_VOITURE_EO;         // je garde le bord droit et je m'allonge vers la gauche

        else nouveauX = posX;                                 // je garde le bord gauche et je m'allonge vers la droite

    }

    // Modif: (5 décembre): j'essaie de tourner à la position calculée, puis, si c'est bloqué par un mur,

    // 1 ou 2 pixels plus loin dans la NOUVELLE direction (toujours vers l'avant, jamais en arrière).

    // Ça évite de rester coincé quand une roue accroche le coin d'un mur.

    int pasX = 0;

    int pasY = 0;

    if(dir == DIR_HAUT) pasY = -1;

    else if(dir == DIR_BAS) pasY = 1;

    else if(dir == DIR_GAUCHE) pasX = -1;

    else if(dir == DIR_DROITE) pasX = 1;

    int ancienX = posX;

    int ancienY = posY;

    bool ancienNS = voitureNS;

    bool trouve = false;

    // Modif: (5 décembre): sans « continue » : chaque essai passe les vérifications une à la suite de l'autre (if imbriqués)

    for(int essai = 0; essai <= 2 && !trouve; essai++){

        int essaiX = nouveauX + essai * pasX;

        int essaiY = nouveauY + essai * pasY;

        // je vérifie le sens de la course avec le centre de la voiture APRÈS le virage

        int nouveauCentreX = essaiX + LARGEUR_VOITURE_EO / 2;

        int nouveauCentreY = essaiY + HAUTEUR_VOITURE_EO / 2;

        if(nouveauNS){

            nouveauCentreX = essaiX + LARGEUR_VOITURE_NS / 2;

            nouveauCentreY = essaiY + HAUTEUR_VOITURE_NS / 2;

        }

        // la voiture ne doit pas être à contresens après le virage (le bord de l'écran est vérifié par collision())

        if(carte.sensPermis(nouveauCentreX, nouveauCentreY, dir)){

            // la voiture tournée ne doit pas être dans un mur, et elle doit pouvoir avancer d'au moins 1 pixel

            posX = essaiX;

            posY = essaiY;

            voitureNS = nouveauNS;

            bool mur = collision();

            if(!mur){

                posX = essaiX + pasX;

                posY = essaiY + pasY;

                mur = collision();

            }

            posX = ancienX;

            posY = ancienY;

            voitureNS = ancienNS;

            if(!mur){

                nouveauX = essaiX;

                nouveauY = essaiY;

                trouve = true;

            }

        }

    }

    if(!trouve){

        return; // pas la place de tourner ici

    }

    effacer();          // efface avec l'ancien bitmap (avant de changer la direction)

    posX = nouveauX;

    posY = nouveauY;

    voitureNS = nouveauNS;

    direction = dir;

    dessiner();

}

// Lit les boutons, puis avance la voiture d'un pixel dans sa direction quand le temps est passé, avec millis().

//   - flèches : changent l'orientation

//   - A tenu  : la voiture avance (200 ms par pixel)

//   - A + C   : nitro (40 ms par pixel)

//   - B tenu  : frein, la voiture n'avance pas même si A est appuyé

// Elle s'arrête au bord de l'écran.

void Voiture::deplacer(){

    orienter();

    if(direction == ARRET || !avance() || freine()){

        return;

    }

    unsigned long tempsDeplacement = TEMPS_DEPLACEMENT_LENT;

    if(nitro()){

        tempsDeplacement = TEMPS_DEPLACEMENT_RAPIDE;

    }

    if(millis() - ancienDeplacement < tempsDeplacement){

        return;

    }

    ancienDeplacement = millis();

    int nouveauX = posX;

    int nouveauY = posY;

    if(direction == DIR_HAUT) nouveauY--;

    else if(direction == DIR_BAS) nouveauY++;

    else if(direction == DIR_GAUCHE) nouveauX--;

    else if(direction == DIR_DROITE) nouveauX++;

    //if(!dansLaMatrice(nouveauX, nouveauY, voitureNS)){

    //    return; // bord de l'écran : la voiture ne sort pas

    //}

    // Modif: (5 décembre): je n'avance pas si la nouvelle position est à contresens

    // (ex. : je descendais le côté droit, j'ai tourné à droite et j'entre dans la piste du bas)

    int centreX = nouveauX + LARGEUR_VOITURE_EO / 2;

    int centreY = nouveauY + HAUTEUR_VOITURE_EO / 2;

    if(voitureNS){

        centreX = nouveauX + LARGEUR_VOITURE_NS / 2;

        centreY = nouveauY + HAUTEUR_VOITURE_NS / 2;

    }

    if(!carte.sensPermis(centreX, centreY, direction)){

        return;

    }

    int ancienX = posX; // Modif: (5 décembre): je garde l'ancienne position

    int ancienY = posY; // Modif: (5 décembre): au cas où il y aurait un mur

    effacer();          // efface l'ancienne position

    posX = nouveauX;

    posY = nouveauY;

    if(collision()){    // Modif: (5 décembre): mur : je reviens à l'ancienne position

        posX = ancienX;

        posY = ancienY;

        Serial.println("Collision détectée !");   // Modif: (5 décembre): déplacé ici depuis collision()

    }

    dessiner();         // dessine à la nouvelle position

}

// Modif: (5 décembre): collision() est une méthode de ma classe (Voiture:: = opérateur de portée, cours 7 de Micro 2), donc j'ai accès à posX et posY.

// Je regarde chaque pixel allumé de la voiture : s'il tombe sur un mur du circuit, il y a collision.

bool Voiture::collision(){

    // Vérifie si la voiture touche un mur ou un obstacle

    if(voitureNS){

        for(int i = 0; i < HAUTEUR_VOITURE_NS; i++){

            for(int j = 0; j < LARGEUR_VOITURE_NS; j++){

                if(bitmap_voitureNordSud[i][j] && carte.estMur(posX + j, posY + i)){

                    // La voiture touche un mur ou un obstacle

                    return true;   // Modif: (5 décembre): le message est maintenant affiché dans deplacer()

                }

            }

        }

    }

    else{

        for(int i = 0; i < HAUTEUR_VOITURE_EO; i++){

            for(int j = 0; j < LARGEUR_VOITURE_EO; j++){

                if(bitmap_voitureEstOuest[i][j] && carte.estMur(posX + j, posY + i)){

                    // La voiture touche un mur ou un obstacle

                    return true;

                }

            }

        }

    }

    return false;

}

//***************************************************************

// Modif: (5 décembre): tunnel du niveau 2. Je déplace ma voiture d'un coup à (x, y)

// en GARDANT sa direction et son orientation : elle continue de rouler à la sortie du tunnel.

// (placerDepart() remettait la voiture à ARRET et couchée : je devais réappuyer sur une flèche.)

// Paramètres: x, y = nouvelle position (coin en haut à gauche)

// Retour: aucun

//***************************************************************

void Voiture::teleporter(int x, int y){

    effacer();          // j'efface à l'ancienne place

    posX = x;

    posY = y;

    dessiner();         // je dessine à la nouvelle place

}

//***************************************************************

// Modif: (5 décembre): pour la collision pixel par pixel de check_kill() (pris du jeu MOMO_SPACE)

// Je regarde si ma voiture a un pixel allumé (1, 2 ou 3 dans le bitmap) à la position (x, y)

// de la matrice. Les coins vides de la voiture (les 0) ne comptent pas.

// Paramètres: x, y = position du pixel à vérifier sur la matrice

// Retour: vrai si un pixel de la voiture est allumé à cet endroit

//***************************************************************

bool Voiture::pixelAllume(int x, int y){

    int i = y - posY;   // ligne dans le bitmap

    int j = x - posX;   // colonne dans le bitmap

    if(voitureNS){

        if(i < 0 || i >= HAUTEUR_VOITURE_NS || j < 0 || j >= LARGEUR_VOITURE_NS){

            return false;   // en dehors de la voiture

        }

        if(direction == DIR_BAS){

            return bitmap_VoitureSud[i][j] != 0;

        }

        return bitmap_voitureNordSud[i][j] != 0;

    }

    if(i < 0 || i >= HAUTEUR_VOITURE_EO || j < 0 || j >= LARGEUR_VOITURE_EO){

        return false;

    }

    if(direction == DIR_GAUCHE){

        return bitmap_voitureOuestEst[i][j] != 0;

    }

    return bitmap_voitureEstOuest[i][j] != 0;

}
 