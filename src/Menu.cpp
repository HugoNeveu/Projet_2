//**********************************************************

// Menu.cpp : les écrans de mon menu (machine à états, cours 6 de Micro 2)

// Debut -> Menu -> (ChoixNiveau / SelectionNiveau) ou (ChoixCouleur / SelectionCouleur)

// Avec l'encodeur, je change d'écran. Son bouton entre dans l'écran et C revient en arrière.

// Modif: (5 décembre): nouveau fichier, ces fonctions étaient avant dans main.cpp

//**********************************************************

#include <Arduino.h>

#include <MOMO_RGB_Matrix.h>

#include <Menu.h>

#include <Boutons.h>

#include <Jeu.h>
#include <Triche.h>

extern MOMO_RGB_Matrix matrix;

int ancienPot = -1;

//variable pour les parametres de couleur

int valCouleur = 1;

int SelecteurDeCouleur = 1;

int CouleurR = 255, CouleurG = 255, CouleurB = 255;

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (bouge_joueur_titre)

// Ma voiture traverse l'écran de gauche à droite, puis recommence à gauche.

// Dans MOMO_SPACE, le vaisseau bougeait à chaque loop() ; ici j'utilise millis()

// pour garder une vitesse fixe (cours 9 de Micro 1).

// Modif: (5 décembre): je m'en sers aussi dans le menu « JOUER » : la hauteur est maintenant un paramètre

// Modif: (5 décembre): je m'en sers aussi dans les écrans NIVEAU et COULEUR (même fonction, autre hauteur)

// Paramètres: y = hauteur de la voiture (13 sur l'écran titre, 25 dans le menu, NIVEAU et COULEUR,

//             15 dans la sélection du niveau, 21 dans la sélection de la couleur, 10 dans le réglage R, G, B)

// Retour: aucun

//***************************************************************

void bouge_voiture_titre(int y){

  static unsigned long dernierMouvement = 0;    // static : garde sa valeur entre les appels (cours 1 de Micro 2)

  static int x = -LARGEUR_VOITURE_EO;           // la voiture arrive de l'extérieur de l'écran

  if(millis() - dernierMouvement >= 60){

    dernierMouvement = millis();

    voiture.effacer();

    x++;

    if(x > LARGEUR_CIRCUIT){                    // sortie à droite : je recommence à gauche

      x = -LARGEUR_VOITURE_EO;

    }

    voiture.placerDepart(x, y);                 // Modif: (5 décembre): la hauteur vient du paramètre

  }

}

// Mon écran de départ avec le titre « Kart Game ». J'appuie sur A pour aller au menu.

void etatdebut(){

  matrix.setCursor(5, 2);

  matrix.setTextColor(matrix.Color333(255, 0, 255));

  matrix.print("Kart Game");

  matrix.drawLine(4, 10, 58, 10, matrix.Color333(0, 255, 255));

  matrix.setCursor(30, 20);

  matrix.setTextColor(matrix.Color333(255, 0, 0));

  matrix.print("A");

  matrix.drawCircle(32, 23, 5, matrix.Color333(0, 255, 255));

  bouge_voiture_titre(13);   // Modif: (5 décembre): pris du jeu MOMO_SPACE : animation de l'écran titre (y = 13 : entre la ligne et le cercle du A)

  if(appuiA){ // Modif: (5 décembre): j'utilise le front du bouton : un appui = une action

    matrix.fillScreen(matrix.Color333(0, 0, 0));

    etatMachine = Menu;

  }

}

int valNiveau = 1;

int choixDuNiveau = 1;

// Avec les flèches droite/gauche, je change le niveau sélectionné (de 1 à 2)

void Bouton_Niveau(){

  if(appuiDroite && valNiveau < 2){   // Modif: (5 décembre): 2 niveaux seulement (j'ai enlevé le niveau 3)

    valNiveau++;

  }

  else if(appuiGauche && valNiveau > 1){ // le niveau ne descend pas sous 1

    valNiveau--;

  }

}

// Mon écran de sélection du niveau : le cercle jaune montre le niveau choisi.

// A confirme mon choix, C revient en arrière sans le changer.

void selectionNiveau(){

  bouge_voiture_titre(15);   // Modif: (5 décembre): l'animation de l'accueil aussi ici, entre les chiffres et les cercles

                             // (je l'appelle en premier : la ligne du milieu se redessine par-dessus la voiture)

  // Modif: (5 décembre): 2 colonnes au lieu de 3 (j'ai enlevé le niveau 3) : une seule ligne au milieu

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

  if(valNiveau == 1){

    matrix.fillCircle(15, 22, 2, matrix.Color333(255, 255, 0));

    matrix.fillCircle(47, 22, 2, matrix.Color333(0, 0, 0));

  }

  else if(valNiveau == 2){

    matrix.fillCircle(15, 22, 2, matrix.Color333(0, 0, 0));

    matrix.fillCircle(47, 22, 2, matrix.Color333(255, 255, 0));

  }

  // Modif: (5 décembre): J'utilise appuiC (le front) et pas l'état du bouton : sinon, C encore enfoncé dans ChoixNiveau

  // me renverrait directement à Debut (je sauterais un écran).

  if(appuiC){

    etatMachine = ChoixNiveau;

    matrix.fillScreen(matrix.Color333(0, 0, 0));

 }

 if(appuiA){

    choixDuNiveau = valNiveau;

    etatMachine = ChoixNiveau;

    matrix.fillScreen(matrix.Color333(0, 0, 0));

 }

}

// Mon écran « NIVEAU » : l'encodeur revient au menu, son bouton entre dans la sélection, C revient au début

void etatchoixNiveau(){

  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));

  matrix.setCursor(14, 12);

  matrix.setTextColor(matrix.Color333(255, 0, 0));

  matrix.print("NIVEAU");

  matrix.setCursor(1, 1);

  matrix.print("C");

  matrix.drawTriangle(56, 11, 56, 19, 62, 15, matrix.Color333(255, 0, 255));

  bouge_voiture_titre(25);   // Modif: (5 décembre): l'animation de l'accueil aussi dans l'écran NIVEAU, sous le rectangle

 if(lireEncodeur() > 0){ // Modif: (5 décembre): je lis l'encodeur avec lireEncodeur() (interruptions bloquées pendant la lecture)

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

// Affiche une valeur numérique (0 à 255) à une position donnée, précédée d'une lettre.

// J'efface seulement la zone du texte (4 caractères de 6 px = 24 px x 8 px) pour éviter le clignotement.

void afficheValeur(int x, int y, int valeur)

{

  matrix.fillRect(x, y, 24, 8, matrix.Color333(0, 0, 0)); // efface l'ancienne valeur

  matrix.setTextSize(1);

  matrix.setTextColor(matrix.Color333(255, 255, 255));

  matrix.setCursor(x, y);

  matrix.print(valeur);

}

// Fonction pour potentiometre avec entree analogique A6, sa valeur de 0 a 255, cette valeur est affichee en chiffre

// en haut a gauche de la matrice.

void lirePotentiometre()

{

  int valeurPotentiometre = analogRead(PIN_POTENTIOMETRE); // Lire la valeur du potentiomètre (0 à 1023)

  valeurPotentiometre = valeurPotentiometre >> 2;          // Ramener sur 0 à 255

  // Réafficher seulement si la valeur a changé de plus de 1 (filtre le bruit de l'ADC)

  if (ancienPot < 0 || abs(valeurPotentiometre - ancienPot) > 1)

  {

    afficheValeur(25, 15, valeurPotentiometre); // Au centre

    ancienPot = valeurPotentiometre;

  }

}

//***************************************************************

// Modif: (5 décembre): EtatRouge(), EtatVert() et EtatBleu() faisaient la même chose :

// je les ai remplacées par une seule fonction avec des paramètres (cours 2 de Micro 2 : quand on répète

// du code, c'est le signe qu'il faut une fonction).

// Je règle une couleur avec le potentiomètre (0 à 255). A enregistre la valeur et revient à la sélection.

// Paramètres: nom = texte affiché en haut (String, cours 2 de Micro 2), couleurTexte = couleur du texte,

//             couleur = la valeur actuelle de la couleur

// Retour: la nouvelle valeur si j'appuie sur A, sinon la même valeur

// Modif: (5 décembre): sans pointeur : je retourne la valeur et EtatRouge() la range dans CouleurR

//***************************************************************

int EtatCouleur(String nom, unsigned int couleurTexte, int couleur){

  bouge_voiture_titre(10);   // Modif: (5 décembre): l'animation de l'accueil aussi ici, entre le nom et la valeur du potentiomètre

  matrix.setCursor(1, 1);

  matrix.setTextColor(couleurTexte);

  matrix.print(nom);

  matrix.setCursor(58, 24);

  matrix.print("A");

  lirePotentiometre();

  if(appuiA){

    couleur = ancienPot;           // Modif: (5 décembre): la nouvelle valeur, que je retourne

    matrix.fillScreen(matrix.Color333(0, 0, 0));

    etatMachine = SelectionCouleur;

    teinte = NOTHING;

  }

  return couleur;

}

// Modif: (5 décembre): je règle le rouge, le vert ou le bleu avec la même fonction

// (la librairie inverse le vert et le bleu, cours 4 de Micro 2 : d'où Color333(0, 0, 255) pour le vert)

void EtatRouge(){

  CouleurR = EtatCouleur("-ROUGE-", matrix.Color333(255, 0, 0), CouleurR);   // Modif: (5 décembre): je range la valeur retournée

}

void EtatVert(){

  CouleurG = EtatCouleur("-VERT-", matrix.Color333(0, 0, 255), CouleurG);

}

void EtatBleu(){

  CouleurB = EtatCouleur("-BLEU-", matrix.Color333(0, 255, 0), CouleurB);

}

//Fonction qui vas attribuer les couleur choisi a la voiture

void EtatGestionCouleur(){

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

// Avec les flèches droite/gauche, je choisis la couleur à régler (1 = R, 2 = G, 3 = B)

void Bouton_Couleur(){

  // Modif: (5 décembre): J'utilise les fronts au lieu de delay(80) (delay bloque tout, cours 9 de Micro 1), et valCouleur ne descend pas sous 1

  // (à 0, aucune couleur ne serait sélectionnée et mon menu resterait bloqué sur un écran noir).

  if(appuiDroite && valCouleur < 3){

    valCouleur++;

  }

  else if(appuiGauche && valCouleur > 1){

    valCouleur--;

  }

}

//Fonction qui affiche le menu sélection de la couleur et ses paramètre

void etatSelectionCouleur(){

  bouge_voiture_titre(21);   // Modif: (5 décembre): l'animation de l'accueil aussi ici, entre les valeurs et les cercles

                             // (je l'appelle en premier : les lignes et le texte se redessinent par-dessus la voiture)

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

  if(appuiC){

    etatMachine = ChoixCouleur;

    matrix.fillScreen(matrix.Color333(0, 0, 0));

 }

 if(appuiA){

    SelecteurDeCouleur = valCouleur;

    ancienPot = -1; // Modif: (5 décembre): je force l'affichage de la valeur du potentiomètre dans le prochain écran

    etatMachine = GestionCouleur;

    matrix.fillScreen(matrix.Color333(0, 0, 0));

 }

}

//Fonction qui affiche le bouton pour accèder au menu des couleur

void etetchoixCouleur(){

  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));

  matrix.setCursor(12, 12);

  matrix.setTextColor(matrix.Color333(255, 0, 0));

  matrix.print("COULEUR");

  matrix.setCursor(1, 1);

  matrix.print("C");

  matrix.drawTriangle(8, 11, 8, 19, 1, 15, matrix.Color333(255, 0, 255));

  bouge_voiture_titre(25);   // Modif: (5 décembre): l'animation de l'accueil aussi dans l'écran COULEUR, sous le rectangle

  if(lireEncodeur() < 0){

    resetEncodeur();

    etatMachine = Menu;

    matrix.fillScreen(matrix.Color333(0, 0, 0));

 }

  if(appuiEnc){

    matrix.fillScreen(matrix.Color333(0, 0, 0));

    etatMachine = SelectionCouleur;

  }

}

// Mon menu principal « JOUER » : l'encodeur va vers NIVEAU ou COULEUR, son bouton lance la partie, C revient au début

void etatmenu(){

  matrix.drawRect(10, 11, 45, 9, matrix.Color333(0, 255, 255));

  matrix.setCursor(12, 12);

  matrix.setTextColor(matrix.Color333(255, 0, 0));

  matrix.setCursor(18, 12);

  matrix.setTextColor(matrix.Color333(255, 0, 0));

  matrix.print("JOUER");

  matrix.setCursor(1, 1);

  matrix.print("C");

  matrix.drawTriangle(56, 11, 56, 19, 62, 15, matrix.Color333(255, 0, 255));

  matrix.drawTriangle(8, 11, 8, 19, 1, 15, matrix.Color333(255, 0, 255));

  bouge_voiture_titre(25);   // Modif: (5 décembre): l'animation de l'accueil aussi dans le menu, sous le rectangle « JOUER »

                             // (avant les boutons : sinon elle replacerait la voiture sur l'écran de jeu)

  long enc = lireEncodeur();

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

  if(appuiEnc){

    matrix.fillScreen(matrix.Color333(0, 0, 0));

    etatMachine = Jeu;

    initJeu(); // Modif: (5 décembre): je prépare la partie (circuit, voiture, vies, timer)

  }

  if(appuiC){

    matrix.fillScreen(matrix.Color333(0, 0, 0));

    etatMachine = Debut;

 }
 
}
 