Jeu de course de kart sur une matrice LED RGB 64x32 avec un Arduino Mega 2560 (PlatformIO, C++).
Projet 2 du cours Microcontrôleurs 2 — Collège Montmorency.
But : ramasser 20 coins (jaunes) en faisant le moins de tours possible, en évitant les
obstacles (rouges) qui font perdre une vie.
Niveaux
Niveau 1 — circuit rectangulaire à piste large, sens horaire, 5 vies.
Niveau 2 — serpentin de 7 couloirs avec un tunnel qui ferme la boucle, 3 vies.
Le record de chaque niveau (moins de tours, puis moins de temps) est gardé dans l'EEPROM.
Contrôles
Menu Course
Encodeur changer d'écran Flèches direction
Bouton encodeur ouvrir / jouer A (tenu) avancer
Flèches choisir niveau ou couleur B (tenu) freiner
A / C confirmer / retour A + C nitro (3 s)
Potentiomètre couleur de la voiture Bouton encodeur abandon
B tenu + A triche (nitro et vies infinis)
Matériel
Arduino Mega 2560 et matrice MOMO_RGB_Matrix 64x32
7 boutons sur le port C, encodeur rotatif (PE5, PE3, bouton PG5), potentiomètre (A6)
3 DEL RGB (PG0-PG2, PL2-PL7) : vies et décompte 3-2-1
Code
Fichier
Rôle
main.cpp / Etats.h
machine à états (setup(), loop())
Menu
écrans du menu, du niveau et de la couleur
Boutons
boutons (fronts, anti-rebond) et encodeur (interruption)
Jeu
boucle de jeu, tours, tunnel, fin de partie
Voiture / Circuit
classes : déplacement, nitro, murs, sens de la course
Obstacle / Jeton / Objets
objets aléatoires et collisions
HUD / DEL
informations de la partie, vies et décompte
Records / MemoireEEPROM
records et circuits dans l'EEPROM
Chrono
chrono de la course avec le Timer3 (1 interruption par seconde)
Triche
code de triche et animation
Les règles du jeu (vies, coins, temps, vitesses) sont des #define, surtout dans Jeu.h, Voiture.h et Objets.h.

Par: Hugo Neveu et Androot Jemilraj
