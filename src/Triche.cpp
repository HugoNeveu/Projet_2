//**********************************************************
// Triche.cpp : code de triche du menu.
// A + B dans le menu ouvre l'écran de triche, qui active ou désactive
// la triche avec une animation de 3 secondes.
// triche_active est lu par Voiture::nitro() (Voiture.cpp : nitro
// infini) et par verifierObstacle() (Objets.cpp : vies infinies).
//**********************************************************

#include <Boutons.h>
#include <Etats.h>
#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Triche.h>
#include <Jeu.h>
#include <bits_manip.h>

extern MOMO_RGB_Matrix matrix;

bool triche_active = false; // vrai quand la triche est activée (nitro et vies infinis)

// Couleurs de l'arc-en-ciel : rouge, jaune, vert, cyan, bleu, magenta (remplies dans etat_triche())
unsigned int tuiArcEnCiel[6];

// Lettres du mot affiché pendant l'animation (tableau de char, cours 7 de Micro 1)
char tcTriche[7] = "TRICHE";

// Icônes de l'animation de la triche (1 = pixel allumé)
bool bitmap_Eclair[HAUTEUR_ECLAIR][LARGEUR_ECLAIR]{
    0, 0, 0, 1, 1, 0,
    0, 0, 1, 1, 0, 0,
    0, 1, 1, 0, 0, 0,
    1, 1, 1, 1, 1, 0,
    0, 0, 0, 1, 1, 0,
    0, 0, 1, 1, 0, 0,
    0, 1, 1, 0, 0, 0,
    1, 1, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0,
};

bool bitmap_Coeur[HAUTEUR_COEUR][LARGEUR_COEUR]{
    0, 1, 1, 0, 1, 1, 0,
    1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1,
    0, 1, 1, 1, 1, 1, 0,
    0, 0, 1, 1, 1, 0, 0,
    0, 0, 0, 1, 0, 0, 0,
};

bool bitmap_Infini[HAUTEUR_INFINI][LARGEUR_INFINI]{
    0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0,
    1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1,
    0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0,
};

//***************************************************************
// code_triche passe à l'état Triche quand A vient d'être appuyé
// pendant que B est tenu (B lu directement sur PINC : appuiB et
// appuiA seraient deux fronts dans la même lecture de 20 ms).
// Seulement depuis le menu principal.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void code_triche(){
    // A vient d'être appuyé pendant que B est tenu, à chaque loop() de l'état Menu (code_triche())
    if(appuiA && isBitSet(PINC, bB) == LOW){
        // Seulement depuis le menu principal (code_triche())
        if(etatMachine == Menu)
        etatMachine = Triche;
    }
}

//***************************************************************
// etat_triche inverse triche_active, puis joue une animation de
// 3 secondes : NB_IMAGES_TRICHE images, une toutes les
// TEMPS_IMAGE_TRICHE ms (delay). temps = image x 40 donne le moment
// de l'animation en ms. À la fin, l'écran est effacé et le jeu
// retourne au menu.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etat_triche(){
    // Inverse la triche, une fois par passage dans l'état Triche (etat_triche())
    if(triche_active == false){
        triche_active = true;
    }else{
        triche_active = false;
    }

    // Couleurs de l'arc-en-ciel (la librairie inverse le vert et le bleu : Color888(rouge, bleu, vert))
    tuiArcEnCiel[0] = matrix.Color888(255, 0, 0);     // rouge
    tuiArcEnCiel[1] = matrix.Color888(255, 0, 255);   // jaune
    tuiArcEnCiel[2] = matrix.Color888(0, 0, 255);     // vert
    tuiArcEnCiel[3] = matrix.Color888(0, 255, 255);   // cyan
    tuiArcEnCiel[4] = matrix.Color888(0, 255, 0);     // bleu
    tuiArcEnCiel[5] = matrix.Color888(255, 255, 0);   // magenta

    // Dessine les 75 images de l'animation, une toutes les 40 ms, une fois par passage dans l'état Triche (etat_triche())
    for(int image = 0; image < NB_IMAGES_TRICHE; image++){
        int temps = image * TEMPS_IMAGE_TRICHE;
        // Animation de la triche activée ou désactivée (etat_triche())
        if(triche_active){
            animationTricheOn(temps);
        }else{
            animationTricheOff(temps);
        }
        delay(TEMPS_IMAGE_TRICHE);
    }

    matrix.setTextSize(1);
    matrix.fillScreen(matrix.Color888(0, 0, 0));
    etatMachine = Menu;
}

//***************************************************************
// animationTricheOn dessine une image de l'animation « triche ON » :
//   0 à 300 ms     : flash, écran blanc et noir aux 75 ms
//   300 à 1700 ms  : bordure arc-en-ciel qui tourne, « TRICHE » qui
//                    glisse depuis la droite, « ON » vert à 1000 ms
//                    (clignote aux 150 ms jusqu'à 1500 ms)
//   1700 à 3000 ms : intérieur effacé, bordure qui tourne, éclair et
//                    infini (1700 ms), cœur et infini (2100 ms) ;
//                    l'éclair et le cœur pulsent aux 250 ms
// Seule la zone qui bouge est effacée (pas de fillScreen à chaque image).
// Appelée par : etat_triche() (Triche.cpp)
// Paramètres: temps = moment de l'animation en ms (0 à 2960)
// Retour: aucun
//***************************************************************
void animationTricheOn(int temps){
    // Étape 1, de 0 à 300 ms : flash et noir aux 75 ms (animationTricheOn(), à chaque image)
    if(temps < 300){
        if((temps / 75) % 2 == 0){
            matrix.fillScreen(matrix.Color888(100, 100, 100));
        }else{
            matrix.fillScreen(matrix.Color888(0, 0, 0));
        }
    }
    // Étape 2, de 300 à 1700 ms : bordure, « TRICHE » et « ON » (animationTricheOn(), à chaque image)
    else if(temps < 1700){
        // Première image de l'étape : écran noir après le flash (animationTricheOn())
        if(temps < 300 + TEMPS_IMAGE_TRICHE){
            matrix.fillScreen(matrix.Color888(0, 0, 0));
        }
        afficheMotTriche(temps, true);
        // « ON » à partir de 1000 ms : clignote aux 150 ms jusqu'à 1500 ms, puis reste allumé (animationTricheOn())
        if(temps >= 1000){
            matrix.setTextSize(2);
            if(temps >= 1500 || ((temps - 1000) / 150) % 2 == 0){
                matrix.setCursor(20, 14);
                matrix.setTextColor(matrix.Color888(0, 0, 255));   // vert
                matrix.print("ON");
            }else{
                matrix.fillRect(20, 14, 24, 16, matrix.Color888(0, 0, 0));
            }
            matrix.setTextSize(1);
        }
        dessineBordure(temps / 20, true);   // dessinée en dernier : elle reste par-dessus le texte qui glisse
    }
    // Étape 3, de 1700 à 3000 ms : icônes du nitro (éclair) et des vies (cœur) infinis (animationTricheOn(), à chaque image)
    else{
        // Première image de l'étape : intérieur effacé, la bordure reste (animationTricheOn())
        if(temps < 1700 + TEMPS_IMAGE_TRICHE){
            matrix.fillRect(1, 1, 62, 30, matrix.Color888(0, 0, 0));
        }
        // Éclair jaune ou orange (pulsation aux 250 ms) et infini magenta (animationTricheOn())
        if((temps / 250) % 2 == 0){
            dessineIcone(ICONE_ECLAIR, 19, 6, matrix.Color888(255, 0, 255));   // jaune
        }else{
            dessineIcone(ICONE_ECLAIR, 19, 6, matrix.Color888(255, 0, 128));   // orange
        }
        dessineIcone(ICONE_INFINI, 31, 8, matrix.Color888(255, 255, 0));       // magenta
        // Cœur rouge ou rouge pâle (pulsation aux 250 ms) et infini cyan, à partir de 2100 ms (animationTricheOn())
        if(temps >= 2100){
            if((temps / 250) % 2 == 0){
                dessineIcone(ICONE_COEUR, 18, 20, matrix.Color888(255, 0, 0));     // rouge
            }else{
                dessineIcone(ICONE_COEUR, 18, 20, matrix.Color888(255, 96, 96));   // rouge pâle
            }
            dessineIcone(ICONE_INFINI, 31, 20, matrix.Color888(0, 255, 255));      // cyan
        }
        dessineBordure(temps / 20, true);
    }
}

//***************************************************************
// animationTricheOff dessine une image de l'animation « triche OFF » :
//   0 à 300 ms    : flash, écran rouge et noir aux 150 ms
//   300 à 3000 ms : bordure rouge fixe, « TRICHE » blanc qui glisse
//                   depuis la droite, « OFF » rouge à partir de 1000 ms
// Appelée par : etat_triche() (Triche.cpp)
// Paramètres: temps = moment de l'animation en ms (0 à 2960)
// Retour: aucun
//***************************************************************
void animationTricheOff(int temps){
    // Étape 1, de 0 à 300 ms : flash rouge et noir aux 150 ms (animationTricheOff(), à chaque image)
    if(temps < 300){
        if((temps / 150) % 2 == 0){
            matrix.fillScreen(matrix.Color888(255, 0, 0));
        }else{
            matrix.fillScreen(matrix.Color888(0, 0, 0));
        }
    }
    // Étape 2, de 300 à 3000 ms : bordure rouge, « TRICHE » et « OFF » (animationTricheOff(), à chaque image)
    else{
        // Première image de l'étape : écran noir après le flash (animationTricheOff())
        if(temps < 300 + TEMPS_IMAGE_TRICHE){
            matrix.fillScreen(matrix.Color888(0, 0, 0));
        }
        afficheMotTriche(temps, false);
        // « OFF » à partir de 1000 ms, toujours allumé (animationTricheOff())
        if(temps >= 1000){
            matrix.setTextSize(2);
            matrix.setCursor(14, 14);
            matrix.setTextColor(matrix.Color888(255, 0, 0));   // rouge
            matrix.print("OFF");
            matrix.setTextSize(1);
        }
        dessineBordure(0, false);
    }
}

//***************************************************************
// dessineBordure colorie les 188 pixels du tour de l'écran. En
// arc-en-ciel, les pixels vont par groupes de 6 de la même couleur et
// le décalage fait tourner les couleurs. Sinon, la bordure est rouge.
// Appelée par : animationTricheOn() (Triche.cpp),
//               animationTricheOff() (Triche.cpp)
// Paramètres: decalage = nombre de pixels de rotation des couleurs
//             arcEnCiel = vrai pour l'arc-en-ciel, faux pour le rouge
// Retour: aucun
//***************************************************************
void dessineBordure(int decalage, bool arcEnCiel){
    // Parcourt les 188 pixels du tour de l'écran, à chaque image de l'animation (dessineBordure())
    for(int position = 0; position < 188; position++){
        // Couleur du groupe de 6 pixels, ou rouge (dessineBordure())
        if(arcEnCiel){
            pixelBordure(position, tuiArcEnCiel[((position + decalage) / 6) % 6]);
        }else{
            pixelBordure(position, tuiArcEnCiel[0]);
        }
    }
}

//***************************************************************
// pixelBordure allume un pixel du tour de l'écran, numéroté dans le
// sens horaire à partir du coin en haut à gauche :
//   0 à 63    : rangée du haut (y = 0), x = 0 à 63
//   64 à 94   : colonne de droite (x = 63), y = 1 à 31
//   95 à 157  : rangée du bas (y = 31), x = 62 à 0
//   158 à 187 : colonne de gauche (x = 0), y = 30 à 1
// Appelée par : dessineBordure() (Triche.cpp)
// Paramètres: position = numéro du pixel (0 à 187), couleur = couleur
// Retour: aucun
//***************************************************************
void pixelBordure(int position, unsigned int couleur){
    // Côté du tour de l'écran selon le numéro du pixel (pixelBordure())
    if(position < 64){
        matrix.drawPixel(position, 0, couleur);
    }else if(position < 95){
        matrix.drawPixel(63, position - 63, couleur);
    }else if(position < 158){
        matrix.drawPixel(157 - position, 31, couleur);
    }else{
        matrix.drawPixel(0, 188 - position, couleur);
    }
}

//***************************************************************
// afficheMotTriche efface la zone du mot (y = 3 à 10, intérieur de la
// bordure), puis écrit « TRICHE » en taille 1 à x = 64 - (temps - 300)
// x 50 / 800 (calculé comme (temps - 300) / 16), sans descendre sous
// 14 : le mot glisse depuis la droite.
// En arc-en-ciel, la lettre i a la couleur (i + temps / 100) % 6, qui
// avance d'une case toutes les 100 ms. Sinon, le mot est blanc.
// Appelée par : animationTricheOn() (Triche.cpp),
//               animationTricheOff() (Triche.cpp)
// Paramètres: temps = moment de l'animation en ms
//             arcEnCiel = vrai pour des lettres arc-en-ciel, faux pour du blanc
// Retour: aucun
//***************************************************************
void afficheMotTriche(int temps, bool arcEnCiel){
    int x = 64 - (temps - 300) / 16;   // (temps - 300) x 50 / 800 = (temps - 300) / 16 : sans dépasser un int de 16 bits (32767)
    // Le mot s'arrête à x = 14 (afficheMotTriche())
    if(x < 14){
        x = 14;
    }
    matrix.fillRect(1, 3, 62, 8, matrix.Color888(0, 0, 0));   // efface seulement la zone du mot
    matrix.setTextSize(1);
    // Écrit les 6 lettres, chacune à 6 pixels de la précédente, à chaque image de l'étape 2 (afficheMotTriche())
    for(int i = 0; i < 6; i++){
        // Couleur de la lettre : arc-en-ciel ou blanc (afficheMotTriche())
        if(arcEnCiel){
            matrix.setTextColor(tuiArcEnCiel[(i + temps / 100) % 6]);
        }else{
            matrix.setTextColor(matrix.Color888(255, 255, 255));
        }
        matrix.setCursor(x + i * 6, 3);
        matrix.print(tcTriche[i]);
    }
}

//***************************************************************
// dessineIcone dessine une des icônes de l'animation (éclair, cœur ou
// infini) à une position et dans une couleur données. Les pixels à 0
// ne sont pas touchés.
// Appelée par : animationTricheOn() (Triche.cpp)
// Paramètres: icone = ICONE_ECLAIR, ICONE_COEUR ou ICONE_INFINI
//             x, y = coin en haut à gauche, couleur = couleur des pixels
// Retour: aucun
//***************************************************************
void dessineIcone(int icone, int x, int y, unsigned int couleur){
    // Parcourt la plus grande icône (9 lignes x 11 colonnes), à chaque image de l'étape 3 (dessineIcone())
    for(int i = 0; i < HAUTEUR_ECLAIR; i++){
        for(int j = 0; j < LARGEUR_INFINI; j++){
            // Pixel allumé dans le bitmap de l'icône (dessineIcone())
            if(pixelIcone(icone, i, j)){
                matrix.drawPixel(x + j, y + i, couleur);
            }
        }
    }
}

//***************************************************************
// pixelIcone lit un pixel du bitmap d'une icône. En dehors du bitmap,
// le pixel est éteint. Cette fonction évite de passer les tableaux de
// tailles différentes en paramètre (pas de pointeur).
// Appelée par : dessineIcone() (Triche.cpp)
// Paramètres: icone = ICONE_ECLAIR, ICONE_COEUR ou ICONE_INFINI
//             i = ligne, j = colonne
// Retour: vrai si le pixel est allumé
//***************************************************************
bool pixelIcone(int icone, int i, int j){
    // Bitmap de l'icône demandée, si (i, j) est dans le bitmap (pixelIcone())
    if(icone == ICONE_ECLAIR && i < HAUTEUR_ECLAIR && j < LARGEUR_ECLAIR){
        return bitmap_Eclair[i][j];
    }
    if(icone == ICONE_COEUR && i < HAUTEUR_COEUR && j < LARGEUR_COEUR){
        return bitmap_Coeur[i][j];
    }
    if(icone == ICONE_INFINI && i < HAUTEUR_INFINI && j < LARGEUR_INFINI){
        return bitmap_Infini[i][j];
    }
    return false;
}
