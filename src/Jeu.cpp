//**********************************************************
// Jeu.cpp : déroulement d'une partie.
// But du jeu : ramasser NB_COINS_GAGNER coins (20) en faisant le moins
// de tours possible, sans perdre toutes ses vies. À 0 vie, la partie
// est perdue et aucun record n'est enregistré.
// Ce fichier prépare la partie, exécute l'état Jeu (déplacement,
// tunnel du niveau 2, tours) et termine la partie (écran de fin,
// record, écran du record). Les obstacles et les jetons sont dans
// Objets.cpp, le HUD dans HUD.cpp, les DEL dans DEL.cpp et les
// records dans Records.cpp.
//**********************************************************

#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Jeu.h>
#include <Etats.h>
#include <Boutons.h>
#include <Menu.h>
#include <Objets.h>
#include <HUD.h>
#include <DEL.h>
#include <Records.h>
#include <Chrono.h>   // chrono de la course (Timer3)

extern MOMO_RGB_Matrix matrix;

// Position du circuit sur la matrice et objet circuit
int CircuitX = 0;
int CircuitY = 0;
Circuit carte;

Voiture voiture;

// Variables de la partie (déclarées avec extern dans Jeu.h)
int vies = VIES_NIVEAU_1;          // vies restantes (à 0, la partie est perdue)
int coins = 0;                     // coins ramassés (à NB_COINS_GAGNER, la partie est gagnée)
int tours = 0;                     // tours complétés
bool checkpoint = false;           // vrai après le passage au checkpoint du circuit
unsigned long derniereSeconde = 0; // pour mettre le HUD à jour une fois par seconde
unsigned long tempsInvincible = 0; // millis() du dernier obstacle touché
unsigned long tempsFinPartie = 0;  // millis() à la fin de la partie

// Décompte du départ
unsigned long tempsIntro = 0; // millis() au début du décompte 3-2-1
bool introFinie = false;      // vrai quand le décompte est fini et que la course commence

// Fin de partie
bool recordBattu = false;        // vrai si la partie qui vient de finir a battu le record
bool ecranRecordAffiche = false; // vrai quand l'écran du record est déjà dessiné

// Prototypes : ces fonctions sont utilisées avant d'être écrites (cours 2 de Micro 2)
void testDeplacementV();
void verifierTour();
void boucle_circuit_2_H();
void boucle_circuit_2_B();

//***************************************************************
// initJeu prépare une partie : niveau, circuit, vies, coins, tours,
// temps, obstacles et jetons hors de l'écran, couleur, nitro chargé
// et position de départ de la voiture, 3 premiers jetons, HUD et DEL
// éteintes.
// Appelée par : etatmenu() (Menu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void initJeu()
{
  randomSeed(micros()); // micros() (cours 10 de Micro 2) dépend du moment de l'appui : positions différentes à chaque partie (randomSeed, cours 2 de Micro 2)
  carte.setNiveau(choixDuNiveau);
  carte.setEtatLigne(LIGNE_DEPART); // ligne de départ blanche solide, avant de dessiner le circuit
  carte.afficheCircuit(CircuitX, CircuitY); // les murs sont dessinés une seule fois, au début de la partie

  // Vies du niveau choisi, une seule fois au début de la partie (initJeu())
  if (choixDuNiveau == 1)
    vies = VIES_NIVEAU_1;
  else
    vies = VIES_NIVEAU_2;
  coins = 0;
  tours = 0;
  checkpoint = false;
  remettreChrono(); // chrono du Timer3 à 0 (Chrono.cpp)
  derniereSeconde = 0;
  tempsInvincible = 0;
  tempsIntro = millis(); // début du décompte 3-2-1
  introFinie = false;

  // Met les 5 obstacles hors de l'écran, inactifs et non dépassés, au début de la partie (initJeu()) (boucle for, cours 2 de Micro 2)
  for (int k = 0; k < NB_OBSTACLES; k++)
  {
    tiObstacleX[k] = -10;
    tiObstacleY[k] = -10;
    tbObstacleActif[k] = false;
    tulObstacleDepasse[k] = 0;
  }
  // Met les 8 jetons hors de l'écran et inactifs, au début de la partie (initJeu())
  for (int k = 0; k < NB_JETONS; k++)
  {
    tiJetonX[k] = -10;
    tiJetonY[k] = -10;
    tbJetonActif[k] = false;
  }

  // Couleur choisie dans le menu, appliquée avec les Set de la classe Voiture (cours 7 de Micro 2)
  voiture.setCouleurR(CouleurR);
  voiture.setCouleurG(CouleurG);
  voiture.setCouleurB(CouleurB);
  voiture.rechargerNitro(); // nitro chargé au début de chaque partie

  // Position de départ propre à chaque niveau, au début de la partie (initJeu())
  if (choixDuNiveau == 2)
  {
    voiture.placerDepart(POSITION_INIT_X_NIV2, POSITION_INIT_Y_NIV2);
    voiture.changerDirection(DIR_HAUT); // niveau 2 : départ vers le haut dans le couloir de gauche
  }
  else
  {
    voiture.placerDepart(POSITION_INIT_X, POSITION_INIT_Y);
    voiture.changerDirection(DIR_GAUCHE); // niveau 1 (sens horaire) : avant de la voiture vers la gauche dès le départ
  }
  placerJetonsDepart(); // JETONS_DEPART jetons tout de suite (après la voiture, pour ne pas les placer sur elle)

  initHUD(); // toutes les valeurs du HUD seront redessinées
  afficheHUD();
  afficheDecompteDEL(0); // DEL éteintes : le décompte les allume ensuite (3, 2, 1)
}

//***************************************************************
// etatJeu est l'état Jeu de la machine à états, appelé à chaque loop().
// Après le décompte, il met à jour les DEL, déplace la voiture,
// redessine les lignes et la voiture, gère les obstacles, les jetons et
// le tunnel du niveau 2, vérifie les collisions et les tours, puis met
// le HUD à jour chaque seconde. Le bouton de l'encodeur abandonne la
// course et ramène au menu.
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatJeu()

{
  // Pendant le décompte 3-2-1, à chaque loop() de l'état Jeu (etatJeu()) : la voiture ne bouge pas encore
  if (!introFinie)
  {
    afficheDecompte();
    return;
  }

  afficheViesDEL(vies); // appelée à chaque loop() pour que les DEL puissent clignoter
  testDeplacementV();   // déplace la voiture (et affiche les messages série si MESSAGES_SERIE vaut 1)
  carte.afficheLignes(); // seulement les lignes : les murs sont déjà dessinés
  voiture.dessiner();    // la voiture est redessinée par-dessus la ligne (les espaces noirs de la ligne l'effaceraient)

  // Objets actifs affichés, objets dépassés retirés, cases libres remplies par un nouvel objet
  gerer_obstacles();
  gerer_jetons();

  // Tunnel, seulement au niveau 2, à chaque loop() de l'état Jeu (etatJeu())
  if (choixDuNiveau == 2)
  {
    boucle_circuit_2_H();
    boucle_circuit_2_B();
  }

  // Règles du jeu : chaque vérification peut terminer la partie, d'où les tests de etatMachine (etatJeu(), à chaque loop())
  verifierCoin();
  if (etatMachine == Jeu)
    verifierObstacle();
  if (etatMachine == Jeu)
    verifierTour();
  if (etatMachine != Jeu)
  {
    return; // partie terminée (gagnée ou perdue)
  }

  // HUD mis à jour une fois par seconde, quand la seconde change (etatJeu())
  unsigned long secondes = lireChrono(); // secondes comptées par le Timer3 (Chrono.cpp)
  if (secondes != derniereSeconde)
  {
    derniereSeconde = secondes;
    afficheHUD();
  }

  // Abandon avec le bouton de l'encodeur (B sert à freiner), au moment de l'appui (etatJeu())
  if (appuiEnc)
  {
    afficheViesDEL(0);
    changerEtat(Menu);
  }
}

//***************************************************************
// testDeplacementV déplace la voiture (Voiture::deplacer() lit les
// flèches et fait avancer la voiture avec millis()). Si MESSAGES_SERIE
// vaut 1, le moniteur série affiche :
//   - la nouvelle direction : HAUT, BAS, GAUCHE ou DROITE
//   - chaque nouvelle position : X: 31 Y: 15
//   - BORD une seule fois quand la voiture arrive au bord de l'écran
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void testDeplacementV()
{
  static bool auBord = false; // évite d'afficher BORD plusieurs fois de suite
  int ancienX = voiture.getPosX();
  int ancienY = voiture.getPosY();
  int ancienneDirection = voiture.getDirection();

  voiture.deplacer();

  // Message de la nouvelle direction, quand la direction vient de changer (testDeplacementV(), à chaque loop() de l'état Jeu)
  if (MESSAGES_SERIE && voiture.getDirection() != ancienneDirection)
  {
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

  // Message de la nouvelle position, quand la voiture vient de bouger (testDeplacementV())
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

  // Message BORD, une seule fois quand la voiture arrive au bord (testDeplacementV())
  if (MESSAGES_SERIE && bord && !auBord)
  {
    Serial.println("BORD");
  }
  auBord = bord;
}

//***************************************************************
// verifierTour compte un tour quand la voiture passe la ligne
// d'arrivée après le checkpoint (les allers-retours sur la ligne ne
// comptent pas).
//   Niveau 1 : checkpoint = piste du haut, ligne en x = 26
//   Niveau 2 : checkpoint = ligne magenta en haut à droite,
//              ligne = ligne blanche en bas à gauche (x = 1 à 9)
// Au niveau 1, la ligne passe de blanche à jaune quand la voiture a
// franchi le départ.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void verifierTour()
{
  bool surCheckpoint;
  bool surLigne;

  // Zones du checkpoint et de la ligne selon le niveau, à chaque loop() de l'état Jeu (verifierTour())
  if (choixDuNiveau == 1)
  {
    surCheckpoint = toucheVoiture(10, 1, 44, 9);
    surLigne = toucheVoiture(26, 22, 1, 9);
  }
  else
  {
    surCheckpoint = toucheVoiture(54, 6, 9, 1);
    surLigne = toucheVoiture(1, 24, 9, 1);
  }

  // Départ franchi au niveau 1 : voiture au complet à gauche de la ligne x = 26, une seule fois par partie (verifierTour())
  if (choixDuNiveau == 1 && carte.getEtatLigne() == LIGNE_DEPART && !surLigne && voiture.getPosX() < 26)
  {
    carte.setEtatLigne(LIGNE_TOUR);
  }

  // Passage au checkpoint (verifierTour())
  if (surCheckpoint)
  {
    checkpoint = true;
  }

  // Tour complété : ligne touchée après le checkpoint (verifierTour())
  if (checkpoint && surLigne)
  {
    tours++;
    checkpoint = false;
    Serial.print("Tour ");
    Serial.println(tours);
    afficheHUD();
  }
}

//***************************************************************
// boucle_circuit_2_H gère l'entrée du tunnel en haut du couloir de
// droite du niveau 2 : quand la voiture monte et arrive à y < 2, elle
// ressort en bas du couloir de gauche. teleporter() garde la
// direction : la voiture continue de rouler.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void boucle_circuit_2_H()
{
  // Voiture qui monte dans le haut du couloir de droite, à chaque loop() de l'état Jeu au niveau 2 (boucle_circuit_2_H())
  if (voiture.getDirection() == DIR_HAUT && voiture.getPosY() < TUNNEL_HAUT_Y && voiture.getPosX() > TUNNEL_DECALAGE)
  {
    voiture.teleporter(voiture.getPosX() - TUNNEL_DECALAGE, SORTIE_BAS_Y);
  }
}

//***************************************************************
// boucle_circuit_2_B gère l'entrée du tunnel en bas du couloir de
// gauche du niveau 2 : quand la voiture descend et arrive à y > 27,
// elle ressort en haut du couloir de droite. Avec le sens imposé du
// niveau 2 (Circuit::sensPermis()), le couloir de gauche ne se descend
// plus : cette fonction n'a plus d'effet, elle est gardée.
// Appelée par : etatJeu() (Jeu.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void boucle_circuit_2_B()
{
  // Voiture qui descend dans le bas du couloir de gauche, à chaque loop() de l'état Jeu au niveau 2 (boucle_circuit_2_B())
  if (voiture.getDirection() == DIR_BAS && voiture.getPosY() > TUNNEL_BAS_Y && voiture.getPosX() < 10)
  {
    voiture.teleporter(voiture.getPosX() + TUNNEL_DECALAGE, SORTIE_HAUT_Y);
  }
}

//***************************************************************
// finirPartie termine la partie : enregistre le record si la partie
// est gagnée et le bat (le moins de tours ; à égalité de tours, le
// moins de temps), affiche l'écran de fin « End » (vert si gagnée,
// rouge si perdue) avec le temps et les tours de la partie, écrit le
// résultat dans le moniteur série,
// éteint les DEL et passe à l'état FinTour. Le record du niveau est
// affiché ensuite par etatFinTour() (un seul écran du record).
// Une partie perdue (0 vie) n'enregistre jamais de record.
// Appelée par : verifierCoin() (Objets.cpp),
//               verifierObstacle() (Objets.cpp)
// Paramètres: gagne = vrai si la partie est gagnée
// Retour: aucun
//***************************************************************
void finirPartie(bool gagne)
{
  unsigned long secondes = lireChrono(); // temps de la course, compté par le Timer3 (Chrono.cpp)

  int adresse = ADRESSE_EEPROM_TEMPS + (choixDuNiveau - 1) * TAILLE_RECORD; // 6 cases par niveau : tours, coins, temps
  int meilleursTours = lireHighScore(adresse);
  int meilleurTemps = lireHighScore(adresse + 4);
  bool nouveauRecord = false;
  int tempsPartie = secondes; // temps dans un int, comme les records

  // Record enregistré seulement si la partie est gagnée et bat l'ancien record (finirPartie(), une fois à la fin de la partie)
  if (gagne)
  {
    if (meilleursTours < 0 || tours < meilleursTours || (tours == meilleursTours && tempsPartie < meilleurTemps))
    {
      ecrireHighScore(adresse, tours);
      ecrireHighScore(adresse + 2, coins);
      ecrireHighScore(adresse + 4, tempsPartie);
      nouveauRecord = true;
    }
  }

  matrix.fillScreen(matrix.Color888(0, 0, 0));
  matrix.setTextSize(1);
  matrix.setCursor(2, 0); // 3 lignes de 8 pixels : y = 0, 8, 16

  // Titre de l'écran de fin : End, en vert si la partie est gagnée, en rouge si elle est perdue.
  // Le record (RECORD! s'il est battu) est affiché ensuite sur l'écran du record (finirPartie())
  if (gagne)
  {
    matrix.setTextColor(matrix.Color888(0, 0, 255)); // vert : Color888(rouge, bleu, vert) avec cette librairie (cours 4 de Micro 2)
  }
  else
  {
    matrix.setTextColor(matrix.Color888(255, 0, 0));
  }
  matrix.print("End");

  matrix.setTextColor(matrix.Color888(255, 255, 255));
  matrix.setCursor(2, 8);
  matrix.print("T:");
  afficheTemps(secondes); // même format que le HUD
  matrix.setCursor(2, 16);
  matrix.print("Tours:");
  matrix.print(tours);

  // Résultat dans le moniteur série (finirPartie())
  if (gagne)
  {
    Serial.print("GAGNE - temps: ");
  }
  else
  {
    Serial.print("PERDU - temps: ");
  }
  Serial.print(secondes / 60); // temps au format XmYY dans le moniteur série
  Serial.print("m");
  if (secondes % 60 < 10)
    Serial.print("0");
  Serial.print(secondes % 60);
  Serial.print(", tours: ");
  Serial.println(tours);

  afficheViesDEL(0); // DEL éteintes à la fin de la partie
  recordBattu = nouveauRecord;  // pour le titre de l'écran du record
  ecranRecordAffiche = false;   // l'écran du record sera dessiné par etatFinTour()
  tempsFinPartie = millis();
  etatMachine = FinTour;
}

//***************************************************************
// etatFinTour est l'état FinTour, appelé à chaque loop() :
//   - de 0 à TEMPS_FIN_TOUR ms : l'écran de fin « End » de
//     finirPartie() reste
//   - à TEMPS_FIN_TOUR ms : l'écran du record du niveau joué est
//     dessiné une seule fois
//   - à 2 x TEMPS_FIN_TOUR ms : retour au menu
// Le temps est compté avec millis(), sans delay().
// Appelée par : loop() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void etatFinTour()
{
  // Écran du record, dessiné une seule fois après TEMPS_FIN_TOUR ms (etatFinTour(), à chaque loop() de l'état FinTour)
  if (ecranRecordAffiche == false && millis() - tempsFinPartie >= TEMPS_FIN_TOUR)
  {
    afficheRecord(choixDuNiveau, recordBattu);
    ecranRecordAffiche = true;
  }
  // Retour au menu après 2 x TEMPS_FIN_TOUR ms (etatFinTour())
  if (millis() - tempsFinPartie >= 2 * TEMPS_FIN_TOUR)
  {
    changerEtat(Menu);
  }
}
