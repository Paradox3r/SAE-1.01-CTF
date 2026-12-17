/**
 * ANIMATION DU DEMARAGE DU JEU
 * LOGO ASCII
 */

//les bibliothèques du C++ ici
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
//les bibliothèques du C ici

//les bibliothèques maison ici
#include "myvect.h"
#include "mystring.h"
#include "constantes.h"
#include "affichage.h"

using namespace std;

// Gestion des couleurs
void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

// FONCTIONS:

//faire des pause de x ms
void pause(int ms)
{
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// afficher 3 logos cotes à cote ligne par ligne
void afficherLogo(const BigL& l1, const BigL& l2, const BigL& l3, int delais)
{
    //cout << kHome << kRouge;
    couleur(KRouge);
    couleur(KGras);
    for (int i = 0; i < kNBlignes; i++){
        cout << '\t'<< '\t' <<'\t' << l1[i] << l2[i] << l3[i] << endl;
        pause(delais);
    }
    couleur(KReset);
}



void transformationLogo(int i, BigL& d2, BigL& d3){
    int c2 = kOrdre[i]; // case du logo 2
    int c3 = kOrdre[kNbCases - 1 - i]; // case du logo 3 (liste lue a l'envers)

    int y2 = c2 / kLargeur; // ligne
    int x2 = c2 % kLargeur; // colonne
    int y3 = c3 / kLargeur;
    int x3 = c3 % kLargeur;

    d2[y2][x2] = kClettre[y2][x2]; // transforamtion d'un caractère du 1er logo '+'
    d3[y3][x3] = kClettre[y3][x3]; // transforamtion d'un caractère du 2eme logo '+'
}

// affiche le menu (meme principe que afficherLogo)
void afficherMenu()
{
    //cout << kCurseurHG;
    couleur(KCyan);                       // tout le cadre en cyan
    for (size_t i = 0; i < kMenu.size(); i++){
        pause(50);
        cout << kMenu[i] << endl;
    }
    couleur(KReset);
    couleur(KGras);
    cout << "VOTRE CHOIX: ";
    couleur(KRouge);
}


//MAIN
int main() {
    // OUVRE IMAGE + Set le terminal de la dimension qu'il nous faut
    cout << "\033[8;100;102t";
    system("firefox --kiosk testimage.jpg &");
    cout << kEffacer, kCurseurHG; // écran propre, curseur top left

    // Phase 1: apparition ligne par ligne (ton code)
    afficherLogo(kClettre, kPlus, kPlus, 80);

    // Phase 2: les + deviennent des C
    BigL d2 = kPlus; // copies modifiables
    BigL d3 = kPlus;
    cout << kCacherCurseur;
    pause(50);
    // Phase 3: animation transformation des logos +
    for (int i = 0; i < kNbCases; i++) {
        cout << kCurseurHG;
        transformationLogo(i, d2, d3);
        afficherLogo(kClettre, d2, d3, 0);
        pause(10);
    }
    // Phase 4: mini animation du titre
    for (int i = 0; i < kTitre.size()+1; i++){
        cout << kCurseurHG;
        afficherLogo(kClettre, d2, d3, 0);
        couleur(KBleu);
        pause(80);
        couleur(KGras);
        couleur(KSouligne);
        cout << '\t' << '\t' << '\t' << '\t' << kTitre.substr(0, i);
        couleur(KReset);
        couleur(KRouge);
    }
    cout << '\n';
    cout << '\n';
    afficherMenu();
    cout << kMontrerCurseur;
    return 0;
}