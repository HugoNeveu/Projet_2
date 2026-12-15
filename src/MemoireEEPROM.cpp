//**********************************************************
// MemoireEEPROM.cpp : j'écris mes 2 circuits dans l'EEPROM au premier démarrage, puis je les relis.
// J'écris et je lis l'EEPROM avec EEPROM.write() et EEPROM.read(), comme pour mes records (cours 12 de Micro 1).
// Modif: (5 décembre): nouveau fichier (cours 12 de Micro 1 : la mémoire EEPROM, 4096 octets de 0 à 255)
//**********************************************************
#include <Arduino.h>
#include <EEPROM.h>
#include <bits_manip.h>
#include <MemoireEEPROM.h>
#include <Circuit.h>      // pour HAUTEUR_CIRCUIT
#include <Jeu.h>          // pour ADRESSE_EEPROM_TEMPS et TAILLE_RECORD (mes records)
//***************************************************************
// Je vérifie que l'EEPROM est à moi : ma signature « KART » dans les cases 8 à 11 et la bonne version en 12.
// Une EEPROM neuve contient 0xFF partout, et celle d'une carte déjà utilisée par d'autres élèves
// contient leurs données : dans les deux cas, la signature n'y est pas.
// Paramètres: aucun
// Retour: vrai si l'EEPROM contient ma signature et la bonne version
//***************************************************************
bool eepromPrete(){
 return EEPROM.read(ADR_SIGNATURE) == 'K' && EEPROM.read(ADR_SIGNATURE + 1) == 'A' &&
        EEPROM.read(ADR_SIGNATURE + 2) == 'R' && EEPROM.read(ADR_SIGNATURE + 3) == 'T' &&
        EEPROM.read(ADR_VERSION) == VERSION_EEPROM;
}
//***************************************************************
// Je lis un pixel de circuit. Chaque case de l'EEPROM garde 8 pixels (1 bit par pixel) :
// la case est à début + y * 8 + x / 8, et le pixel est le bit 7 - (x % 8)
// (le pixel de gauche est le bit 7, comme quand j'écris B10000000). Je lis le bit avec isBitSet (cours 3 de Micro 2).
// Paramètres: adresse = début du circuit, x (0 à 63), y (0 à 31)
// Retour: vrai si c'est un mur
//***************************************************************
bool lirePixelCircuit(int adresse, int x, int y){
 int octet = EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + x / 8);
 return isBitSet(octet, 7 - (x % 8));
}
//=================== Modif: (5 décembre): mes circuits, écrits dans l'EEPROM au premier démarrage ===================
// Mes 2 circuits : 1 = mur, 0 = piste. Chaque ligne de 64 pixels est rangée en 8 octets écrits en
// binaire (notation B du cours 3 de Micro 2) : B10000000 = un mur à gauche du groupe de 8 pixels.
// En bool (1 octet par pixel), mes 2 circuits prendraient 4096 octets : trop pour la SRAM (8 Ko, dont
// environ 3 Ko pour la matrice), et toute l'EEPROM. En 8 pixels par case, ils prennent 512 cases d'EEPROM.
// Ces 2 tableaux restent dans le programme : c'est comme ça que mes circuits arrivent jusqu'à l'EEPROM
// de n'importe quelle carte (celle du prof), avec un seul téléversement.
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
// Mon circuit 2 : serpentin de 7 couloirs avec le tunnel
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
//***************************************************************
// Je vérifie un circuit dans l'EEPROM, case par case, et je réécris seulement les cases qui ne sont pas
// bonnes (EEPROM.read() puis EEPROM.write(), cours 12 de Micro 1). Une case déjà bonne n'est pas réécrite :
// je n'use pas l'EEPROM (environ 100 000 écritures par case) et ça ne prend que quelques millisecondes.
// Si le programme d'un autre élève a écrit par-dessus mon circuit, il est réparé au démarrage.
// La case de la ligne y, groupe caseX, est à l'adresse : début + y * 8 + caseX.
// Paramètres: adresse = première case du circuit, niveau = 1 ou 2
// Retour: aucun
//***************************************************************
void ecrireCircuit(int adresse, int niveau){
 for(int y = 0; y < HAUTEUR_CIRCUIT; y++){
   for(int caseX = 0; caseX < OCTETS_PAR_LIGNE; caseX++){
     int octet;
     if(niveau == 1){
       octet = bitmap_Circuit1[y][caseX];
     }
     else{
       octet = bitmap_Circuit2[y][caseX];
     }
     if(EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + caseX) != octet){
       EEPROM.write(adresse + y * OCTETS_PAR_LIGNE + caseX, octet);
     }
   }
 }
}
//***************************************************************
// Modif: (5 décembre): je vérifie qu'un circuit est bien dans l'EEPROM : chaque case doit être égale
// à la case de mon tableau (EEPROM.read(), cours 12 de Micro 1).
// Paramètres: adresse = première case du circuit, niveau = 1 ou 2
// Retour: vrai si toutes les cases du circuit sont bonnes
//***************************************************************
bool circuitBon(int adresse, int niveau){
 for(int y = 0; y < HAUTEUR_CIRCUIT; y++){
   for(int caseX = 0; caseX < OCTETS_PAR_LIGNE; caseX++){
     int octet;
     if(niveau == 1){
       octet = bitmap_Circuit1[y][caseX];
     }
     else{
       octet = bitmap_Circuit2[y][caseX];
     }
     if(EEPROM.read(adresse + y * OCTETS_PAR_LIGNE + caseX) != octet){
       return false;
     }
   }
 }
 return true;
}
// Modif: (5 décembre): vrai si mes 2 circuits sont bons dans l'EEPROM (c'est ce que mon jeu a besoin pour jouer)
bool circuitsBons(){
 return circuitBon(ADR_CIRCUIT1, 1) && circuitBon(ADR_CIRCUIT2, 2);
}
//***************************************************************
// Je prépare l'EEPROM au démarrage (dans setup()). Modif: (5 décembre): la carte du prof a déjà servi
// à d'autres élèves, donc son EEPROM peut contenir leurs données.
//   1) Mes circuits : je les vérifie à CHAQUE démarrage et je répare les cases qui ne sont pas bonnes.
//   2) Mes records : si ma signature n'est pas là, les cases 0 à 7 appartiennent à quelqu'un d'autre
//      (ou sont neuves) : je les remets à 0xFF (= « pas encore de record » pour lireHighScore()).
//      Sinon, je garde mes records.
//   3) J'écris ma signature et la version en dernier (si le courant coupe avant, je recommence au
//      prochain démarrage).
// Paramètres: aucun
// Retour: aucun
//***************************************************************
void preparerEEPROM(){
 ecrireCircuit(ADR_CIRCUIT1, 1);
 ecrireCircuit(ADR_CIRCUIT2, 2);
 if(eepromPrete()){
   return;               // l'EEPROM est déjà à moi : je garde mes records
 }
 for(int adresse = ADRESSE_EEPROM_TEMPS; adresse < ADRESSE_EEPROM_TEMPS + 2 * TAILLE_RECORD; adresse++){
   EEPROM.write(adresse, 0xFF);   // 2 niveaux x 4 cases : aucun record
 }
 EEPROM.write(ADR_VERSION, VERSION_EEPROM);
 EEPROM.write(ADR_SIGNATURE, 'K');
 EEPROM.write(ADR_SIGNATURE + 1, 'A');
 EEPROM.write(ADR_SIGNATURE + 2, 'R');
 EEPROM.write(ADR_SIGNATURE + 3, 'T');
}