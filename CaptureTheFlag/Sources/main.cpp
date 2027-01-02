/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief TP10.
*/
//les bibliothèques du C++ ici
#include <iostream>
#include <cmath>
#include <cstdint>
#include <stack>
#include <algorithm>
#include <random>
#include <termios.h>
#include <unistd.h>
//les bibliothèques du C ici

//les bibliothèques maison ici
#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"
#include "animation.h"
using namespace std;
using namespace sf;

int main() {
    srand(time(nullptr)); // change le hasard à chaque partie
    position Joueur1;
    position Joueur2;
    position Drapeau1;
    position Drapeau2;
    matrice2D mat;
    ushort nbCoup;
    unsigned nbLignes = 0;
    unsigned nbColonnes = 0;
    // Source Monsieur Casali
    cout << "Entrez le nombre de lignes (minimum 5) : ";
    cin >> nbLignes;

    cout << "Entrez le nombre de colonnes (minimum 5) : ";
    cin >> nbColonnes;

    if (nbLignes < 5) nbLignes = 5;
    if (nbColonnes < 5) nbColonnes = 5;

    if (nbLignes % 2 == 0) {
        ++nbLignes;
        cout << "(Ajustement a " << nbLignes << " lignes pour un cadre regulier)\n";
    }
    if (nbColonnes % 2 == 0) {
        ++nbColonnes;
        cout << "(Ajustement a " << nbColonnes << " colonnes pour un cadre regulier)\n";
    }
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
    //course2J(mat,"/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/Levels/course3.yaml",
            // Joueur1, Joueur2, Drapeau1, Drapeau2, " ");
    //aleatoire(mat, nbLignes, nbColonnes, Joueur1, Drapeau1, nbCoup, " ");
    chargerNiveau("/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/Levels/niveau1.yaml",mat,Joueur1,Drapeau1,nbCoup," ");


    return 0;
}
