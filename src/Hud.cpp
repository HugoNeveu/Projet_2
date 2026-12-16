//**********************************************************
// HUD.cpp : décompte 3-2-1 du départ et affichage des informations
// de la partie (temps, coins, vies, tours) sur la matrice.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <HUD.h>
#include <Jeu.h>
#include <Menu.h>
#include <DEL.h>
#include <Chrono.h>   // lireChrono() et remettreChrono()

extern MOMO_RGB_Matrix matrix;

// Valeurs déjà affichées dans le HUD du niveau 1 : seule une valeur qui change est redessinée
unsigned long hudSecondes = 6000; // 6000 = pas encore affiché (le temps affiché ne dépasse jamais 5999 s)
int hudCoins = -1;                // -1 = pas encore affiché
int hudVies = -1;
int hudTours = -1;

//***************************************************************
// initHUD remet les valeurs déjà affichées du HUD à « pas encore
// affiché », au début de chaque partie (après l'écran noir du menu).
// Le prochain afficheHUD() redessine alors toutes les valeurs.
// Appelée par : initJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void initHUD()
{
  hudSecondes = 6000;
  hudCoins = -1;
  hudVies = -1;
  hudTours = -1;
}

//***************************************************************
// afficheDecompte affiche le décompte 3-2-1 avant le départ
// (TEMPS_INTRO ms). Au niveau 1, le chiffre est dans le HUD ; au
// niveau 2, au milieu de la piste. À la fin, le temps repart de 0 et
// la course commence.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void afficheDecompte()
{
  static int ancienChiffre = -1; // static : garde sa valeur entre les appels (cours 1 de Micro 2)
  int decompteX = HUD_X + 18; // milieu du HUD (niveau 1)
  int decompteY = HUD_Y + 1;

  // Position du chiffre au niveau 2, à chaque loop() pendant le décompte (afficheDecompte())
  if (choixDuNiveau == 2)
  {
    decompteX = 30; // couloir libre du niveau 2 (entre les murs x = 27 et x = 36)
    decompteY = 12;
  }

  unsigned long ecoule = millis() - tempsIntro;

  // Fin du décompte : la course commence, une seule fois par partie (afficheDecompte())
  if (ecoule >= TEMPS_INTRO)
  {
    matrix.fillRect(decompteX, decompteY, 6, 8, matrix.Color888(0, 0, 0)); // efface le dernier chiffre
    ancienChiffre = -1;
    introFinie = true;
    remettreChrono(); // le chrono du Timer3 repart de 0 : la course commence
    derniereSeconde = 0;
    afficheHUD();
    return;
  }

  int chiffre = (TEMPS_INTRO - ecoule) / 1000 + 1; // 3, puis 2, puis 1

  // Nouveau chiffre à afficher, une fois par seconde du décompte (afficheDecompte())
  if (chiffre != ancienChiffre)
  {
    ancienChiffre = chiffre;
    afficheDecompteDEL(chiffre); // les DEL suivent le chiffre : 3 DEL, puis 2, puis 1
    matrix.fillRect(decompteX, decompteY, 6, 8, matrix.Color888(0, 0, 0));
    matrix.setTextSize(1);
    matrix.setCursor(decompteX, decompteY);
    matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune (la librairie inverse vert et bleu, cours 4 de Micro 2)
    matrix.print(chiffre);
  }
}

//***************************************************************
// afficheHUD affiche les informations de la partie.
// Niveau 1, dans le rectangle du milieu (intérieur de 42 x 10 pixels) :
//   en haut : temps (blanc) à gauche, coins (jaune) à droite
//   en bas  : une barre rouge par vie à gauche, une barre cyan par
//             tour à droite
//   Le cadre est un mur du circuit, dessiné une seule fois par
//   afficheCircuit(). Seule une valeur qui a changé depuis le dernier
//   affichage est effacée (sa petite zone) puis redessinée : le HUD ne
//   clignote plus.
// Niveau 2, sur la rangée y = 0 du circuit 2 (murs à x = 0, 11, 53 et
// 63) : la rangée est effacée de x = 1 à 18 (couleur du mur à x = 11),
// puis les vies sont dessinées en rouge dans la zone qui commence à
// x = 1 (barres de 2 pixels en x = 2-3, 5-6 et 8-9) et les tours en
// cyan à partir de x = 13 (1 pixel par tour).
// Appelée par : afficheDecompte() (HUD.cpp), initJeu() (Jeu.cpp),
//               etatJeu() (Jeu.cpp), verifierTour() (Jeu.cpp),
//               verifierCoin() (Objets.cpp),
//               verifierObstacle() (Objets.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void afficheHUD()
{
  // HUD du niveau 2, sur la rangée y = 0 (afficheHUD())
  if (choixDuNiveau == 2)
  {
    // Efface x = 1 à 18 de la rangée y = 0 : couleur du mur sur un mur, noir ailleurs (afficheHUD(), niveau 2)
    for (int x = HUD2_VIES_X; x < HUD2_TOURS_X + HUD2_TOURS_MAX; x++)
    {
      if (carte.estMur(x, HUD2_Y))
      {
        matrix.drawPixel(x, HUD2_Y, matrix.Color888(MUR_R, MUR_B, MUR_G));
      }
      else
      {
        matrix.drawPixel(x, HUD2_Y, matrix.Color888(0, 0, 0));
      }
    }

    // Dessine 1 pixel cyan par tour, 6 au maximum (afficheHUD(), niveau 2)
    for (int t = 0; t < tours && t < HUD2_TOURS_MAX; t++)
    {
      matrix.drawPixel(HUD2_TOURS_X + t, HUD2_Y, matrix.Color888(0, 255, 255));
    }

    // Dessine une barre rouge par vie, 3 au maximum dans la zone x = 1 à 10 (afficheHUD(), niveau 2)
    for (int v = 0; v < vies && v < VIES_NIVEAU_2; v++)
    {
      matrix.drawRect(HUD2_VIES_X + 1 + v * 3, HUD2_Y, 2, 1, matrix.Color888(255, 0, 0));
    }

    return;
  }

  unsigned long secondes = lireChrono(); // secondes comptées par le Timer3 (Chrono.cpp)
  if (secondes > 5999)
    secondes = 5999; // 99m59 au maximum (5 caractères = 30 pixels)

  matrix.setTextSize(1); // taille 1 : un caractère fait 6 pixels de large et 7 de haut (cours 4 de Micro 2)

  // Temps en blanc (ex. : 45, puis 1m05), redessiné seulement quand la seconde change : seule sa zone
  // de 30 x 8 pixels est effacée avec fillRect (cours 4 de Micro 2) (afficheHUD(), niveau 1)
  if (secondes != hudSecondes)
  {
    matrix.fillRect(HUD_X, HUD_Y + 1, 30, 8, matrix.Color888(0, 0, 0));
    matrix.setCursor(HUD_X, HUD_Y + 1);
    matrix.setTextColor(matrix.Color888(255, 255, 255));
    afficheTemps(secondes);
    hudSecondes = secondes;
  }

  // Coins en jaune, à droite sur la même ligne (2 chiffres au maximum), redessinés seulement quand
  // ils changent (afficheHUD(), niveau 1)
  if (coins != hudCoins)
  {
    matrix.fillRect(HUD_X + 30, HUD_Y + 1, 12, 8, matrix.Color888(0, 0, 0));
    matrix.setCursor(HUD_X + 30, HUD_Y + 1);
    matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune : la librairie inverse le vert et le bleu (cours 4 de Micro 2)
    matrix.print(coins);
    hudCoins = coins;
  }

  // Vies redessinées seulement quand elles changent : zone x = 11 à 26 de la rangée du bas (afficheHUD(), niveau 1)
  if (vies != hudVies)
  {
    matrix.fillRect(HUD_X, HUD_Y + 9, 16, 1, matrix.Color888(0, 0, 0));
    // Dessine une barre rouge de 2 pixels par vie, en bas à gauche (afficheHUD(), niveau 1)
    for (int v = 0; v < vies; v++)
    {
      matrix.fillRect(HUD_X + 1 + v * 3, HUD_Y + 9, 2, 1, matrix.Color888(255, 0, 0));
    }
    hudVies = vies;
  }

  // Tours redessinés seulement quand ils changent : zone x = 28 à 52 de la rangée du bas (afficheHUD(), niveau 1)
  if (tours != hudTours)
  {
    matrix.fillRect(HUD_X + 17, HUD_Y + 9, HUD_L - 17, 1, matrix.Color888(0, 0, 0));
    // Dessine une barre cyan de 2 pixels par tour, en bas à droite, de droite à gauche, 8 au maximum (afficheHUD(), niveau 1)
    for (int t = 0; t < tours && t < 8; t++)
    {
      matrix.fillRect(HUD_X + HUD_L - 3 - t * 3, HUD_Y + 9, 2, 1, matrix.Color888(0, 255, 255));
    }
    hudTours = tours;
  }
}

//***************************************************************
// afficheTemps écrit un temps sur la matrice, à la position du curseur :
//   moins d'une minute : les secondes seulement (0 à 59)
//   une minute et plus : XmYY (ex. : 1m05, 12m59), secondes sur
//                        2 chiffres
// minutes = secondes / 60 (division entière) et reste = secondes % 60
// (modulo, cours 1 de Micro 2).
// Appelée par : afficheHUD() (HUD.cpp), finirPartie() (Jeu.cpp),
//               afficheRecord() (Records.cpp)
// Paramètres: secondes = temps à afficher
// Retour: aucun
//***************************************************************
void afficheTemps(unsigned long secondes)
{
  // Moins d'une minute : secondes seulement, sinon XmYY (afficheTemps())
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
