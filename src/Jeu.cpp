//**********************************************************

// Jeu.cpp : ma partie

// J'y gère le circuit, la voiture, l'obstacle (rouge, -1 vie), le jeton (jaune, +1 coin),

// le HUD (temps, coins, vies, tours) et la fin de partie (GAGNE / PERDU).

// Modif: (5 décembre): nouveau fichier, ces fonctions étaient avant dans main.cpp

//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>

#include <Jeu.h>

#include <Etats.h>

#include <Boutons.h>

#include <Menu.h>

#include <bits_manip.h> // Modif: (5 décembre): setBit / clearBit pour les DEL RGB

#include <EEPROM.h> // Modif: (5 décembre): pris du jeu MOMO_SPACE : librairie pour garder le record même sans courant

extern MOMO_RGB_Matrix matrix;

// Variable et objet pour le circuit

int CircuitX = 0;

int CircuitY = 0;

Circuit carte;

// Variable et objet pour les obstacle

int tiObstacleX[NB_OBSTACLES]; // Modif: (5 décembre): un tableau de positions (notation du cours 2 de Micro 2) pour plusieurs obstacles

int tiObstacleY[NB_OBSTACLES];

bool tbObstacleActif[NB_OBSTACLES]; // Modif: (5 décembre): comme ennemy[].actif de MOMO_SPACE : vrai = l'obstacle est sur la piste

Obstacle cube;

// Modif: (5 décembre): Variable et objet pour le jeton (coin), comme pour mon obstacle

int tiJetonX[NB_JETONS]; // Modif: (5 décembre): un tableau de positions pour plusieurs jetons

int tiJetonY[NB_JETONS];

bool tbJetonActif[NB_JETONS]; // Modif: (5 décembre): vrai = le jeton est sur la piste

Jeton piece;

Voiture voiture;

// Modif: (5 décembre): Variables de ma partie

int vies = VIES_NIVEAU_1; // mes vies restantes (à 0, j'ai perdu)

int coins = 0; // mes coins ramassés (à NB_COINS_GAGNER, j'ai gagné)

int tours = 0; // mes tours complétés

bool checkpoint = false; // vrai quand je suis passé par la moitié du circuit

unsigned long tempsDepart = 0; // millis() au début de la partie

unsigned long derniereSeconde = 0; // pour mettre le timer à jour une fois par seconde

unsigned long tempsInvincible = 0; // millis() du dernier obstacle touché

unsigned long tempsFinPartie = 0; // millis() quand la partie se termine

// Modif: (5 décembre): décompte du départ

unsigned long tempsIntro = 0; // millis() au début du décompte 3-2-1

bool introFinie = false; // vrai quand le décompte est fini et que la course commence

void afficheHUD(); // prototype : j'utilise afficheHUD() dans initJeu() avant de l'écrire (cours 2 de Micro 2)

void afficheViesDEL(int nbVies); // Modif: (5 décembre): prototype (utilisée dans initJeu())

void afficheDecompteDEL(int chiffre); // Modif: (5 décembre): prototype (utilisée dans afficheDecompte())

// Je prépare une partie : niveau, vies, coins, tours, timer, couleur et départ de la voiture

void initJeu()
{

  randomSeed(micros()); // Modif: (5 décembre): micros() (cours 10 de Micro 2) change selon le moment où j'appuie : mes obstacles sont différents à chaque partie (randomSeed, cours 2 de Micro 2)

  carte.setNiveau(choixDuNiveau);

  carte.setEtatLigne(LIGNE_DEPART); // Modif: (5 décembre): ligne de départ blanche solide (avant de dessiner le circuit)

  carte.afficheCircuit(CircuitX, CircuitY); // Modif: (5 décembre): je dessine les murs UNE seule fois ici (plus à chaque loop())

  // Modif: (5 décembre): Je remets la partie à zéro

  if (choixDuNiveau == 1)
    vies = VIES_NIVEAU_1;

  else
    vies = VIES_NIVEAU_2;

  coins = 0;

  tours = 0;

  checkpoint = false;

  tempsDepart = millis();

  derniereSeconde = 0;

  tempsInvincible = 0;

  tempsIntro = millis(); // Modif: (5 décembre): le décompte 3-2-1 commence

  introFinie = false;

  // Modif: (5 décembre): je place tous les obstacles et les jetons hors de l'écran (boucle for, cours 2 de Micro 2)

  for (int k = 0; k < NB_OBSTACLES; k++)
  {

    tiObstacleX[k] = -10;

    tiObstacleY[k] = -10;

    tbObstacleActif[k] = false; // Modif: (5 décembre): tous inactifs au départ (comme resetGame() de MOMO_SPACE)
  }

  for (int k = 0; k < NB_JETONS; k++)
  {

    tiJetonX[k] = -10;

    tiJetonY[k] = -10;

    tbJetonActif[k] = false;
  }

  // Modif: (5 décembre): J'applique la couleur choisie dans le menu avec les Set de ma classe Voiture (cours 7 de Micro 2)

  voiture.setCouleurR(CouleurR);

  voiture.setCouleurG(CouleurG);

  voiture.setCouleurB(CouleurB);

  // Modif: (5 décembre): chaque niveau a sa position de départ

  if (choixDuNiveau == 2)
  {

    voiture.placerDepart(POSITION_INIT_X_NIV2, POSITION_INIT_Y_NIV2);

    voiture.changerDirection(DIR_HAUT); // au niveau 2, je pars vers le haut dans le couloir de gauche
  }

  else
  {

    voiture.placerDepart(POSITION_INIT_X, POSITION_INIT_Y);

    voiture.changerDirection(DIR_GAUCHE); // Modif: (5 décembre): au niveau 1 (sens horaire), je pars vers la gauche :

    // ma voiture est tournée l'avant à gauche dès le départ (0#0# / #### / 0#0#)
  }

  afficheHUD(); // Modif: (5 décembre): j'affiche le HUD au départ

  afficheDecompteDEL(0); // Modif: (5 décembre): DEL éteintes : le décompte va les allumer (3, 2, 1)
}

// Test du déplacement de la voiture (à appeler dans etatJeu()).

// Les flèches changent la direction et la voiture avance toute seule avec millis(), à vitesse fixe.

// Le moniteur série (9600 bauds) affiche :

//   - la nouvelle direction : HAUT, BAS, GAUCHE ou DROITE

//   - chaque nouvelle position : X: 31 Y: 15

//   - BORD une seule fois quand la voiture arrive au bord de l'écran

void testDeplacementV()
{

  static bool auBord = false; // pour n'afficher BORD qu'une seule fois

  int ancienX = voiture.getPosX();

  int ancienY = voiture.getPosY();

  int ancienneDirection = voiture.getDirection();

  // Modif: (5 décembre): les flèches sont maintenant lues une seule fois, dans Voiture::orienter()

  // (appelée par deplacer()). Avant, elles étaient aussi lues ici avec les fronts.

  // La voiture avance (seulement quand le temps selon la vitesse est passé)

  voiture.deplacer();

  if (MESSAGES_SERIE && voiture.getDirection() != ancienneDirection)
  { // Modif: (5 décembre): le virage est maintenant fait dans deplacer()

    auBord = false;

    if (voiture.getDirection() == DIR_HAUT)
      Serial.println("HAUT");

    else if (voiture.getDirection() == DIR_BAS)
      Serial.println("BAS");

    else if (voiture.getDirection() == DIR_GAUCHE)
      Serial.println("GAUCHE");

    else if (voiture.getDirection() == DIR_DROITE)
      Serial.println("DROITE");
  }

  if (MESSAGES_SERIE && (voiture.getPosX() != ancienX || voiture.getPosY() != ancienY))
  {

    Serial.print("X: ");

    Serial.print(voiture.getPosX());

    Serial.print(" Y: ");

    Serial.println(voiture.getPosY());
  }

  // Bord de l'écran : la voiture est collée au bord dans sa direction

  bool bord = false;

  if (voiture.getDirection() == DIR_HAUT && voiture.getPosY() == 0)
    bord = true;

  if (voiture.getDirection() == DIR_BAS && voiture.getPosY() + HAUTEUR_VOITURE_NS == 32)
    bord = true;

  if (voiture.getDirection() == DIR_GAUCHE && voiture.getPosX() == 0)
    bord = true;

  if (voiture.getDirection() == DIR_DROITE && voiture.getPosX() + LARGEUR_VOITURE_EO == 64)
    bord = true;

  if (MESSAGES_SERIE && bord && !auBord)
  {

    Serial.println("BORD");
  }

  auBord = bord;
}

// Modif: (5 décembre): ======================= HUD, coins, vies, tours =======================

// Modif: (5 décembre): Vrai si le rectangle (x, y, largeur, hauteur) touche ma voiture (je compare les deux rectangles en X et en Y)

bool toucheVoiture(int x, int y, int largeur, int hauteur)
{

  int largeurV = LARGEUR_VOITURE_EO;

  int hauteurV = HAUTEUR_VOITURE_EO;

  if (voiture.getDirection() == DIR_HAUT || voiture.getDirection() == DIR_BAS)
  {

    largeurV = LARGEUR_VOITURE_NS;

    hauteurV = HAUTEUR_VOITURE_NS;
  }

  return x < voiture.getPosX() + largeurV && voiture.getPosX() < x + largeur &&

         y < voiture.getPosY() + hauteurV && voiture.getPosY() < y + hauteur;
}

// Modif: (5 décembre): vrai si deux rectangles se chevauchent (en X ET en Y)

bool chevauche(int ax, int ay, int al, int ah, int bx, int by, int bl, int bh)
{

  return ax < bx + bl && bx < ax + al && ay < by + bh && by < ay + ah;
}

//***************************************************************

// Modif: (5 décembre): inspiré de bouge_ennemies() (pris du jeu MOMO_SPACE) : là-bas, l'ennemi qui sort

// de l'écran par la gauche est désactivé. Ici, un objet est « dépassé » quand :

//   - il est juste DERRIÈRE ma voiture (moins de DISTANCE_DEPASSE pixels), selon ma direction

//   - il est sur le CÔTÉ à moins de ECART_DEPASSE pixels (même couloir de la piste)

//   - il n'y a pas de mur entre ma voiture et lui (sinon il est dans un autre couloir)

// Paramètres: x, y, largeur, hauteur = position et taille de l'objet

// Retour: vrai si l'objet est dépassé

//***************************************************************

bool estDepasse(int x, int y, int largeur, int hauteur)
{

  int dir = voiture.getDirection();

  if (dir == ARRET)
  {

    return false; // la voiture n'a pas encore bougé
  }

  int vx = voiture.getPosX();

  int vy = voiture.getPosY();

  int largeurV = LARGEUR_VOITURE_EO;

  int hauteurV = HAUTEUR_VOITURE_EO;

  if (dir == DIR_HAUT || dir == DIR_BAS)
  {

    largeurV = LARGEUR_VOITURE_NS;

    hauteurV = HAUTEUR_VOITURE_NS;
  }

  if (dir == DIR_DROITE || dir == DIR_GAUCHE)
  {

    // Derrière : à gauche de ma voiture si je vais à droite, à droite si je vais à gauche

    int distance;

    if (dir == DIR_DROITE)
      distance = vx - (x + largeur);

    else
      distance = x - (vx + largeurV);

    if (distance < 0 || distance >= DISTANCE_DEPASSE)
    {

      return false;
    }

    // Écart sur le côté (en Y) entre l'objet et ma voiture

    int ecart = y - (vy + hauteurV);

    if (vy - (y + hauteur) > ecart)
      ecart = vy - (y + hauteur);

    if (ecart > ECART_DEPASSE)
    {

      return false;
    }

    // Pas de mur entre nous : je regarde la colonne de l'objet, du milieu de ma voiture jusqu'à l'objet

    int debut = vy + hauteurV / 2;

    int fin = y;

    if (debut > fin)
    {
      int temp = debut;
      debut = fin;
      fin = temp;
    }

    for (int r = debut; r <= fin; r++)
    {

      if (carte.estMur(x, r))
        return false;
    }
  }

  else
  {

    // Derrière : en haut de ma voiture si je descends, en bas si je monte

    int distance;

    if (dir == DIR_BAS)
      distance = vy - (y + hauteur);

    else
      distance = y - (vy + hauteurV);

    if (distance < 0 || distance >= DISTANCE_DEPASSE)
    {

      return false;
    }

    // Écart sur le côté (en X)

    int ecart = x - (vx + largeurV);

    if (vx - (x + largeur) > ecart)
      ecart = vx - (x + largeur);

    if (ecart > ECART_DEPASSE)
    {

      return false;
    }

    // Pas de mur entre nous : je regarde la ligne de l'objet

    int debut = vx + largeurV / 2;

    int fin = x;

    if (debut > fin)
    {
      int temp = debut;
      debut = fin;
      fin = temp;
    }

    for (int c = debut; c <= fin; c++)
    {

      if (carte.estMur(c, y))
        return false;
    }
  }

  return true;
}

// Modif: (5 décembre): vrai si un obstacle ou un jeton (largeur x hauteur) peut apparaître à (x, y) :

//   - aucun mur dessous NI autour : je garde 1 pixel d'espace avec toutes les bordures

//   - pas à moins de 3 pixels de ma voiture (sinon je ne pourrais pas l'éviter)

//   - pas collé sur un autre obstacle ou un autre jeton (1 pixel d'espace)

bool positionLibre(int x, int y, int largeur, int hauteur)
{ // Modif: (5 décembre): plus de référence : j'utilise mon circuit carte

  for (int i = -1; i <= hauteur; i++)
  { // de -1 à hauteur : l'objet + 1 pixel tout autour

    for (int j = -1; j <= largeur; j++)
    {

      if (carte.estMur(x + j, y + i))
      {

        return false;
      }
    }
  }

  if (toucheVoiture(x - 3, y - 3, largeur + 6, hauteur + 6))
  {

    return false;
  }

  if (estDepasse(x, y, largeur, hauteur))
  { // Modif: (5 décembre): pas juste derrière ma voiture (il disparaîtrait tout de suite)

    return false;
  }

  for (int k = 0; k < NB_OBSTACLES; k++)
  {

    if (chevauche(x - 1, y - 1, largeur + 2, hauteur + 2, tiObstacleX[k], tiObstacleY[k], LARGEUR_OBJ, HAUTEUR_OBJ))
    {

      return false;
    }
  }

  for (int k = 0; k < NB_JETONS; k++)
  {

    if (chevauche(x - 1, y - 1, largeur + 2, hauteur + 2, tiJetonX[k], tiJetonY[k], LARGEUR_JETON, HAUTEUR_JETON))
    {

      return false;
    }
  }

  return true;
}

// Modif: (5 décembre): j'affiche le temps sur la matrice, à la position du curseur :

//   moins d'une minute : seulement les secondes (0 à 59), sans « s »

//   une minute et plus : XmYY (ex. : 1m05, 12m59), les secondes toujours sur 2 chiffres

// minutes = secondes / 60 (division entière) et reste = secondes % 60 (modulo, cours 1 de Micro 2)

void afficheTemps(unsigned long secondes)
{

  if (secondes < 60)
  {

    matrix.print(secondes);
  }

  else
  {

    matrix.print(secondes / 60); // minutes

    matrix.print("m");

    if (secondes % 60 < 10)
    {

      matrix.print("0"); // 1m05 au lieu de 1m5
    }

    matrix.print(secondes % 60); // secondes restantes
  }
}

// Modif: (5 décembre): Mon HUD dans le rectangle du milieu du niveau 1 (intérieur de 42 x 10 pixels) :

//   en haut : temps en XmYs (blanc) à gauche, coins (jaune) à droite

//   en bas  : une barre rouge par vie (à gauche), une barre cyan par tour (à droite)

void afficheHUD()
{

  // Modif: (5 décembre): mon niveau 2 n'a pas de rectangle libre : je dessine sur la bordure du haut (y = 0).

  //   de x = 1 à 17 : je remets la couleur du mur, puis

  //   mes tours en cyan à partir de la gauche (1 pixel par tour, HUD2_TOURS_MAX au maximum)

  //   mes vies en rouge, collées à gauche du mur x = 18 (1 pixel par vie)

  if (choixDuNiveau == 2)
  {

    for (int x = HUD2_TOURS_X; x <= HUD2_VIES_X; x++)
    {

      // j'efface l'ancien HUD : couleur du mur si c'est un mur, sinon noir (y = 0 est vide de x = 1 à 10)

      if (carte.estMur(x, HUD2_Y))
      {

        matrix.drawPixel(x, HUD2_Y, matrix.Color888(MUR_R, MUR_B, MUR_G));
      }

      else
      {

        matrix.drawPixel(x, HUD2_Y, matrix.Color888(0, 0, 0));
      }
    }

    for (int t = 0; t < tours && t < HUD2_TOURS_MAX; t++)
    {

      matrix.drawPixel(HUD2_TOURS_X + t, HUD2_Y, matrix.Color888(0, 255, 255));
    }

    for (int v = 0; v < vies && v < VIES_NIVEAU_2; v++)
    { // Modif: (5 décembre): 3 vies au maximum dans la bande

      matrix.drawRect(HUD2_VIES_X + 1 + v * 3, HUD2_Y, 2, 1, matrix.Color888(255, 0, 0));
    }
  

    return;
  }

  unsigned long secondes = (millis() - tempsDepart) / 1000;

  if (secondes > 5999)
    secondes = 5999; // Modif: (5 décembre): 99m59 maximum (5 caractères = 30 pixels)

  matrix.fillRect(HUD_X, HUD_Y, HUD_L, HUD_H, matrix.Color888(0, 0, 0)); // j'efface l'intérieur avec fillRect (cours 4 de Micro 2), la bordure reste

  matrix.setTextSize(1); // taille 1 : un caractère fait 6 pixels de large et 7 de haut (cours 4 de Micro 2)

  // Modif: (5 décembre): mon timer en blanc (ex. : 45, puis 1m05)

  matrix.setCursor(HUD_X, HUD_Y + 1); // Modif: (5 décembre): 1 pixel d'espace entre le haut du timer et la bordure

  matrix.setTextColor(matrix.Color888(255, 255, 255));

  afficheTemps(secondes);

  // Mes coins en jaune, à droite (2 chiffres maximum)

  matrix.setCursor(HUD_X + 30, HUD_Y + 1); // Modif: (5 décembre): même ligne que le timer

  matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune : la librairie inverse le vert et le bleu (cours 4 de Micro 2)

  matrix.print(coins);

  // Mes vies : une barre rouge de 2 pixels par vie, en bas à gauche

  for (int v = 0; v < vies; v++)
  {
    matrix.fillRect(HUD_X + 1 + v * 3, HUD_Y + 9, 2, 1, matrix.Color888(255, 0, 0));
  }

  // Mes tours : une barre cyan de 2 pixels par tour, en bas à droite (de droite à gauche)

  for (int t = 0; t < tours && t < 8; t++)
  {
    matrix.fillRect(HUD_X + HUD_L - 3 - t * 3, HUD_Y + 9, 2, 1, matrix.Color888(0, 255, 255));
  }
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (ecrireHighScore)

// J'écris un nombre dans la mémoire EEPROM de l'Arduino.

// Rappel : un int fait 2 octets et chaque case EEPROM garde 1 octet,

// donc je sépare le int en deux (octet haut, puis octet bas).

// J'ai ajouté l'adresse en paramètre pour garder un record par niveau.

// Paramètres: adresse = première case EEPROM, score = le nombre à enregistrer

// Retour: aucun

//***************************************************************

void ecrireHighScore(int adresse, int score)
{

  EEPROM.write(adresse, highByte(score)); // octet haut dans la première case

  EEPROM.write(adresse + 1, lowByte(score)); // octet bas dans la case suivante
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (lireHighScore)

// Je relis un nombre de l'EEPROM en recomposant le int avec ses 2 octets

// (décalage << 8 du cours 3 de Micro 2). Une EEPROM jamais écrite contient 0xFF

// dans chaque case : dans ce cas, je retourne -1 pour dire « pas encore de record ».

// Paramètres: adresse = première case EEPROM

// Retour: le nombre lu (-1 si aucun record)

//***************************************************************

int lireHighScore(int adresse)
{

  if (EEPROM.read(adresse) == 0xFF && EEPROM.read(adresse + 1) == 0xFF)
  {

    return -1; // cases jamais écrites : aucun record
  }

  int highScore = EEPROM.read(adresse) << 8;

  highScore += EEPROM.read(adresse + 1);

  return highScore;
}

// Modif: (5 décembre): Fin de la partie : j'affiche GAGNE ou PERDU, mon temps et mes tours, puis je passe à l'état FinTour

void finirPartie(bool gagne)
{

  unsigned long secondes = (millis() - tempsDepart) / 1000;

  // Modif: (5 décembre): record comme le high score de MOMO_SPACE.

  // Le meilleur record = le moins de tours possible ; à égalité de tours, le temps le plus court.

  // Je l'enregistre seulement si j'ai gagné (20 coins avec au moins 1 vie).

  int adresse = ADRESSE_EEPROM_TEMPS + (choixDuNiveau - 1) * TAILLE_RECORD;

  int meilleursTours = lireHighScore(adresse);

  int meilleurTemps = lireHighScore(adresse + 2);

  bool nouveauRecord = false;

  int tempsPartie = secondes; // Modif: (5 décembre): mon temps dans un int, comme mes records (sans conversion (int))

  if (gagne)
  {

    if (meilleursTours < 0 || tours < meilleursTours || (tours == meilleursTours && tempsPartie < meilleurTemps))
    {

      ecrireHighScore(adresse, tours);

      ecrireHighScore(adresse + 2, tempsPartie);

      meilleursTours = tours;

      nouveauRecord = true;
    }
  }

  matrix.fillScreen(matrix.Color888(0, 0, 0));

  matrix.setTextSize(1);

  matrix.setCursor(2, 0); // Modif: (5 décembre): 4 lignes de 8 pixels (y = 0, 8, 16, 24) pour ajouter le record

  if (nouveauRecord)
  {

    matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune (la librairie inverse vert et bleu, cours 4 de Micro 2)

    matrix.print("RECORD!");
  }

  else if (gagne)
  {

    matrix.setTextColor(matrix.Color888(0, 0, 255)); // vert : Color888(rouge, bleu, vert) avec cette librairie (cours 4 de Micro 2)

    matrix.print("GAGNE!");
  }

  else
  {

    matrix.setTextColor(matrix.Color888(255, 0, 0));

    matrix.print("PERDU");
  }

  matrix.setTextColor(matrix.Color888(255, 255, 255));

  matrix.setCursor(2, 8);

  matrix.print("T:");

  afficheTemps(secondes); // Modif: (5 décembre): même format que le HUD

  matrix.setCursor(2, 16);

  matrix.print("Tours:");

  matrix.print(tours);

  // Modif: (5 décembre): comme le « Best » du gameOver de MOMO_SPACE : mon meilleur nombre de tours pour ce niveau

  matrix.setCursor(2, 24);

  matrix.setTextColor(matrix.Color888(0, 255, 255));

  matrix.print("Best:");

  if (meilleursTours >= 0)
  {

    matrix.print(meilleursTours);
  }

  else
  {

    matrix.print("-"); // pas encore de record pour ce niveau
  }

  if (gagne)
  { // Modif: (5 décembre): un if / else (textes dans la SRAM)

    Serial.print("GAGNE - temps: ");
  }

  else
  {

    Serial.print("PERDU - temps: ");
  }

  Serial.print(secondes / 60); // Modif: (5 décembre): XmYY sans « s » dans le moniteur série aussi

  Serial.print("m");

  if (secondes % 60 < 10)
    Serial.print("0");

  Serial.print(secondes % 60);

  Serial.print(", tours: ");

  Serial.println(tours);

  afficheViesDEL(0); // Modif: (5 décembre): j'éteins mes DEL RGB à la fin de la partie

  tempsFinPartie = millis();

  etatMachine = FinTour;
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (affiche_ennemies)

// J'affiche l'obstacle numéro num_obstacle du tableau.

// Paramètres: num_obstacle = numéro de l'obstacle à afficher

// Retour: aucun

//***************************************************************

void affiche_obstacles(int num_obstacle)
{

  cube.afficher_objet(tiObstacleX[num_obstacle], tiObstacleY[num_obstacle]);
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (efface_ennemies)

// J'efface l'obstacle numéro num_obstacle du tableau (en noir).

// Paramètres: num_obstacle = numéro de l'obstacle à effacer

// Retour: aucun

//***************************************************************

void efface_obstacles(int num_obstacle)
{

  cube.effacer_objet(tiObstacleX[num_obstacle], tiObstacleY[num_obstacle]);
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (affiche_ennemies), pour les jetons

// Paramètres: num_jeton = numéro du jeton à afficher

// Retour: aucun

//***************************************************************

void affiche_jetons(int num_jeton)
{

  piece.afficher_jeton(tiJetonX[num_jeton], tiJetonY[num_jeton]);
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (efface_ennemies), pour les jetons

// Paramètres: num_jeton = numéro du jeton à effacer

// Retour: aucun

//***************************************************************

void efface_jetons(int num_jeton)
{

  piece.effacer_jeton(tiJetonX[num_jeton], tiJetonY[num_jeton]);
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (gerer_ennemies)

// Je parcours le tableau des obstacles. Pour chaque obstacle :

//   s'il est actif : je l'affiche, puis s'il est dépassé il disparaît

//   (comme l'ennemi qui sort de l'écran par la gauche dans bouge_ennemies())

//   s'il est inactif : j'essaie d'en faire apparaître un (spawn_ennemies)

// Paramètres: aucun

// Retour: aucun

//***************************************************************

void gerer_obstacles()
{

  for (int i = 0; i < NB_OBSTACLES; i++)
  {

    if (tbObstacleActif[i] == true)
    {

      affiche_obstacles(i);

      if (estDepasse(tiObstacleX[i], tiObstacleY[i], LARGEUR_OBJ, HAUTEUR_OBJ))
      {

        efface_obstacles(i); // je l'ai dépassé : il disparaît

        tbObstacleActif[i] = false; // la case redevient libre

        tiObstacleX[i] = -10;

        tiObstacleY[i] = -10;
      }
    }

    else
    {

      if (cube.spawn_objet(tiObstacleX[i], tiObstacleY[i]))
      { // toutes les 2 s

        tiObstacleX[i] = cube.getNouveauX(); // Modif: (5 décembre): je lis la nouvelle position avec les Get (cours 7 de Micro 2)

        tiObstacleY[i] = cube.getNouveauY();

        tbObstacleActif[i] = true;
      }
    }
  }
}

//***************************************************************

// Modif: (5 décembre): pris du jeu MOMO_SPACE (gerer_ennemies), pour les jetons

// Même chose que gerer_obstacles() : un jeton dépassé est perdu, il disparaît.

// Paramètres: aucun

// Retour: aucun

//***************************************************************

void gerer_jetons()
{

  for (int i = 0; i < NB_JETONS; i++)
  {

    if (tbJetonActif[i] == true)
    {

      affiche_jetons(i);

      if (estDepasse(tiJetonX[i], tiJetonY[i], LARGEUR_JETON, HAUTEUR_JETON))
      {

        efface_jetons(i); // je l'ai dépassé sans le prendre : il disparaît

        tbJetonActif[i] = false;

        tiJetonX[i] = -10;

        tiJetonY[i] = -10;
      }
    }

    else
    {

      if (piece.spawn_jeton(tiJetonX[i], tiJetonY[i]))
      { // toutes les 5 s

        tiJetonX[i] = piece.getNouveauX(); // Modif: (5 décembre): je lis la nouvelle position avec les Get (cours 7 de Micro 2)

        tiJetonY[i] = piece.getNouveauY();

        tbJetonActif[i] = true;
      }
    }
  }
}

// Modif: (5 décembre): Je ramasse le coin si ma voiture touche le jeton

void verifierCoin()
{

  for (int k = 0; k < NB_JETONS; k++)
  { // Modif: (5 décembre): je vérifie chaque jeton du tableau

    if (tbJetonActif[k] == true && piece.touche_voiture(tiJetonX[k], tiJetonY[k]))
    { // Modif: (5 décembre): collision pixel par pixel (MOMO_SPACE)

      efface_jetons(k); // j'efface le jeton ramassé

      tbJetonActif[k] = false; // Modif: (5 décembre): la case redevient libre pour un nouveau jeton

      tiJetonX[k] = -10; // je l'envoie hors de l'écran jusqu'au prochain spawn

      tiJetonY[k] = -10;

      voiture.dessiner(); // je redessine ma voiture : effacer le jeton a pu effacer quelques pixels

      coins++;

      if (coins >= COINS_FIN_PROCHE)
      {

        carte.setEtatLigne(LIGNE_FIN); // Modif: (5 décembre): la fin approche : ligne blanche pointillée qui clignote
      }

      Serial.print("Coin ! ");

      Serial.println(coins);

      afficheHUD();

      if (coins >= NB_COINS_GAGNER)
      {

        finirPartie(true);

        return; // Modif: (5 décembre): partie gagnée, j'arrête la boucle
      }
    }
  }
}

// Modif: (5 décembre): Si je touche l'obstacle : -1 vie, puis TEMPS_INVINCIBLE ms où je ne peux pas en perdre une autre

void verifierObstacle()
{

  if (millis() - tempsInvincible < TEMPS_INVINCIBLE)
  {

    return;
  }

  for (int k = 0; k < NB_OBSTACLES; k++)
  { // Modif: (5 décembre): je vérifie chaque obstacle du tableau

    if (tbObstacleActif[k] == true && cube.touche_voiture(tiObstacleX[k], tiObstacleY[k]))
    { // Modif: (5 décembre): collision pixel par pixel (MOMO_SPACE)

      vies--;

      tempsInvincible = millis();

      efface_obstacles(k);

      tbObstacleActif[k] = false; // Modif: (5 décembre): la case redevient libre

      tiObstacleX[k] = -10; // je l'envoie hors de l'écran jusqu'au prochain spawn

      tiObstacleY[k] = -10;

      voiture.dessiner(); // je redessine ma voiture : effacer l'obstacle a pu effacer quelques pixels

      Serial.print("Obstacle ! Vies: ");

      Serial.println(vies);

      afficheHUD();

      // Modif: (5 décembre): les DEL sont mises à jour à chaque loop() dans etatJeu() (pour pouvoir clignoter)

      if (vies <= 0)
      {

        finirPartie(false); // je dois garder au moins 1 vie
      }

      return; // Modif: (5 décembre): une seule vie perdue à la fois (je suis invincible 1 s)
    }
  }
}

// Modif: (5 décembre): Un tour compte quand je passe la ligne d'arrivée APRÈS être passé par le checkpoint

// (sinon je pourrais faire des allers-retours sur la ligne).

//   Niveau 1 : checkpoint = piste du haut, ligne = x = 26 (Modif: (5 décembre): blanche au départ, puis jaune)

//   Niveau 2 : checkpoint = ligne du haut à droite, ligne = ligne blanche en bas à gauche

void verifierTour()
{

  bool surCheckpoint;

  bool surLigne;

  if (choixDuNiveau == 1)
  {

    surCheckpoint = toucheVoiture(10, 1, 44, 9);

    surLigne = toucheVoiture(26, 22, 1, 9);
  }

  else
  {

    surCheckpoint = toucheVoiture(54, 6, 9, 1);

    surLigne = toucheVoiture(1, 24, 8, 1);
  }

  // Modif: (5 décembre): j'ai franchi le départ quand ma voiture est au complet à gauche de la ligne (x = 26) :

  // la ligne blanche disparaît et la ligne jaune de tour apparaît

  if (choixDuNiveau == 1 && carte.getEtatLigne() == LIGNE_DEPART && !surLigne && voiture.getPosX() < 26)
  {

    carte.setEtatLigne(LIGNE_TOUR);
  }

  if (surCheckpoint)
  {

    checkpoint = true;
  }

  if (checkpoint && surLigne)
  {

    tours++;

    checkpoint = false;

    Serial.print("Tour ");

    Serial.println(tours);

    afficheHUD();
  }
}

// Modif: (5 décembre): Après TEMPS_FIN_TOUR ms sur l'écran de fin, je retourne au menu (avec millis(), sans delay())

void etatFinTour()
{

  if (millis() - tempsFinPartie >= TEMPS_FIN_TOUR)
  {

    changerEtat(Menu);
  }
}

//***************************************************************

// Modif: (5 décembre): décompte 3-2-1 avant le départ (TEMPS_INTRO ms).

// Au niveau 1, le chiffre s'affiche dans le HUD ; au niveau 2, au milieu de la piste.

// Quand c'est fini, je remets le timer à 0 et la course commence.

// Paramètres: aucun

// Retour: aucun

//***************************************************************

void afficheDecompte()
{

  static int ancienChiffre = -1; // static : garde sa valeur entre les appels (cours 1 de Micro 2)

  int decompteX = HUD_X + 18; // milieu du HUD (niveau 1)

  int decompteY = HUD_Y + 1;

  if (choixDuNiveau == 2)
  {

    decompteX = 30; // couloir libre du niveau 2 (entre les murs x = 27 et x = 36)

    decompteY = 12;
  }

  unsigned long ecoule = millis() - tempsIntro;

  if (ecoule >= TEMPS_INTRO)
  {

    matrix.fillRect(decompteX, decompteY, 6, 8, matrix.Color888(0, 0, 0)); // j'efface le dernier chiffre

    ancienChiffre = -1;

    introFinie = true;

    tempsDepart = millis(); // le timer part de 0 maintenant

    derniereSeconde = 0;

    afficheHUD();

    return;
  }

  int chiffre = (TEMPS_INTRO - ecoule) / 1000 + 1; // 3, puis 2, puis 1

  if (chiffre != ancienChiffre)
  {

    ancienChiffre = chiffre;

    afficheDecompteDEL(chiffre); // Modif: (5 décembre): les DEL suivent le chiffre : 3 DEL, puis 2, puis 1

    matrix.fillRect(decompteX, decompteY, 6, 8, matrix.Color888(0, 0, 0));

    matrix.setTextSize(1);

    matrix.setCursor(decompteX, decompteY);

    matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune (la librairie inverse vert et bleu, cours 4 de Micro 2)

    matrix.print(chiffre);
  }
}

//***************************************************************

// Modif: (5 décembre): j'allume une de mes 3 DEL RGB (registres PORTG et PORTL, cours 3 de Micro 2).

// Jaune = rouge + vert. Le bleu reste toujours éteint.

// J'utilise setBit / clearBit de bits_manip pour changer un seul bit sans toucher aux autres.

// Paramètres: numero = 1, 2 ou 3, rouge / vert = vrai pour allumer cette couleur

// Retour: aucun

//***************************************************************

void allumeDEL(int numero, bool rouge, bool vert)
{

  if (numero == 1)
  {

    if (rouge)
      PORTG = setBit(PORTG, DELR1);
    else
      PORTG = clearBit(PORTG, DELR1);

    if (vert)
      PORTG = setBit(PORTG, DELG1);
    else
      PORTG = clearBit(PORTG, DELG1);

    PORTG = clearBit(PORTG, DELB1);
  }

  else if (numero == 2)
  {

    if (rouge)
      PORTL = setBit(PORTL, DELR2);
    else
      PORTL = clearBit(PORTL, DELR2);

    if (vert)
      PORTL = setBit(PORTL, DELG2);
    else
      PORTL = clearBit(PORTL, DELG2);

    PORTL = clearBit(PORTL, DELB2);
  }

  else if (numero == 3)
  {

    if (rouge)
      PORTL = setBit(PORTL, DELR3);
    else
      PORTL = clearBit(PORTL, DELR3);

    if (vert)
      PORTL = setBit(PORTL, DELG3);
    else
      PORTL = clearBit(PORTL, DELG3);

    PORTL = clearBit(PORTL, DELB3);
  }
}

//***************************************************************

// Modif: (5 décembre): décompte sur les DEL, en même temps que le chiffre à l'écran :

// 3 -> 3 DEL rouges, 2 -> 2 DEL rouges, 1 -> 1 DEL rouge (comme des feux de départ).

// Avec 0, toutes les DEL sont éteintes.

// Paramètres: chiffre = 3, 2, 1 ou 0

// Retour: aucun

//***************************************************************

void afficheDecompteDEL(int chiffre)
{

  for (int d = 1; d <= 3; d++)
  {

    allumeDEL(d, d <= chiffre, false); // la DEL d est allumée si d <= chiffre
  }
}

//***************************************************************

// Modif: (5 décembre): mes 3 DEL RGB montrent mes vies. Je l'appelle à chaque loop() pour pouvoir clignoter.

//   5 vies : 3 DEL vertes     4 vies : 2 DEL vertes     3 vies : 1 DEL verte

//   2 vies : 3 DEL jaunes qui clignotent     1 vie : 3 DEL rouges qui clignotent

//   0 vie  : DEL éteintes

// Pour clignoter, j'utilise millis() au lieu de delay() (cours 9 de Micro 1) :

// (millis() / 250) % 2 change toutes les 250 ms, donc 250 ms allumé, 250 ms éteint.

// Paramètres: nbVies = nombre de vies à montrer

// Retour: aucun

//***************************************************************

void afficheViesDEL(int nbVies)
{

  bool allume = ((millis() / 250) % 2 == 0);

  for (int d = 1; d <= 3; d++)
  {

    if (nbVies >= 3)
    {

      allumeDEL(d, false, d <= nbVies - 2); // vert : 5 -> 3 DEL, 4 -> 2 DEL, 3 -> 1 DEL
    }

    else if (nbVies == 2)
    {

      allumeDEL(d, allume, allume); // jaune (rouge + vert) qui clignote
    }

    else if (nbVies == 1)
    {

      allumeDEL(d, allume, false); // rouge qui clignote
    }

    else
    {

      allumeDEL(d, false, false); // éteintes
    }
  }
}

//***************************************************************

// Modif: (5 décembre): mon tunnel du niveau 2 (tes fonctions, corrigées).

// En haut : je monte dans le couloir de droite et j'arrive à y < 2 : je ressors en bas du couloir de gauche.

// Je vérifie aussi ma direction : sinon, en ressortant à y = 28, le tunnel du bas me renverrait

// tout de suite en haut (aller-retour sans fin).

// J'utilise teleporter() au lieu de placerDepart() : ma voiture garde sa direction et continue de rouler.

// Paramètres: aucun

// Retour: aucun

//***************************************************************

void boucle_circuit_2_H()
{

  if (voiture.getDirection() == DIR_HAUT && voiture.getPosY() < TUNNEL_HAUT_Y && voiture.getPosX() > TUNNEL_DECALAGE)
  {

    voiture.teleporter(voiture.getPosX() - TUNNEL_DECALAGE, SORTIE_BAS_Y);
  }
}

// En bas : je descends dans le couloir de gauche et j'arrive à y > 27 : je ressors en haut du couloir de droite

void boucle_circuit_2_B()
{

  if (voiture.getDirection() == DIR_BAS && voiture.getPosY() > TUNNEL_BAS_Y && voiture.getPosX() < 10)
  {

    voiture.teleporter(voiture.getPosX() + TUNNEL_DECALAGE, SORTIE_HAUT_Y);
  }
}

// Mon état Jeu, appelé à chaque loop() :

// je déplace la voiture, je redessine le circuit, l'obstacle et le jeton,

// je vérifie les collisions et les tours, puis je mets le timer à jour chaque seconde.

// Avec B, j'abandonne la course et je reviens au menu.

void etatJeu()

{

  // Modif: (5 décembre): décompte 3-2-1 avant le départ : la voiture ne bouge pas encore

  if (!introFinie)
  {

    afficheDecompte();

    return;
  }

  afficheViesDEL(vies); // Modif: (5 décembre): à chaque loop() : les DEL peuvent clignoter

  testDeplacementV(); // lit les flèches et déplace la voiture (avec messages série)

  // (je fais setNiveau une seule fois, dans initJeu())

  carte.afficheLignes(); // Modif: (5 décembre): seulement les lignes de départ/arrivée (les murs sont déjà dessinés)

  voiture.dessiner(); // Modif: (5 décembre): je redessine ma voiture par-dessus la ligne (sinon les espaces noirs de la ligne l'effaceraient)

  // Modif: (5 décembre): comme gerer_ennemies() de MOMO_SPACE : j'affiche les objets actifs,

  // ceux que j'ai dépassés disparaissent, et les cases libres reçoivent un nouvel objet

  gerer_obstacles();

  gerer_jetons();

  if (choixDuNiveau == 2)
  { // Modif: (5 décembre): le tunnel du niveau 2

    boucle_circuit_2_H();

    boucle_circuit_2_B();
  }

  // Modif: (5 décembre): Mes règles du jeu

  verifierCoin();

  if (etatMachine == Jeu)
    verifierObstacle();

  if (etatMachine == Jeu)
    verifierTour();

  if (etatMachine != Jeu)
  {

    return; // ma partie est finie (gagnée ou perdue)
  }

  // Modif: (5 décembre): Mon timer : je mets le HUD à jour une fois par seconde

  unsigned long secondes = (millis() - tempsDepart) / 1000;

  if (secondes != derniereSeconde)
  {

    derniereSeconde = secondes;

    afficheHUD();
  }

  // Modif: (5 décembre): j'abandonne avec le bouton de l'encodeur. Avant, c'était B, mais tenir B sert à

  // freiner : je me retrouvais au menu chaque fois que je freinais.

  if (appuiEnc)
  {

    afficheViesDEL(0);

    changerEtat(Menu);
  }
}
