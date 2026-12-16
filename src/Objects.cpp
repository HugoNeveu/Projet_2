//**********************************************************
// Objets.cpp : obstacles (rouges, -1 vie) et jetons (jaunes, +1 coin)
// de la partie. Les positions sont gardées dans des tableaux (notation
// du cours 2 de Micro 2). Ce fichier fait apparaître les objets, les
// retire quand ils sont dépassés et vérifie les collisions avec la
// voiture.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Objets.h>
#include <Jeu.h>
#include <HUD.h>
#include <Triche.h>

extern MOMO_RGB_Matrix matrix;

// Obstacles : positions, état de chaque case et moment du dépassement (0 = pas encore dépassé)
int tiObstacleX[NB_OBSTACLES];
int tiObstacleY[NB_OBSTACLES];
bool tbObstacleActif[NB_OBSTACLES]; // vrai = l'obstacle est sur la piste
unsigned long tulObstacleDepasse[NB_OBSTACLES]; // millis() du moment où l'obstacle a été dépassé
Obstacle cube;

// Jetons (coins) : même organisation que les obstacles
int tiJetonX[NB_JETONS];
int tiJetonY[NB_JETONS];
bool tbJetonActif[NB_JETONS]; // vrai = le jeton est sur la piste
Jeton piece;

// Prototypes : ces fonctions sont utilisées avant d'être écrites (cours 2 de Micro 2)
void affiche_obstacles(int num_obstacle);
void efface_obstacles(int num_obstacle);
void affiche_jetons(int num_jeton);
void efface_jetons(int num_jeton);
bool estDepasse(int x, int y, int largeur, int hauteur);
bool chevauche(int ax, int ay, int al, int ah, int bx, int by, int bl, int bh);

//***************************************************************
// placerJetonsDepart place JETONS_DEPART jetons tout de suite au début
// de la partie, sans attendre INTERVALLE_JETON : positions au hasard
// (random, cours 2 de Micro 2) acceptées par positionLibre(), dans les
// premières cases du tableau des jetons. Au plus 100 essais.
// Appelée par : initJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void placerJetonsDepart()
{
  int places = 0;
  int essais = 0;
  // Essaie des positions au hasard jusqu'à JETONS_DEPART jetons placés (100 essais au maximum),
  // une fois au début de la partie (placerJetonsDepart())
  while (places < JETONS_DEPART && essais < 100)
  {
    int positionX = random(0, LARGEUR_CIRCUIT - LARGEUR_JETON + 1);
    int positionY = random(0, HAUTEUR_CIRCUIT - HAUTEUR_JETON + 1);
    // Position libre : le jeton occupe la prochaine case du tableau (placerJetonsDepart())
    if (positionLibre(positionX, positionY, LARGEUR_JETON, HAUTEUR_JETON))
    {
      tiJetonX[places] = positionX;
      tiJetonY[places] = positionY;
      tbJetonActif[places] = true;
      affiche_jetons(places);
      places++;
    }
    essais++;
  }
}

//***************************************************************
// gerer_obstacles parcourt le tableau des obstacles (inspiré de
// gerer_ennemies() du jeu MOMO_SPACE). Un obstacle actif est affiché.
// Quand il devient dépassé (estDepasse()), le moment est gardé dans
// tulObstacleDepasse ; TEMPS_DISPARITION ms plus tard, il disparaît,
// même si la voiture est déjà loin. Pendant ce temps, il reste affiché
// et peut encore enlever une vie. Pour une case inactive, spawn_objet()
// essaie de placer un nouvel obstacle.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void gerer_obstacles()
{
  // Parcourt les 5 obstacles, à chaque loop() pendant l'état Jeu (gerer_obstacles())
  for (int i = 0; i < NB_OBSTACLES; i++)
  {
    // Obstacle sur la piste : affichage, dépassement et disparition (gerer_obstacles())
    if (tbObstacleActif[i] == true)
    {
      affiche_obstacles(i);
      // Premier moment où l'obstacle est dépassé (gerer_obstacles())
      if (tulObstacleDepasse[i] == 0 && estDepasse(tiObstacleX[i], tiObstacleY[i], LARGEUR_OBJ, HAUTEUR_OBJ))
      {
        tulObstacleDepasse[i] = millis();
      }
      // Disparition TEMPS_DISPARITION ms après le dépassement (gerer_obstacles())
      if (tulObstacleDepasse[i] != 0 && millis() - tulObstacleDepasse[i] >= TEMPS_DISPARITION)
      {
        efface_obstacles(i);
        tbObstacleActif[i] = false; // la case redevient libre
        tiObstacleX[i] = -10;
        tiObstacleY[i] = -10;
        tulObstacleDepasse[i] = 0;
      }
    }
    // Case libre : essai de placer un nouvel obstacle (gerer_obstacles())
    else
    {
      if (cube.spawn_objet(tiObstacleX[i], tiObstacleY[i]))
      {
        tiObstacleX[i] = cube.getNouveauX(); // nouvelle position lue avec les Get (cours 7 de Micro 2)
        tiObstacleY[i] = cube.getNouveauY();
        tbObstacleActif[i] = true;
      }
    }
  }
}

//***************************************************************
// affiche_obstacles dessine un obstacle du tableau.
// Appelée par : gerer_obstacles() (Objets.cpp)
// Paramètres: num_obstacle = numéro de l'obstacle à afficher
// Retour: aucun
//***************************************************************
void affiche_obstacles(int num_obstacle)
{
  cube.afficher_objet(tiObstacleX[num_obstacle], tiObstacleY[num_obstacle]);
}

//***************************************************************
// efface_obstacles efface un obstacle du tableau (en noir).
// Appelée par : gerer_obstacles() (Objets.cpp),
//               verifierObstacle() (Objets.cpp)
// Paramètres: num_obstacle = numéro de l'obstacle à effacer
// Retour: aucun
//***************************************************************
void efface_obstacles(int num_obstacle)
{
  cube.effacer_objet(tiObstacleX[num_obstacle], tiObstacleY[num_obstacle]);
}

//***************************************************************
// gerer_jetons parcourt le tableau des jetons, comme
// gerer_obstacles() : un jeton dépassé sans être ramassé disparaît
// tout de suite.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void gerer_jetons()
{
  // Parcourt les 8 jetons, à chaque loop() pendant l'état Jeu (gerer_jetons())
  for (int i = 0; i < NB_JETONS; i++)
  {
    // Jeton sur la piste : affichage, puis disparition s'il est dépassé (gerer_jetons())
    if (tbJetonActif[i] == true)
    {
      affiche_jetons(i);
      if (estDepasse(tiJetonX[i], tiJetonY[i], LARGEUR_JETON, HAUTEUR_JETON))
      {
        efface_jetons(i); // jeton dépassé sans être ramassé : il disparaît
        tbJetonActif[i] = false;
        tiJetonX[i] = -10;
        tiJetonY[i] = -10;
      }
    }
    // Case libre : essai de placer un nouveau jeton (gerer_jetons())
    else
    {
      if (piece.spawn_jeton(tiJetonX[i], tiJetonY[i]))
      {
        tiJetonX[i] = piece.getNouveauX(); // nouvelle position lue avec les Get (cours 7 de Micro 2)
        tiJetonY[i] = piece.getNouveauY();
        tbJetonActif[i] = true;
      }
    }
  }
}

//***************************************************************
// affiche_jetons dessine un jeton du tableau.
// Appelée par : placerJetonsDepart() (Objets.cpp),
//               gerer_jetons() (Objets.cpp)
// Paramètres: num_jeton = numéro du jeton à afficher
// Retour: aucun
//***************************************************************
void affiche_jetons(int num_jeton)
{
  piece.afficher_jeton(tiJetonX[num_jeton], tiJetonY[num_jeton]);
}

//***************************************************************
// efface_jetons efface un jeton du tableau (en noir).
// Appelée par : gerer_jetons() (Objets.cpp),
//               verifierCoin() (Objets.cpp)
// Paramètres: num_jeton = numéro du jeton à effacer
// Retour: aucun
//***************************************************************
void efface_jetons(int num_jeton)
{
  piece.effacer_jeton(tiJetonX[num_jeton], tiJetonY[num_jeton]);
}

//***************************************************************
// verifierCoin ramasse les jetons touchés par la voiture : +1 coin,
// ligne de fin à partir de COINS_FIN_PROCHE, partie gagnée à
// NB_COINS_GAGNER (but du jeu).
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void verifierCoin()
{
  // Parcourt les 8 jetons, à chaque loop() pendant l'état Jeu (verifierCoin())
  for (int k = 0; k < NB_JETONS; k++)
  {
    // Jeton actif touché par la voiture (verifierCoin())
    if (tbJetonActif[k] == true && piece.touche_voiture(tiJetonX[k], tiJetonY[k]))
    {
      efface_jetons(k);
      tbJetonActif[k] = false; // la case redevient libre pour un nouveau jeton
      tiJetonX[k] = -10;       // hors de l'écran jusqu'au prochain spawn
      tiJetonY[k] = -10;
      voiture.dessiner(); // effacer le jeton a pu effacer quelques pixels de la voiture
      coins++;
      // La fin approche : ligne blanche pointillée qui clignote (verifierCoin(), à chaque coin ramassé)
      if (coins >= COINS_FIN_PROCHE)
      {
        carte.setEtatLigne(LIGNE_FIN);
      }
      Serial.print("Coin ! ");
      Serial.println(coins);
      afficheHUD();
      // But atteint : partie gagnée (verifierCoin(), à chaque coin ramassé)
      if (coins >= NB_COINS_GAGNER)
      {
        finirPartie(true);
        return; // partie gagnée : la boucle s'arrête
      }
    }
  }
}

//***************************************************************
// verifierObstacle traite la collision entre la voiture et un
// obstacle : une vie en moins (sauf si la triche est activée : vies
// infinies), obstacle effacé, puis aucune autre vie ne peut être
// perdue pendant TEMPS_INVINCIBLE ms. À 0 vie, la partie est perdue.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void verifierObstacle()
{
  // Voiture encore invincible après le dernier obstacle (verifierObstacle(), à chaque loop() de l'état Jeu)
  if (millis() - tempsInvincible < TEMPS_INVINCIBLE)
  {
    return;
  }

  // Parcourt les 5 obstacles, à chaque loop() pendant l'état Jeu (verifierObstacle())
  for (int k = 0; k < NB_OBSTACLES; k++)
  {
    // Obstacle actif touché par la voiture (verifierObstacle())
    if (tbObstacleActif[k] == true && cube.touche_voiture(tiObstacleX[k], tiObstacleY[k]))
    {
      // Vie perdue seulement sans la triche (verifierObstacle())
      if (triche_active == false)
      {
        vies--;
      }
      tempsInvincible = millis();
      efface_obstacles(k);
      tbObstacleActif[k] = false; // la case redevient libre
      tiObstacleX[k] = -10;       // hors de l'écran jusqu'au prochain spawn
      tiObstacleY[k] = -10;
      tulObstacleDepasse[k] = 0;
      voiture.dessiner(); // effacer l'obstacle a pu effacer quelques pixels de la voiture
      Serial.print("Obstacle ! Vies: ");
      Serial.println(vies);
      afficheHUD(); // les DEL sont mises à jour dans etatJeu()
      // Plus de vie : partie perdue (verifierObstacle())
      if (vies <= 0)
      {
        finirPartie(false);
      }
      return; // une seule vie perdue à la fois
    }
  }
}

//***************************************************************
// positionLibre vérifie si un obstacle ou un jeton (largeur x hauteur)
// peut apparaître à (x, y) :
//   - aucun mur dessous ni autour (1 pixel d'espace avec les bordures)
//   - pas à moins de 3 pixels de la voiture
//   - pas juste derrière la voiture (il serait aussitôt dépassé)
//   - pas collé sur un autre obstacle ou jeton (1 pixel d'espace)
// Appelée par : spawn_jeton() (Jeton.cpp),
//               placerJetonsDepart() (Objets.cpp),
//               spawn_objet() (Obstacle.cpp)
// Paramètres: x, y = position voulue, largeur, hauteur = taille de l'objet
// Retour: vrai si la position est libre
//***************************************************************
bool positionLibre(int x, int y, int largeur, int hauteur)
{
  // Parcourt l'objet et 1 pixel tout autour (de -1 à hauteur et de -1 à largeur), à chaque essai d'apparition (positionLibre())
  for (int i = -1; i <= hauteur; i++)
  {
    for (int j = -1; j <= largeur; j++)
    {
      if (carte.estMur(x + j, y + i))
      {
        return false;
      }
    }
  }

  // Trop près de la voiture (positionLibre())
  if (toucheVoiture(x - 3, y - 3, largeur + 6, hauteur + 6))
  {
    return false;
  }

  // Juste derrière la voiture (positionLibre())
  if (estDepasse(x, y, largeur, hauteur))
  {
    return false;
  }

  // Parcourt les 5 obstacles pour garder 1 pixel d'espace (positionLibre())
  for (int k = 0; k < NB_OBSTACLES; k++)
  {
    if (chevauche(x - 1, y - 1, largeur + 2, hauteur + 2, tiObstacleX[k], tiObstacleY[k], LARGEUR_OBJ, HAUTEUR_OBJ))
    {
      return false;
    }
  }

  // Parcourt les 8 jetons pour garder 1 pixel d'espace (positionLibre())
  for (int k = 0; k < NB_JETONS; k++)
  {
    if (chevauche(x - 1, y - 1, largeur + 2, hauteur + 2, tiJetonX[k], tiJetonY[k], LARGEUR_JETON, HAUTEUR_JETON))
    {
      return false;
    }
  }

  return true;
}

//***************************************************************
// toucheVoiture vérifie si un rectangle touche le rectangle de la
// voiture (comparaison en X et en Y, selon l'orientation de la voiture).
// Appelée par : verifierTour() (Jeu.cpp), positionLibre() (Objets.cpp)
// Paramètres: x, y = coin en haut à gauche, largeur, hauteur = taille
// Retour: vrai si le rectangle touche la voiture
//***************************************************************
bool toucheVoiture(int x, int y, int largeur, int hauteur)
{
  int largeurV = LARGEUR_VOITURE_EO;
  int hauteurV = HAUTEUR_VOITURE_EO;

  // Taille de la voiture en position Nord-Sud (toucheVoiture())
  if (voiture.getDirection() == DIR_HAUT || voiture.getDirection() == DIR_BAS)
  {
    largeurV = LARGEUR_VOITURE_NS;
    hauteurV = HAUTEUR_VOITURE_NS;
  }

  return x < voiture.getPosX() + largeurV && voiture.getPosX() < x + largeur &&
         y < voiture.getPosY() + hauteurV && voiture.getPosY() < y + hauteur;
}

//***************************************************************
// estDepasse vérifie si un objet est dépassé par la voiture (inspiré
// de bouge_ennemies() du jeu MOMO_SPACE). L'objet est dépassé quand :
//   - il est entièrement derrière l'arrière de la voiture, selon sa
//     direction, à moins de DISTANCE_DEPASSE pixels
//   - il est sur le côté à moins de ECART_DEPASSE pixels (même couloir)
//   - aucun mur ne le sépare de la voiture
// Appelée par : gerer_obstacles() (Objets.cpp),
//               gerer_jetons() (Objets.cpp),
//               positionLibre() (Objets.cpp)
// Paramètres: x, y, largeur, hauteur = position et taille de l'objet
// Retour: vrai si l'objet est dépassé
//***************************************************************
bool estDepasse(int x, int y, int largeur, int hauteur)
{
  int dir = voiture.getDirection();

  // Voiture pas encore partie (estDepasse())
  if (dir == ARRET)
  {
    return false;
  }

  int vx = voiture.getPosX();
  int vy = voiture.getPosY();
  int largeurV = LARGEUR_VOITURE_EO;
  int hauteurV = HAUTEUR_VOITURE_EO;

  // Taille de la voiture en position Nord-Sud (estDepasse())
  if (dir == DIR_HAUT || dir == DIR_BAS)
  {
    largeurV = LARGEUR_VOITURE_NS;
    hauteurV = HAUTEUR_VOITURE_NS;
  }

  // Voiture qui va à droite ou à gauche (estDepasse())
  if (dir == DIR_DROITE || dir == DIR_GAUCHE)
  {
    // Derrière : à gauche de la voiture si elle va à droite, à droite si elle va à gauche
    int distance;
    if (dir == DIR_DROITE)
      distance = vx - (x + largeur);
    else
      distance = x - (vx + largeurV);

    // Pas derrière, ou trop loin derrière (estDepasse())
    if (distance < 0 || distance >= DISTANCE_DEPASSE)
    {
      return false;
    }

    // Écart sur le côté (en Y) entre l'objet et la voiture
    int ecart = y - (vy + hauteurV);
    if (vy - (y + hauteur) > ecart)
      ecart = vy - (y + hauteur);

    // Trop loin sur le côté (estDepasse())
    if (ecart > ECART_DEPASSE)
    {
      return false;
    }

    // Recherche d'un mur dans la colonne de l'objet, du milieu de la voiture jusqu'à l'objet
    int debut = vy + hauteurV / 2;
    int fin = y;
    // Remet debut et fin dans l'ordre (estDepasse())
    if (debut > fin)
    {
      int temp = debut;
      debut = fin;
      fin = temp;
    }

    // Parcourt la colonne de l'objet, de debut à fin (estDepasse())
    for (int r = debut; r <= fin; r++)
    {
      if (carte.estMur(x, r))
        return false;
    }
  }
  // Voiture qui monte ou qui descend (estDepasse())
  else
  {
    // Derrière : au-dessus de la voiture si elle descend, en dessous si elle monte
    int distance;
    if (dir == DIR_BAS)
      distance = vy - (y + hauteur);
    else
      distance = y - (vy + hauteurV);

    // Pas derrière, ou trop loin derrière (estDepasse())
    if (distance < 0 || distance >= DISTANCE_DEPASSE)
    {
      return false;
    }

    // Écart sur le côté (en X)
    int ecart = x - (vx + largeurV);
    if (vx - (x + largeur) > ecart)
      ecart = vx - (x + largeur);

    // Trop loin sur le côté (estDepasse())
    if (ecart > ECART_DEPASSE)
    {
      return false;
    }

    // Recherche d'un mur dans la ligne de l'objet, du milieu de la voiture jusqu'à l'objet
    int debut = vx + largeurV / 2;
    int fin = x;
    // Remet debut et fin dans l'ordre (estDepasse())
    if (debut > fin)
    {
      int temp = debut;
      debut = fin;
      fin = temp;
    }

    // Parcourt la ligne de l'objet, de debut à fin (estDepasse())
    for (int c = debut; c <= fin; c++)
    {
      if (carte.estMur(c, y))
        return false;
    }
  }

  return true;
}

//***************************************************************
// chevauche vérifie si deux rectangles se chevauchent (en X et en Y).
// Appelée par : positionLibre() (Objets.cpp)
// Paramètres: ax, ay, al, ah = position et taille du rectangle A
//             bx, by, bl, bh = position et taille du rectangle B
// Retour: vrai si les deux rectangles se chevauchent
//***************************************************************
bool chevauche(int ax, int ay, int al, int ah, int bx, int by, int bl, int bh)
{
  return ax < bx + bl && bx < ax + al && ay < by + bh && by < ay + ah;
}
