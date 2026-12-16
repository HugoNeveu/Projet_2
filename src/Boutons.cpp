//**********************************************************
// Boutons.cpp : lecture des boutons du port C avec PINC (cours 3 de Micro 2), du bouton de
// l'encodeur (PG5) et de l'encodeur rotatif avec une interruption sur la broche 3.
//**********************************************************

#include <Arduino.h>
#include <bits_manip.h>
#include <Boutons.h>

volatile long encoderVal = 0; // compte de l'encodeur, modifié par ISR_encodeur()

// État précédent de chaque bouton, pour la détection de front (1 = relâché, 0 = appuyé)
bool old_btn_haut = 1, old_btn_bas = 1, old_btn_gauche = 1, old_btn_droite = 1;
bool old_btn_a = 1, old_btn_b = 1, old_btn_c = 1, old_btn_enc = 1;

// Vraies seulement pendant la loop() où le bouton vient d'être appuyé
bool appuiHaut = false, appuiBas = false, appuiGauche = false, appuiDroite = false;
bool appuiA = false, appuiB = false, appuiC = false, appuiEnc = false;

//***************************************************************
// ISR_encodeur est l'interruption de l'encodeur (front montant du
// channel A) : si le channel B est à 0, le compte augmente de 1,
// sinon il diminue de 1 (sens de rotation).
// Appelée par : l'interruption de l'encodeur (attachInterrupt() dans setup(),
//               main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void ISR_encodeur(){
  bool valeurCHB = isBitSet(PINE, ENC_CHB);
  // Sens de rotation selon le channel B, à chaque front montant du channel A (ISR_encodeur())
  if(!valeurCHB){
    encoderVal++;
  }
  else{
    encoderVal--;
  }
}

//***************************************************************
// lireEncodeur lit le compte de l'encodeur avec les interruptions
// bloquées, pour que l'ISR ne change pas la valeur pendant la lecture
// (un long fait 4 octets, lus en plusieurs instructions).
// Appelée par : etatmenu() (Menu.cpp), etatchoixNiveau() (Menu.cpp),
//               etetchoixCouleur() (Menu.cpp)
// Paramètres: aucun
// Retour: le compte de l'encodeur
//***************************************************************
long lireEncodeur(){
  noInterrupts();
  long valeur = encoderVal;
  interrupts();
  return valeur;
}

//***************************************************************
// resetEncodeur remet le compte de l'encodeur à 0 (à chaque
// changement d'écran du menu), avec les interruptions bloquées.
// Appelée par : etatmenu() (Menu.cpp), etatchoixNiveau() (Menu.cpp),
//               etetchoixCouleur() (Menu.cpp), changerEtat() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void resetEncodeur(){
  noInterrupts();
  encoderVal = 0;
  interrupts();
}

//***************************************************************
// lireBoutons détecte les fronts des boutons (relâché -> appuyé) aux
// TEMPS_LECTURE_BOUTONS ms, avec millis() au lieu de delay() (cours 9
// de Micro 1), pour ignorer les rebonds. Un appui compte une seule
// fois, même si le bouton reste enfoncé. Entre deux lectures, toutes
// les variables appui... restent à faux.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void lireBoutons(){
  static unsigned long ancienneLecture = 0;
  appuiHaut = appuiBas = appuiGauche = appuiDroite = false;
  appuiA = appuiB = appuiC = appuiEnc = false;
  // Pas encore TEMPS_LECTURE_BOUTONS ms depuis la dernière lecture : rien à lire (lireBoutons(), à chaque loop())
  if(millis() - ancienneLecture < TEMPS_LECTURE_BOUTONS){
    return;
  }
  ancienneLecture = millis();

  // État actuel de chaque bouton (0 = appuyé)
  bool btn_haut = isBitSet(PINC, bH);
  bool btn_bas = isBitSet(PINC, bBAS);
  bool btn_gauche = isBitSet(PINC, bG);
  bool btn_droite = isBitSet(PINC, bD);
  bool btn_a = isBitSet(PINC, bA);
  bool btn_b = isBitSet(PINC, bB);
  bool btn_c = isBitSet(PINC, bC);
  bool btn_enc = isBitSet(PING, bE);

  // Front : appuyé maintenant et relâché à la lecture précédente
  appuiHaut = (btn_haut == LOW && old_btn_haut == HIGH);
  appuiBas = (btn_bas == LOW && old_btn_bas == HIGH);
  appuiGauche = (btn_gauche == LOW && old_btn_gauche == HIGH);
  appuiDroite = (btn_droite == LOW && old_btn_droite == HIGH);
  appuiA = (btn_a == LOW && old_btn_a == HIGH);
  appuiB = (btn_b == LOW && old_btn_b == HIGH);
  appuiC = (btn_c == LOW && old_btn_c == HIGH);
  appuiEnc = (btn_enc == LOW && old_btn_enc == HIGH);

  old_btn_haut = btn_haut;
  old_btn_bas = btn_bas;
  old_btn_gauche = btn_gauche;
  old_btn_droite = btn_droite;
  old_btn_a = btn_a;
  old_btn_b = btn_b;
  old_btn_c = btn_c;
  old_btn_enc = btn_enc;
}
