//**********************************************************
// Records.cpp : records gardés dans l'EEPROM (EEPROM.write() et
// EEPROM.read(), cours 12 de Micro 1) et écran du record.
// Chaque record = tours, coins et temps en secondes, 2 octets chacun.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <EEPROM.h>     // records gardés même sans courant
#include <Records.h>
#include <HUD.h>        // afficheTemps()

extern MOMO_RGB_Matrix matrix;

//***************************************************************
// afficheRecord dessine l'écran du record du niveau, en 4 lignes de
// 8 pixels (10 caractères au maximum par ligne en taille 1) :
//   y = 0  : Record (ou RECORD! si la partie vient de le battre)
//   y = 8  : Tour:3
//   y = 16 : Coin:20
//   y = 24 : Time:1m05
// S'il n'y a pas encore de record pour ce niveau, un tiret remplace
// les nombres.
// Appelée par : etatFinTour() (Jeu.cpp)
// Paramètres: niveau = 1 ou 2
//             recordBattu = vrai si la partie vient de battre le record
// Retour: aucun
//***************************************************************
void afficheRecord(int niveau, bool recordBattu)
{
  int adresse = ADRESSE_EEPROM_TEMPS + (niveau - 1) * TAILLE_RECORD; // 6 cases par niveau
  int recordTours = lireHighScore(adresse);
  int recordCoins = lireHighScore(adresse + 2);
  int recordTemps = lireHighScore(adresse + 4);

  matrix.fillScreen(matrix.Color888(0, 0, 0));
  matrix.setTextSize(1);
  matrix.setCursor(2, 0);

  // Titre selon que la partie vient de battre le record ou non (afficheRecord(), une fois par fin de partie)
  if (recordBattu)
  {
    matrix.setTextColor(matrix.Color888(255, 0, 255)); // jaune (la librairie inverse vert et bleu, cours 4 de Micro 2)
    matrix.print("RECORD!");
  }
  else
  {
    matrix.setTextColor(matrix.Color888(0, 255, 255));
    matrix.print("Record");
  }

  matrix.setTextColor(matrix.Color888(255, 255, 255));

  matrix.setCursor(2, 8);
  matrix.print("Tour:");
  // Nombre de tours, ou un tiret s'il n'y a pas encore de record (afficheRecord())
  if (recordTours >= 0)
  {
    matrix.print(recordTours);
  }
  else
  {
    matrix.print("-");
  }

  matrix.setCursor(2, 16);
  matrix.print("Coin:");
  // Nombre de coins, ou un tiret s'il n'y a pas encore de record (afficheRecord())
  if (recordCoins >= 0)
  {
    matrix.print(recordCoins);
  }
  else
  {
    matrix.print("-");
  }

  matrix.setCursor(2, 24);
  matrix.print("Time:");
  // Temps au format du HUD, ou un tiret s'il n'y a pas encore de record (afficheRecord())
  if (recordTemps >= 0)
  {
    afficheTemps(recordTemps);
  }
  else
  {
    matrix.print("-");
  }
}

//***************************************************************
// lireHighScore relit un nombre de l'EEPROM en recomposant le int avec
// ses 2 octets (décalage << 8 du cours 3 de Micro 2). Une case jamais
// écrite contient 0xFF : deux cases à 0xFF veulent dire « pas encore
// de record ».
// Appelée par : finirPartie() (Jeu.cpp), afficheRecord() (Records.cpp)
// Paramètres: adresse = première case EEPROM
// Retour: le nombre lu (-1 si aucun record)
//***************************************************************
int lireHighScore(int adresse)
{
  // Deux cases jamais écrites : aucun record (lireHighScore())
  if (EEPROM.read(adresse) == 0xFF && EEPROM.read(adresse + 1) == 0xFF)
  {
    return -1;
  }

  int highScore = EEPROM.read(adresse) << 8;
  highScore += EEPROM.read(adresse + 1);
  return highScore;
}

//***************************************************************
// ecrireHighScore écrit un nombre dans l'EEPROM. Un int fait 2 octets
// et chaque case EEPROM garde 1 octet : le int est séparé en octet
// haut puis octet bas.
// Appelée par : finirPartie() (Jeu.cpp)
// Paramètres: adresse = première case EEPROM
//             score = le nombre à enregistrer
// Retour: aucun
//***************************************************************
void ecrireHighScore(int adresse, int score)
{
  EEPROM.write(adresse, highByte(score));    // octet haut dans la première case
  EEPROM.write(adresse + 1, lowByte(score)); // octet bas dans la case suivante
}
