//**********************************************************
// MemoireEEPROM.cpp : les 2 circuits sont remis dans l'EEPROM à chaque démarrage (seulement les
// cases qui ne sont pas bonnes), puis relus pendant la partie.
// L'EEPROM est écrite et lue avec EEPROM.write() et EEPROM.read(), comme les records
// (cours 12 de Micro 1 : la mémoire EEPROM, 4096 octets de 0 à 255).
//**********************************************************
#include <Arduino.h>
#include <EEPROM.h>
#include <bits_manip.h>
#include <MemoireEEPROM.h>
#include <Circuit.h>      // HAUTEUR_CIRCUIT
#include <Records.h>      // ADRESSE_EEPROM_TEMPS et TAILLE_RECORD (records)

// Les 2 circuits : 1 = mur, 0 = piste. Chaque ligne de 64 pixels est rangée en 8 octets écrits en
// binaire (notation B du cours 3 de Micro 2) : B10000000 = un mur à gauche du groupe de 8 pixels.
// En bool (1 octet par pixel), les 2 circuits prendraient 4096 octets : trop pour la SRAM (8 Ko, dont
// environ 3 Ko pour la matrice), et toute l'EEPROM. À 8 pixels par case, ils prennent 512 cases d'EEPROM.
// Ces 2 tableaux de 32 x 8 int (2 octets) prennent 1024 octets de SRAM. Ils servent à remettre les
// circuits dans l'EEPROM de n'importe quelle carte à chaque démarrage, avec un seul téléversement.
int bitmap_Circuit1[HAUTEUR_CIRCUIT][OCTETS_PAR_LIGNE] = {
   {B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111},   // y = 0
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 1
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 2
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 3
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 4
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 5
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 6
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 7
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 8
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 9
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 10
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 11
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 12
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 13
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 14
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 15
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 16
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 17
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 18
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 19
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 20
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 21
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 22
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 23
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 24
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 25
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 26
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 27
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 28
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 29
   {B10000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000001},   // y = 30
   {B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111},   // y = 31
};

// Circuit 2 : serpentin de 7 couloirs avec le tunnel
// (haut du couloir de droite x = 54 à 62 <-> bas du couloir de gauche x = 1 à 9)
int bitmap_Circuit2[HAUTEUR_CIRCUIT][OCTETS_PAR_LIGNE] = {
   {B10000000, B00010000, B00000000, B00000000, B00000000, B00000000, B00000100, B00000001},   // y = 0
   {B11111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111100, B00000001},   // y = 1
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 2
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 3
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 4
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 5
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 6
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 7
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 8
   {B10000000, B00000000, B00100000, B00000000, B00001000, B00000000, B00000100, B00000001},   // y = 9
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 10
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 11
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 12
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 13
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 14
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 15
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 16
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 17
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 18
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 19
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 20
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 21
   {B10000000, B00100000, B00100000, B00010000, B00001000, B00000100, B00000100, B00000001},   // y = 22
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 23
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 24
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 25
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 26
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 27
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 28
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 29
   {B10000000, B00100000, B00000000, B00010000, B00000000, B00000100, B00000000, B00000001},   // y = 30
   {B10000000, B00111111, B11111111, B11111111, B11111111, B11111111, B11111111, B11111111},   // y = 31
};

// Prototypes : ces fonctions sont utilisées avant d'être écrites
void ecrireCircuit(int adresse, int niveau);
bool circuitBon(int adresse, int niveau);

//***************************************************************
// preparerEEPROM prépare l'EEPROM au démarrage (dans setup()). Une carte qui a servi à d'autres
// élèves peut contenir leurs données dans son EEPROM.
//   1) Circuits : vérifiés à chaque démarrage, les cases qui ne sont pas bonnes sont réécrites.
//   2) Records : si la signature n'est pas là, les cases 0 à 11 appartiennent à un autre programme
//      (ou sont neuves) : elles sont remises à 0xFF (= « pas encore de record » pour lireHighScore()).
//      Sinon, les records sont gardés.
//   3) La version et la signature sont écrites en dernier (si le courant coupe avant, tout est
//      refait au prochain démarrage).
// Appelée par : setup() (main.cpp)
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void preparerEEPROM(){
 ecrireCircuit(ADR_CIRCUIT1, 1);
 ecrireCircuit(ADR_CIRCUIT2, 2);
 // EEPROM déjà à ce jeu : records gardés (preparerEEPROM(), au démarrage)
 if(eepromPrete()){
   return;               // l'EEPROM appartient déjà à ce jeu : les records sont gardés
 }
 // Remet les 12 cases des records à 0xFF, une seule fois si la signature est absente (preparerEEPROM())
 for(int adresse = ADRESSE_EEPROM_TEMPS; adresse < ADRESSE_EEPROM_TEMPS + 2 * TAILLE_RECORD; adresse++){
   EEPROM.write(adresse, 0xFF);   // 2 niveaux x 6 cases : aucun record
 }
 EEPROM.write(ADR_VERSION, VERSION_EEPROM);
 EEPROM.write(ADR_SIGNATURE, 'K');
 EEPROM.write(ADR_SIGNATURE + 1, 'A');
 EEPROM.write(ADR_SIGNATURE + 2, 'R');
 EEPROM.write(ADR_SIGNATURE + 3, 'T');
}

//***************************************************************
// ecrireCircuit vérifie un circuit dans l'EEPROM, case par case, et réécrit seulement les cases qui
// ne sont pas bonnes (EEPROM.read() puis EEPROM.write(), cours 12 de Micro 1). Une case déjà bonne
// n'est pas réécrite : l'EEPROM ne s'use pas (environ 100 000 écritures par case) et la vérification
// ne prend que quelques millisecondes. Un circuit écrasé par le programme d'un autre élève est ainsi
// réparé au démarrage. La case de la ligne y, groupe caseX, est à l'adresse : début + y * 8 + caseX.
// Appelée par : preparerEEPROM() (MemoireEEPROM.cpp)
// Paramètres: adresse = première case du circuit, niveau = 1 ou 2
// Retour: aucun
//***************************************************************
void ecrireCircuit(int adresse, int niveau){
 // Parcourt les 32 lignes x 8 cases du circuit, au démarrage (ecrireCircuit())
 for(int y = 0; y < HAUTEUR_CIRCUIT; y++){
   for(int caseX = 0; caseX < OCTETS_PAR_LIGNE; caseX++){
     int octet;
     // Octet attendu, pris dans le tableau du niveau (ecrireCircuit())
     if(niveau == 1){
       octet = bitmap_Circuit1[y][caseX];
     }
     else{
       octet = bitmap_Circuit2[y][caseX];
     }
     // Case différente : réécrite (ecrireCircuit())
     if(EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + caseX) != octet){
       EEPROM.write(adresse + y * OCTETS_PAR_LIGNE + caseX, octet);
     }
   }
 }
}

//***************************************************************
// eepromPrete vérifie que l'EEPROM appartient à ce jeu : signature « KART » dans les cases 16 à 19
// et bonne version dans la case 20. Une EEPROM neuve contient 0xFF partout, et celle d'une carte
// déjà utilisée contient d'autres données : dans les deux cas, la signature n'y est pas.
// Appelée par : preparerEEPROM() (MemoireEEPROM.cpp),
//               setup() (main.cpp)
// Paramètres: aucun
// Retour: vrai si l'EEPROM contient la signature et la bonne version
//***************************************************************
bool eepromPrete(){
 return EEPROM.read(ADR_SIGNATURE) == 'K' && EEPROM.read(ADR_SIGNATURE + 1) == 'A' &&
        EEPROM.read(ADR_SIGNATURE + 2) == 'R' && EEPROM.read(ADR_SIGNATURE + 3) == 'T' &&
        EEPROM.read(ADR_VERSION) == VERSION_EEPROM;
}

//***************************************************************
// circuitsBons vérifie que les 2 circuits sont bons dans l'EEPROM (le jeu en a besoin pour jouer).
// Appelée par : setup() (main.cpp)
// Paramètres: aucun
// Retour: vrai si les 2 circuits sont bons
//***************************************************************
bool circuitsBons(){
 return circuitBon(ADR_CIRCUIT1, 1) && circuitBon(ADR_CIRCUIT2, 2);
}

//***************************************************************
// circuitBon vérifie qu'un circuit est bien dans l'EEPROM : chaque case doit être égale à la case
// du tableau (EEPROM.read(), cours 12 de Micro 1).
// Appelée par : circuitsBons() (MemoireEEPROM.cpp)
// Paramètres: adresse = première case du circuit, niveau = 1 ou 2
// Retour: vrai si toutes les cases du circuit sont bonnes
//***************************************************************
bool circuitBon(int adresse, int niveau){
 // Parcourt les 32 lignes x 8 cases du circuit, au démarrage (circuitBon())
 for(int y = 0; y < HAUTEUR_CIRCUIT; y++){
   for(int caseX = 0; caseX < OCTETS_PAR_LIGNE; caseX++){
     int octet;
     // Octet attendu, pris dans le tableau du niveau (circuitBon())
     if(niveau == 1){
       octet = bitmap_Circuit1[y][caseX];
     }
     else{
       octet = bitmap_Circuit2[y][caseX];
     }
     // Case différente : circuit pas bon (circuitBon())
     if(EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + caseX) != octet){
       return false;
     }
   }
 }
 return true;
}

//***************************************************************
// lirePixelCircuit lit un pixel de circuit. Chaque case de l'EEPROM garde 8 pixels (1 bit par pixel) :
// la case est à début + y * 8 + x / 8, et le pixel est le bit 7 - (x % 8) (le pixel de gauche est le
// bit 7, comme dans B10000000). Le bit est lu avec isBitSet (cours 3 de Micro 2).
// Appelée par : afficheCircuit() (Circuit.cpp), estMur() (Circuit.cpp)
// Paramètres: adresse = début du circuit, x (0 à 63), y (0 à 31)
// Retour: vrai si c'est un mur
//***************************************************************
bool lirePixelCircuit(int adresse, int x, int y){
 int octet = EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + x / 8);
 return isBitSet(octet, 7 - (x % 8));
}
