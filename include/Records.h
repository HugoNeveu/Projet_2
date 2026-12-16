#pragma once
#include <Arduino.h>

//**********************************************************
// Records.h : records gardés dans l'EEPROM et écran du record.
// Pour chaque niveau, 6 cases : tours (2 octets), coins (2 octets)
// et temps en secondes (2 octets). Niveau 1 = cases 0 à 5,
// niveau 2 = cases 6 à 11. Les fonctions sont définies dans Records.cpp.
//**********************************************************

#define ADRESSE_EEPROM_TEMPS 0     // adresse de départ des records dans l'EEPROM
#define TAILLE_RECORD 6            // nombre de cases EEPROM par niveau

void afficheRecord(int niveau, bool recordBattu);
int lireHighScore(int adresse);
void ecrireHighScore(int adresse, int score);
