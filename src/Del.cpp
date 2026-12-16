//**********************************************************
// DEL.cpp : les 3 DEL RGB montrent les vies pendant la course et le
// décompte 3-2-1 au départ. Les DEL sont commandées directement dans
// les registres PORTG et PORTL (cours 3 de Micro 2).
//**********************************************************

#include <Arduino.h>
#include <bits_manip.h> // setBit / clearBit pour les DEL RGB
#include <DEL.h>

// Prototype : allumeDEL() est utilisée avant d'être écrite (cours 2 de Micro 2)
void allumeDEL(int numero, bool rouge, bool vert);

//***************************************************************
// afficheViesDEL montre les vies sur les 3 DEL RGB. Appelée à chaque
// loop() pour pouvoir clignoter.
//   5 vies : 3 DEL vertes     4 vies : 2 DEL vertes     3 vies : 1 DEL verte
//   2 vies : 3 DEL jaunes qui clignotent
//   1 vie  : 3 DEL rouges qui clignotent
//   0 vie  : DEL éteintes
// Le clignotement utilise millis() au lieu de delay() (cours 9 de
// Micro 1) : (millis() / 250) % 2 change toutes les 250 ms.
// Appelée par : etatJeu() (Jeu.cpp), finirPartie() (Jeu.cpp)
// Paramètres: nbVies = nombre de vies à montrer
// Retour: aucun
//***************************************************************
void afficheViesDEL(int nbVies)
{
  bool allume = ((millis() / 250) % 2 == 0);

  // Parcourt les 3 DEL, à chaque loop() de l'état Jeu et à la fin de la partie (afficheViesDEL())
  for (int d = 1; d <= 3; d++)
  {
    // Couleur de la DEL d selon le nombre de vies (afficheViesDEL())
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
// afficheDecompteDEL fait le décompte sur les DEL, en même temps que
// le chiffre à l'écran : 3 -> 3 DEL rouges, 2 -> 2 DEL, 1 -> 1 DEL
// (comme des feux de départ). Avec 0, toutes les DEL sont éteintes.
// Appelée par : afficheDecompte() (HUD.cpp), initJeu() (Jeu.cpp)
// Paramètres: chiffre = 3, 2, 1 ou 0
// Retour: aucun
//***************************************************************
void afficheDecompteDEL(int chiffre)
{
  // Parcourt les 3 DEL, au début de la partie et à chaque chiffre du décompte (afficheDecompteDEL())
  for (int d = 1; d <= 3; d++)
  {
    allumeDEL(d, d <= chiffre, false); // la DEL d est allumée si d <= chiffre
  }
}

//***************************************************************
// allumeDEL allume ou éteint le rouge et le vert d'une des 3 DEL RGB
// (registres PORTG et PORTL, cours 3 de Micro 2). Jaune = rouge + vert.
// Le bleu reste toujours éteint. setBit / clearBit de bits_manip
// changent un seul bit sans toucher aux autres.
// Appelée par : afficheViesDEL() (DEL.cpp),
//               afficheDecompteDEL() (DEL.cpp)
// Paramètres: numero = 1, 2 ou 3
//             rouge, vert = vrai pour allumer cette couleur
// Retour: aucun
//***************************************************************
void allumeDEL(int numero, bool rouge, bool vert)
{
  // Choix de la DEL et de son port (G pour la DEL 1, L pour les DEL 2 et 3) (allumeDEL())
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
