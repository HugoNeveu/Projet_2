//**********************************************************
// main.cpp : Kart Game (Projet 2, Micro 2).
// Contient seulement la machine à états (cours 6 de Micro 2) : setup()
// et loop(). Le menu (Menu.cpp), la partie (Jeu.cpp), les boutons et
// l'encodeur (Boutons.cpp), l'EEPROM (MemoireEEPROM.cpp), la triche
// (Triche.cpp) et le chrono du Timer3 (Chrono.cpp) sont dans leurs
// propres fichiers .h et .cpp, comme au cours 7 de Micro 2.
//**********************************************************
#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <bits_manip.h>
#include <Etats.h>
#include <Boutons.h>
#include <Menu.h>
#include <Jeu.h>
#include <MemoireEEPROM.h> // les 2 circuits sont dans l'EEPROM
#include <Triche.h>
#include <Chrono.h>         // chrono de la course avec le Timer3

MOMO_RGB_Matrix matrix; // matrice créée une seule fois ici, les autres fichiers y accèdent avec extern
Couleur teinte = NOTHING;
Etats etatMachine = Debut;

//***************************************************************
// changerEtat efface l'écran, remet l'encodeur à 0 et change d'état
// (transition, cours 6 de Micro 2).
// Appelée par : etatJeu() (Jeu.cpp), etatFinTour() (Jeu.cpp)
// Paramètres: nouvelEtat = état suivant de la machine à états
// Retour: aucun
//***************************************************************
void changerEtat(Etats nouvelEtat){
 matrix.fillScreen(matrix.Color888(0,0,0));
 resetEncodeur();
 etatMachine = nouvelEtat;
}

//***************************************************************
// setup initialise le port série et la matrice, prépare l'EEPROM,
// met les boutons en entrée avec pull-up directement dans les
// registres (cours 3 de Micro 2), met les DEL RGB en sortie, puis
// attache l'interruption de l'encodeur et démarre le chrono du Timer3.
// Si les circuits ne sont toujours pas bons dans l'EEPROM (EEPROM
// brisée), la matrice devient rouge et le programme s'arrête : sans
// eux, le circuit ne peut pas être dessiné ni les murs détectés.
// Appelée par : le programme Arduino
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void setup() {
 Serial.begin(115200);
 matrix.begin();

 preparerEEPROM(); // vérifie les circuits à chaque démarrage et répare les cases qui ne sont pas bonnes
 // Seuls les circuits sont obligatoires : la signature sert seulement aux records
 // Message de la signature dans le moniteur série, au démarrage (setup())
 if(eepromPrete()){
   Serial.println("EEPROM : signature KART ok");
 }
 else{
   Serial.println("EEPROM : signature KART absente (verifier MemoireEEPROM.h : ADR_VERSION 20)");
 }
 // Circuits toujours pas bons : matrice rouge et arrêt du programme (setup())
 if(!circuitsBons()){
   Serial.println("EEPROM : circuits pas bons");
   matrix.fillScreen(matrix.Color888(255, 0, 0));
   while(true){}
 }

 // Boutons en entrée : bits de DDRC à 0 avec clearBitM (DDRx : 0 = entrée, cours 3 de Micro 2).
 // En sortie à HIGH, un bouton relié à la masse ferait un court-circuit.
 DDRC = clearBitM(DDRC, B11111110);
 PORTC = setBitM(PORTC, B11111110);   // pull-up internes (1 dans PORTx sur une entrée, cours 3 de Micro 2)
 DDRG = clearBit(DDRG, bE);
 // Pour PG5 : setBit prend une position (5), alors que setBitM prend un masque
 // (5 = 0b101 activerait les bits 0 et 2)
 PORTG = setBit(PORTG, bE);
 // DEL RGB en sortie (DDRx : 1 = sortie, cours 3 de Micro 2)
 DDRG = setBitM(DDRG, B00000111);     // PG0, PG1, PG2 = DEL 1
 DDRL = setBitM(DDRL, B11111100);     // PL2 à PL7 = DEL 2 et DEL 3
 attachInterrupt(1, ISR_encodeur, RISING);
 initChrono(); // Timer3 : une interruption par seconde pour le chrono de la course (Chrono.cpp)
}

//***************************************************************
// loop est la boucle principale : elle lit les boutons (une fois par
// tour, pour avoir les fronts), puis exécute l'état actuel avec un
// switch (cours 6 de Micro 2). Le deuxième switch affiche l'écran de
// réglage de la couleur choisie (rouge, vert ou bleu).
// Appelée par : le programme Arduino
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void loop() {
lireBoutons();
// Exécute l'état actuel de la machine à états, à chaque loop()
switch (etatMachine){
 case Debut:
 etatdebut();
 break;
 case Menu:
 etatmenu();
 code_triche();
 break;
 case ChoixNiveau:
 etatchoixNiveau();
 break;
 case SelectionNiveau:
 selectionNiveau();
 break;
 case ChoixCouleur:
 etetchoixCouleur();
 break;
 case SelectionCouleur:
 etatSelectionCouleur();
 break;
 case GestionCouleur:
 EtatGestionCouleur();
 break;
 case Jeu:
 etatJeu();
 break;
 case FinTour:
 etatFinTour(); // écran RECORD! / GAGNE! / PERDU pendant TEMPS_FIN_TOUR ms
 break;
 case Triche:
 etat_triche();
 break;
}

// Écran de réglage de la couleur choisie (R, G ou B), à chaque loop() pendant le réglage
switch (teinte){
 case NOTHING:
 // aucun réglage de couleur en cours : rien à afficher
 break;
 case ROUGE:
 EtatRouge();
 break;
 case VERT:
 EtatVert();
 break;
 case BLEU:
 EtatBleu();
 break;
}
}
