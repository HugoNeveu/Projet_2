//**********************************************************
// Menu.cpp : écrans du menu (machine à états, cours 6 de Micro 2).
// Debut -> Menu -> (ChoixNiveau / SelectionNiveau) ou
//                  (ChoixCouleur / SelectionCouleur / GestionCouleur)
// L'encodeur change d'écran, son bouton entre dans l'écran ou lance
// la partie, et C revient en arrière. Une voiture animée traverse
// chaque écran.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Menu.h>
#include <Boutons.h>
#include <Jeu.h>
#include <Triche.h>

extern MOMO_RGB_Matrix matrix;

int ancienPot = -1; // dernière valeur affichée du potentiomètre (-1 = forcer l'affichage)

// Paramètres de couleur
int valCouleur = 1;          // couleur sélectionnée dans l'écran (1 = R, 2 = G, 3 = B)
int SelecteurDeCouleur = 1;  // couleur confirmée avec A
int CouleurR = 255, CouleurG = 255, CouleurB = 255;

// Paramètres de niveau
int valNiveau = 1;      // niveau sélectionné dans l'écran
int choixDuNiveau = 1;  // niveau confirmé avec A (utilisé par le jeu)

// Prototypes : ces fonctions sont utilisées avant d'être écrites
void Bouton_Niveau();
void Bouton_Couleur();
int EtatCouleur(String nom, unsigned int couleurTexte, int couleur);
void lirePotentiometre();
void afficheValeur(int x, int y, int valeur);

//***************************************************************
// bouge_voiture_titre fait traverser l'écran à la voiture de gauche à
// droite, puis la fait recommencer à gauche (inspiré de
// bouge_joueur_titre() du jeu MOMO_SPACE). millis() garde une vitesse
// fixe (cours 9 de Micro 1). Utilisée par plusieurs écrans du menu.
// Appelée par : etatdebut() (Menu.cpp), etatmenu() (Menu.cpp),
//               etatchoixNiveau() (Menu.cpp),
//               selectionNiveau() (Menu.cpp),
//               etetchoixCouleur() (Menu.cpp),
//               etatSelectionCouleur() (Menu.cpp),
//               EtatCouleur() (Menu.cpp)
// Paramètres: y = hauteur de la voiture (13 sur l'écran titre, 25 dans
//             le menu, NIVEAU et COULEUR, 15 dans la sélection du
//             niveau, 21 dans la sélection de la couleur, 10 dans le
//             réglage R, G, B)
// Retour: aucun
//***************************************************************
void bouge_voiture_titre(int y){
  couleurVoitureMenu(); // la voiture du menu prend la couleur choisie (ou celle en cours de réglage)
  static unsigned long dernierMouvement = 0;    // static : garde sa valeur entre les appels (cours 1 de Micro 2)
  static int x = -LARGEUR_VOITURE_EO;           // la voiture arrive de l'extérieur de l'écran
  // Un pas de la voiture toutes les 60 ms, à chaque loop() des écrans du menu (bouge_voiture_titre())
  if(millis() - dernierMouvement >= 60){
    dernierMouvement = millis();
    voiture.effacer();
    x++;
    // Voiture sortie à droite : retour à gauche (bouge_voiture_titre())
    if(x > LARGEUR_CIRCUIT){                    // sortie à droite : retour à gauche
      x = -LARGEUR_VOITURE_EO;
    }
    voiture.placerDepart(x, y);
  }
}

//***************************************************************
// couleurVoitureMenu donne à la voiture du menu la couleur enregistrée
// (CouleurR, CouleurG, CouleurB) avec les Set de la classe Voiture
// (cours 7 de Micro 2). Pendant le réglage d'une couleur (teinte =
// ROUGE, VERT ou BLEU), cette couleur prend la valeur en direct du
// potentiomètre (ancienPot, si elle est déjà lue) : la voiture change
// de couleur pendant que le potentiomètre tourne. Hors du réglage
// (teinte = NOTHING), la voiture montre les couleurs enregistrées.
// La voiture est dessinée par Voiture::dessiner(), comme en jeu.
// Appelée par : bouge_voiture_titre() (Menu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void couleurVoitureMenu(){
  int rouge = CouleurR;
  int vert = CouleurG;
  int bleu = CouleurB;
  // Couleur en cours de réglage : valeur du potentiomètre, à chaque appel de bouge_voiture_titre()
  // pendant le réglage (couleurVoitureMenu())
  if(ancienPot >= 0){
    if(teinte == ROUGE){
      rouge = ancienPot;
    }
    else if(teinte == VERT){
      vert = ancienPot;
    }
    else if(teinte == BLEU){
      bleu = ancienPot;
    }
  }
  voiture.setCouleurR(rouge);
  voiture.setCouleurG(vert);
  voiture.setCouleurB(bleu);
}

//***************************************************************
// etatdebut affiche l'écran de départ « Kart Game ». A mène au menu.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatdebut(){
  matrix.setCursor(5, 2);
  matrix.setTextColor(matrix.Color333(255, 0, 255));
  matrix.print("Kart Game");
  matrix.drawLine(4, 10, 58, 10, matrix.Color333(0, 255, 255));
  matrix.setCursor(30, 20);
  matrix.setTextColor(matrix.Color333(255, 0, 0));
  matrix.print("A");
  matrix.drawCircle(32, 23, 5, matrix.Color333(0, 255, 255));
  bouge_voiture_titre(13);   // y = 13 : entre la ligne et le cercle du A
  // A appuyé : passage au menu, à chaque loop() de l'état Debut (etatdebut())
  if(appuiA){ // front du bouton : un appui = une action
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = Menu;
  }
}

//***************************************************************
// etatmenu affiche le menu principal « JOUER ». L'encodeur va vers
// NIVEAU (gauche) ou COULEUR (droite), son bouton lance la partie et
// C revient au début.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatmenu(){
  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));
  matrix.setCursor(18, 12);
  matrix.setTextColor(matrix.Color333(255, 0, 0));
  matrix.print("JOUER");
  matrix.setCursor(1, 1);
  matrix.print("C");
  matrix.drawTriangle(56, 11, 56, 19, 62, 15, matrix.Color333(255, 0, 255));
  matrix.drawTriangle(8, 11, 8, 19, 1, 15, matrix.Color333(255, 0, 255));
  bouge_voiture_titre(25);   // appelée avant les boutons : sinon elle replacerait la voiture sur l'écran de jeu
  long enc = lireEncodeur();
  // Encodeur tourné : écran NIVEAU (gauche) ou COULEUR (droite), à chaque loop() de l'état Menu (etatmenu())
  if(enc < 0){
    resetEncodeur();
    etatMachine = ChoixNiveau;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
  else if(enc > 0){
    resetEncodeur();
    etatMachine = ChoixCouleur;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
  }
  // Bouton de l'encodeur : la partie commence (etatmenu())
  if(appuiEnc){
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = Jeu;
    initJeu(); // prépare la partie (circuit, voiture, vies, temps)
  }
  // C : retour à l'écran de départ (etatmenu())
  if(appuiC){
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = Debut;
 }
}

//***************************************************************
// etatchoixNiveau affiche l'écran « NIVEAU ». L'encodeur revient au
// menu, son bouton entre dans la sélection du niveau et C revient au
// début.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatchoixNiveau(){
  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));
  matrix.setCursor(14, 12);
  matrix.setTextColor(matrix.Color333(255, 0, 0));
  matrix.print("NIVEAU");
  matrix.setCursor(1, 1);
  matrix.print("C");
  matrix.drawTriangle(56, 11, 56, 19, 62, 15, matrix.Color333(255, 0, 255));
  bouge_voiture_titre(25);   // sous le rectangle
 // Encodeur, bouton de l'encodeur ou C, à chaque loop() de l'état ChoixNiveau (etatchoixNiveau())
 if(lireEncodeur() > 0){ // lecture avec les interruptions bloquées
    resetEncodeur();
    etatMachine = Menu;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
 else if(appuiEnc){
    etatMachine = SelectionNiveau;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
 else if(appuiC){
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = Debut;
 }
}

//***************************************************************
// selectionNiveau affiche la sélection du niveau : le cercle jaune
// montre le niveau sélectionné. A confirme le choix, C revient en
// arrière sans le changer.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void selectionNiveau(){
  bouge_voiture_titre(15);   // appelée en premier : la ligne du milieu se redessine par-dessus la voiture
  matrix.drawLine(31, 0, 31, 31, matrix.Color333(0, 255, 255));
  matrix.setTextColor(matrix.Color333(0, 255, 0));
  matrix.setCursor(1, 1);
  matrix.print("C");
  matrix.setCursor(58, 24);
  matrix.print("A");
  matrix.setCursor(13, 6);
  matrix.setTextColor(matrix.Color333(255, 0, 255));
  matrix.print("1");
  matrix.setCursor(45, 6);
  matrix.print("2");
  Bouton_Niveau();
  // Cercle jaune sous le niveau sélectionné, à chaque loop() de l'état SelectionNiveau (selectionNiveau())
  if(valNiveau == 1){
    matrix.fillCircle(15, 22, 2, matrix.Color333(255, 255, 0));
    matrix.fillCircle(47, 22, 2, matrix.Color333(0, 0, 0));
  }
  else if(valNiveau == 2){
    matrix.fillCircle(15, 22, 2, matrix.Color333(0, 0, 0));
    matrix.fillCircle(47, 22, 2, matrix.Color333(255, 255, 0));
  }
  // appuiC (front) plutôt que l'état du bouton : C encore enfoncé dans ChoixNiveau
  // renverrait directement à Debut
  // C : retour sans changer le niveau (selectionNiveau())
  if(appuiC){
    etatMachine = ChoixNiveau;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
 // A : niveau confirmé (selectionNiveau())
 if(appuiA){
    choixDuNiveau = valNiveau;
    etatMachine = ChoixNiveau;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
}

//***************************************************************
// Bouton_Niveau change le niveau sélectionné avec les flèches droite
// et gauche (de 1 à 2).
// Appelée par : selectionNiveau() (Menu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Bouton_Niveau(){
  // Flèche droite ou gauche, niveau gardé entre 1 et 2 (Bouton_Niveau(), à chaque loop() de l'état SelectionNiveau)
  if(appuiDroite && valNiveau < 2){
    valNiveau++;
  }
  else if(appuiGauche && valNiveau > 1){
    valNiveau--;
  }
}

//***************************************************************
// etetchoixCouleur affiche l'écran « COULEUR ». L'encodeur revient au
// menu et son bouton entre dans la sélection de la couleur.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etetchoixCouleur(){
  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));
  matrix.setCursor(12, 12);
  matrix.setTextColor(matrix.Color333(255, 0, 0));
  matrix.print("COULEUR");
  matrix.setCursor(1, 1);
  matrix.print("C");
  matrix.drawTriangle(8, 11, 8, 19, 1, 15, matrix.Color333(255, 0, 255));
  bouge_voiture_titre(25);   // sous le rectangle
  // Encodeur tourné : retour au menu, à chaque loop() de l'état ChoixCouleur (etetchoixCouleur())
  if(lireEncodeur() < 0){
    resetEncodeur();
    etatMachine = Menu;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
  // Bouton de l'encodeur : sélection de la couleur (etetchoixCouleur())
  if(appuiEnc){
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = SelectionCouleur;
  }
}

//***************************************************************
// etatSelectionCouleur affiche les valeurs R, G et B actuelles et un
// cercle sous la couleur sélectionnée. A ouvre le réglage de cette
// couleur, C revient à l'écran « COULEUR ».
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatSelectionCouleur(){
  bouge_voiture_titre(21);   // appelée en premier : les lignes et le texte se redessinent par-dessus la voiture
  matrix.drawLine(21, 0, 21, 31, matrix.Color333(0, 255, 255));
  matrix.drawLine(42, 0, 42, 31, matrix.Color333(0, 255, 255));
  matrix.setTextColor(matrix.Color333(0, 255, 0));
  matrix.setCursor(1, 1);
  matrix.print("C");
  matrix.setCursor(58, 24);
  matrix.print("A");
  matrix.setCursor(8,6);
  matrix.setTextColor(matrix.Color333(255, 0, 0));
  matrix.print("R");
  matrix.setCursor(2, 14);
  matrix.print(CouleurR);
  matrix.setTextColor(matrix.Color333(0, 0, 255));
  matrix.setCursor(30, 6);
  matrix.print("G");
  matrix.setCursor(24, 14);
  matrix.print(CouleurG);
  matrix.setTextColor(matrix.Color333(0, 255, 0));
  matrix.setCursor(51, 6);
  matrix.print("B");
  matrix.setCursor(45, 14);
  matrix.print(CouleurB);
  Bouton_Couleur();
  // Cercle sous la couleur sélectionnée, à chaque loop() de l'état SelectionCouleur (etatSelectionCouleur())
  if(valCouleur == 1){
    matrix.fillCircle(10, 27, 2, matrix.Color333(255, 0, 0));
    matrix.fillCircle(32, 27, 2, matrix.Color333(0, 0, 0));
    matrix.fillCircle(53, 27, 2, matrix.Color333(0, 0, 0));
  }
  else if(valCouleur == 2){
    matrix.fillCircle(10, 27, 2, matrix.Color333(0, 0, 0));
    matrix.fillCircle(32, 27, 2, matrix.Color333(0, 0, 255));
    matrix.fillCircle(53, 27, 2, matrix.Color333(0, 0, 0));
  }
  else if(valCouleur == 3){
    matrix.fillCircle(10, 27, 2, matrix.Color333(0, 0, 0));
    matrix.fillCircle(32, 27, 2, matrix.Color333(0, 0, 0));
    matrix.fillCircle(53, 27, 2, matrix.Color333(0, 255, 0));
  }
  // C : retour à l'écran COULEUR (etatSelectionCouleur())
  if(appuiC){
    etatMachine = ChoixCouleur;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
 // A : réglage de la couleur sélectionnée (etatSelectionCouleur())
 if(appuiA){
    SelecteurDeCouleur = valCouleur;
    ancienPot = -1; // force l'affichage de la valeur du potentiomètre dans l'écran suivant
    etatMachine = GestionCouleur;
    matrix.fillScreen(matrix.Color333(0, 0, 0));
 }
}

//***************************************************************
// Bouton_Couleur choisit la couleur à régler avec les flèches droite
// et gauche (1 = R, 2 = G, 3 = B). Les fronts remplacent delay(80)
// (delay bloque tout, cours 9 de Micro 1). valCouleur reste entre 1
// et 3 : à 0, aucune couleur ne serait sélectionnée et le menu
// resterait sur un écran noir.
// Appelée par : etatSelectionCouleur() (Menu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void Bouton_Couleur(){
  // Flèche droite ou gauche, couleur gardée entre 1 et 3 (Bouton_Couleur(), à chaque loop() de l'état SelectionCouleur)
  if(appuiDroite && valCouleur < 3){
    valCouleur++;
  }
  else if(appuiGauche && valCouleur > 1){
    valCouleur--;
  }
}

//***************************************************************
// EtatGestionCouleur choisit la couleur à régler (teinte) selon la
// couleur confirmée dans la sélection.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void EtatGestionCouleur(){
  // Couleur à régler selon la sélection, à chaque loop() de l'état GestionCouleur (EtatGestionCouleur())
  if(SelecteurDeCouleur == 1){
    teinte = ROUGE;
  }
  if(SelecteurDeCouleur == 2){
    teinte = VERT;
  }
  if(SelecteurDeCouleur == 3){
    teinte = BLEU;
  }
}

//***************************************************************
// EtatRouge règle le rouge avec EtatCouleur() et range la valeur
// retournée dans CouleurR.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void EtatRouge(){
  CouleurR = EtatCouleur("-ROUGE-", matrix.Color333(255, 0, 0), CouleurR);
}

//***************************************************************
// EtatVert règle le vert avec EtatCouleur() et range la valeur
// retournée dans CouleurG. La librairie inverse le vert et le bleu
// (cours 4 de Micro 2) : d'où Color333(0, 0, 255) pour le vert.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void EtatVert(){
  CouleurG = EtatCouleur("-VERT-", matrix.Color333(0, 0, 255), CouleurG);
}

//***************************************************************
// EtatBleu règle le bleu avec EtatCouleur() et range la valeur
// retournée dans CouleurB.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void EtatBleu(){
  CouleurB = EtatCouleur("-BLEU-", matrix.Color333(0, 255, 0), CouleurB);
}

//***************************************************************
// EtatCouleur règle une couleur avec le potentiomètre (0 à 255) : une
// seule fonction avec des paramètres au lieu de 3 fonctions
// identiques (cours 2 de Micro 2). A enregistre la valeur et revient
// à la sélection de la couleur.
// Appelée par : EtatRouge() (Menu.cpp), EtatVert() (Menu.cpp),
//               EtatBleu() (Menu.cpp)
// Paramètres: nom = texte affiché en haut (String, cours 2 de Micro 2)
//             couleurTexte = couleur du texte
//             couleur = valeur actuelle de la couleur
// Retour: la nouvelle valeur si A est appuyé, sinon la même valeur
//***************************************************************
int EtatCouleur(String nom, unsigned int couleurTexte, int couleur){
  bouge_voiture_titre(10);   // entre le nom et la valeur du potentiomètre
  matrix.setCursor(1, 1);
  matrix.setTextColor(couleurTexte);
  matrix.print(nom);
  matrix.setCursor(58, 24);
  matrix.print("A");
  lirePotentiometre();
  // A : valeur enregistrée et retour à la sélection, à chaque loop() pendant le réglage (EtatCouleur())
  if(appuiA){
    couleur = ancienPot;           // nouvelle valeur retournée
    matrix.fillScreen(matrix.Color333(0, 0, 0));
    etatMachine = SelectionCouleur;
    teinte = NOTHING;
  }
  return couleur;
}

//***************************************************************
// lirePotentiometre lit le potentiomètre sur A6, ramène la valeur de
// 0 à 255 et l'affiche au centre de la matrice quand elle change de
// plus de 1 (filtre le bruit de l'ADC). La valeur est gardée dans
// ancienPot.
// Appelée par : EtatCouleur() (Menu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void lirePotentiometre()
{
  int valeurPotentiometre = analogRead(PIN_POTENTIOMETRE); // valeur de 0 à 1023
  valeurPotentiometre = valeurPotentiometre >> 2;          // ramenée de 0 à 255
  // Nouvelle valeur (ou affichage forcé) : affichage au centre (lirePotentiometre(), à chaque loop() pendant le réglage)
  if (ancienPot < 0 || abs(valeurPotentiometre - ancienPot) > 1)
  {
    afficheValeur(25, 15, valeurPotentiometre); // au centre
    ancienPot = valeurPotentiometre;
  }
}

//***************************************************************
// afficheValeur affiche une valeur numérique (0 à 255) à une position
// donnée. Seule la zone du texte (4 caractères de 6 pixels = 24 x 8
// pixels) est effacée, pour éviter le clignotement.
// Appelée par : lirePotentiometre() (Menu.cpp)
// Paramètres: x, y = position du texte, valeur = nombre à afficher
// Retour: aucun
//***************************************************************
void afficheValeur(int x, int y, int valeur)
{
  matrix.fillRect(x, y, 24, 8, matrix.Color333(0, 0, 0)); // efface l'ancienne valeur
  matrix.setTextSize(1);
  matrix.setTextColor(matrix.Color333(255, 255, 255));
  matrix.setCursor(x, y);
  matrix.print(valeur);
}
