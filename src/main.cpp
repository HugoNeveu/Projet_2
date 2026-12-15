//**********************************************************
// main.cpp : mon Kart Game (Projet 2, Micro2)
// Ici, je garde seulement ma machine à états (cours 6 de Micro 2) : setup() et loop().
// J'ai séparé le menu (Menu.cpp), la partie (Jeu.cpp) et les
// boutons/encodeur (Boutons.cpp) en fichiers .h et .cpp, comme au cours 7 de Micro 2.
// Modif: (5 décembre): j'ai déplacé le menu, la partie et les boutons dans leurs propres .h et .cpp
//**********************************************************
#include <Arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <bits_manip.h>
#include <Etats.h>
#include <Boutons.h>
#include <Menu.h>
#include <Jeu.h>
#include <MemoireEEPROM.h> // Modif: (5 décembre): mes 2 circuits sont dans l'EEPROM
#include <Triche.h>
#define POT PF6
// Modif: (5 décembre): les #define des DEL RGB sont maintenant dans Jeu.h (je m'en sers pour les vies)
#define TEMPS_LECTURE_ANALOG 100   // ms entre deux lectures du potentiomètre
// Modif: (5 décembre): TEMPS_INTRO est maintenant dans Jeu.h (décompte 3-2-1)
// Modif: (5 décembre): ADRESSE_EEPROM_TEMPS est maintenant dans Jeu.h (je m'en sers pour les records)
// Résultats possibles de checkCollision()
#define LIBRE 0
#define MUR 1
#define OBSTACLE 2
#define COIN 3
MOMO_RGB_Matrix matrix; // Modif: (5 décembre): je crée la matrice une seule fois ici, les autres fichiers y accèdent avec extern
Couleur teinte = NOTHING;
Etats etatMachine = Debut;
// J'efface l'écran, je remets l'encodeur à 0 et je change d'état (transition, cours 6 de Micro 2)
void changerEtat(Etats nouvelEtat){
 matrix.fillScreen(matrix.Color888(0,0,0));
 resetEncodeur();
 etatMachine = nouvelEtat;
}
// J'initialise le port série et la matrice, je mets mes boutons en entrée avec pull-up
// directement dans les registres (cours 3 de Micro 2), puis j'attache l'interruption de l'encodeur
void setup() {
 Serial.begin(9600);
 matrix.begin();

 // Modif: (5 décembre): à chaque démarrage, je vérifie mes circuits dans l'EEPROM et je répare les cases pas bonnes.
 preparerEEPROM();
 // Modif: (5 décembre): je vérifie seulement mes circuits (la signature sert juste pour mes records).
 // Si mes circuits ne sont toujours pas bons dans l'EEPROM (EEPROM brisée), la matrice devient rouge
 // et j'arrête ici (sans eux, je ne peux pas dessiner le circuit ni savoir où sont les murs).
 if(eepromPrete()){
   Serial.println("EEPROM : signature KART ok");
 }
 else{
   Serial.println("EEPROM : signature KART absente (verifier MemoireEEPROM.h : ADR_VERSION 12)");
 }
 if(!circuitsBons()){
   Serial.println("EEPROM : circuits pas bons");
   matrix.fillScreen(matrix.Color888(255, 0, 0));
   while(true){}
 }
 // Modif: (5 décembre): Mes boutons sont des entrées : je mets les bits de DDRC à 0 avec clearBitM (DDRx : 0 = entrée, cours 3 de Micro 2).
 // En sortie à HIGH, un bouton relié à la masse ferait un court-circuit.
 DDRC = clearBitM(DDRC, B11111110);
 PORTC = setBitM(PORTC, B11111110);   // j'active les pull-up internes (1 dans PORTx sur une entrée, cours 3 de Micro 2)
 DDRG = clearBit(DDRG, bE);
 // Modif: (5 décembre): Pour PG5, j'utilise setBit et pas setBitM : setBit prend une POSITION (5),
 // alors que setBitM prend un MASQUE (5 = 0b101 activerait les bits 0 et 2).
 PORTG = setBit(PORTG, bE);
 // Modif: (5 décembre): mes 3 DEL RGB en sortie (DDRx : 1 = sortie, cours 3 de Micro 2)
 DDRG = setBitM(DDRG, B00000111);     // PG0, PG1, PG2 = DEL 1
 DDRL = setBitM(DDRL, B11111100);     // PL2 à PL7 = DEL 2 et DEL 3
 attachInterrupt(1, ISR_encodeur, RISING);
}
// Ma boucle principale : je lis les boutons, puis j'exécute l'état actuel avec un switch (cours 6 de Micro 2).
// Le deuxième switch affiche l'écran de réglage de la couleur que j'ai choisie (rouge, vert ou bleu).
void loop() {
lireBoutons(); // Modif: (5 décembre): je lis les boutons une fois par tour de loop() pour avoir les appuis (fronts)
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
 //afficheVoiture();
 break;
 case FinTour:
 etatFinTour(); // Modif: (5 décembre): écran GAGNE / PERDU pendant TEMPS_FIN_TOUR ms
 break;

 case Triche:
 etat_triche();
 break;
}

switch (teinte){
 case NOTHING:
 //Pour ne pas afficher les paramètre de couleur continuellement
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