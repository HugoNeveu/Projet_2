#include <Boutons.h>
#include <Etats.h>
#include <arduino.h>
#include <MOMO_RGB_Matrix.h>
#include <Triche.h>
#include <Jeu.h>
#include <bits_manip.h>

extern MOMO_RGB_Matrix matrix;
extern int choixDuNiveau; 

bool triche_active = false;
//#define bH PC2
//#define bBAS PC7
//#define bG PC1
//#define bD PC3
void code_triche(){
    if(appuiB && appuiA){
        if(etatMachine == Menu)
        etatMachine = Triche;
    }
}


void etat_triche(){
    matrix.fillScreen(matrix.Color888(0, 0, 0));
    matrix.setCursor(TRICHE_X, TRICHE_Y);
    matrix.setTextColor(matrix.Color888(255, 0, 0));
    matrix.setTextSize(1);
    matrix.print("Triche:");
    if(triche_active == false){
        matrix.print("ON");
        triche_active = true;

        matrix.setCursor(NITRO_X, NITRO_Y);
        matrix.setTextColor(matrix.Color888(255, 0, 255));
        matrix.print("Nitro: ");
        matrix.print("inf");

        matrix.setCursor(VIE_X, VIE_Y);
        matrix.setTextColor(matrix.Color888(0, 255, 255));
        matrix.print("Vie: ");
        matrix.print("inf");

    }else{
        matrix.print("OFF");
        triche_active = false;

        matrix.setCursor(NITRO_X, NITRO_Y);
        matrix.setTextColor(matrix.Color888(255, 0, 255));
        matrix.print("Nitro: ");
        matrix.print("3");

        matrix.setCursor(VIE_X, VIE_Y);
        matrix.setTextColor(matrix.Color888(0, 255, 255));
        matrix.print("Vie: ");
        if(choixDuNiveau == 1){
            matrix.print(VIES_NIVEAU_1);
        }else{
            matrix.print(VIES_NIVEAU_2);
        }
    }
    delay(2500);
    matrix.fillScreen(matrix.Color888(0, 0, 0));
    etatMachine = Menu;
}