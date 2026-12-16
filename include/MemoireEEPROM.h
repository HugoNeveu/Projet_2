#pragma once
#include <Arduino.h>

//**********************************************************
// MemoireEEPROM.h : les 2 circuits (les plus gros bitmaps) sont gardés dans l'EEPROM.
// Les bitmaps de l'auto et les textes restent dans la SRAM.
// Cours 12 (Micro 1) : l'EEPROM du Mega a 4096 octets (une valeur de 0 à 255 par case). Elle garde ses
// valeurs sans courant et quand la carte est reprogrammée (cours 2 de Micro 1).
// Les lectures sont illimitées, les écritures sont limitées (environ 100 000 par case).
//
// preparerEEPROM(), appelée dans setup(), vérifie les circuits à chaque démarrage et réécrit
// seulement les cases qui ne sont pas bonnes. Ensuite, le jeu ne fait que les relire avec
// EEPROM.read(). Un seul téléversement suffit, même sur une carte qui a servi à d'autres élèves.
//**********************************************************
// Plan de l'EEPROM (adresses de 0 à 4095, 1 octet par case)
//   0 à 11     : records (ADRESSE_EEPROM_TEMPS dans Records.h, 6 cases par niveau)
//   16 à 19    : signature « KART » : indique que les records appartiennent à ce jeu
//   20         : version du plan de l'EEPROM
//   64 à 575   : les 2 circuits (256 cases chacun : 1 bit par pixel, 8 pixels par case)
// Une carte déjà utilisée peut contenir n'importe quoi dans son EEPROM. Une signature de
// 4 lettres a très peu de chances de s'y trouver par hasard.

#define ADR_SIGNATURE 16          // 'K' en 16, 'A' en 17, 'R' en 18, 'T' en 19
#define ADR_VERSION 20
#define VERSION_EEPROM 3          // à augmenter si le plan de l'EEPROM change
#define ADR_CIRCUIT1 64
#define ADR_CIRCUIT2 320
#define OCTETS_PAR_LIGNE 8        // 64 pixels / 8 bits = 8 cases par ligne de circuit

bool eepromPrete();              // vrai si l'EEPROM contient la signature KART et la bonne version
void preparerEEPROM();           // remet les circuits (et les records si l'EEPROM n'est pas à ce jeu)
bool circuitsBons();             // vrai si les 512 cases des 2 circuits sont bonnes dans l'EEPROM
bool lirePixelCircuit(int adresse, int x, int y);   // vrai si le pixel (x, y) du circuit est un mur
