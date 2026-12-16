#pragma once
#include <Arduino.h>

//**********************************************************
// DEL.h : les 3 DEL RGB (ports G et L) qui montrent les vies et le
// décompte du départ. Les fonctions sont définies dans DEL.cpp.
//**********************************************************

// Broches des 3 DEL RGB (bits des ports G et L)
#define DELR1 PG2
#define DELG1 PG1
#define DELB1 PG0
#define DELR2 PL7
#define DELG2 PL6
#define DELB2 PL5
#define DELR3 PL4
#define DELG3 PL3
#define DELB3 PL2

void afficheViesDEL(int nbVies);
void afficheDecompteDEL(int chiffre);
