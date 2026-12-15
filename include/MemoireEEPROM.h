#pragma once
#include <Arduino.h>
//**********************************************************
// MemoireEEPROM.h : mes 2 circuits (les plus gros bitmaps) sont dans l'EEPROM.
// Le reste (les bitmaps de l'auto, mes textes) reste dans la SRAM.
// Cours 12 (Micro 1) : l'EEPROM du Mega a 4096 octets (une valeur de 0 à 255 par case). Elle garde ses
// valeurs même sans courant et quand je reprogramme la carte (cours 2 de Micro 1).
// Les lectures sont illimitées, les écritures sont limitées (100 000 par case).
//
// Modif: (5 décembre): mon jeu écrit lui-même les circuits dans l'EEPROM avec preparerEEPROM() dans setup() :
// à chaque démarrage, il vérifie mes circuits et répare seulement les cases qui ne sont pas bonnes.
// Ensuite, il ne fait que les relire avec EEPROM.read(). Un seul téléversement suffit, même sur la carte
// du prof qui a servi à d'autres élèves.
// Modif: (5 décembre): nouveau fichier
// Modif: (5 décembre): seulement les circuits dans l'EEPROM (l'auto et les textes sont revenus dans la SRAM)
//**********************************************************
// Plan de mon EEPROM (adresses de 0 à 4095, 1 octet par case)
//   0 à 7      : mes records (ADRESSE_EEPROM_TEMPS dans Jeu.h, 4 cases par niveau)
//   8 à 11     : ma signature « KART » : elle me dit que les records sont les miens
//   12         : version de mon plan d'EEPROM
//   64 à 575   : mes 2 circuits (256 cases chacun : 1 bit par pixel, 8 pixels par case)
// Modif: (5 décembre): la carte du prof a déjà servi à d'autres élèves : son EEPROM peut contenir
// n'importe quoi. Une signature de 4 lettres a très peu de chances d'y être par hasard.
#define ADR_SIGNATURE 8           // 'K' en 8, 'A' en 9, 'R' en 10, 'T' en 11
#define ADR_VERSION 12
#define VERSION_EEPROM 2          // je l'augmente si je change le plan de l'EEPROM
#define ADR_CIRCUIT1 64
#define ADR_CIRCUIT2 320
#define OCTETS_PAR_LIGNE 8        // 64 pixels / 8 bits = 8 cases par ligne de circuit
bool eepromPrete();              // vrai si l'EEPROM contient ma signature KART et la bonne version
void preparerEEPROM();           // Modif: (5 décembre): remet mes circuits (et mes records si l'EEPROM n'est pas à moi)
bool circuitsBons();             // Modif: (5 décembre): vrai si les 512 cases de mes circuits sont bonnes dans l'EEPROM
bool lirePixelCircuit(int adresse, int x, int y);