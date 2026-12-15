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

using namespace std;
using namespace sf;

int main() {
    position Joueur;
    position Drapeau;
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
    ppal(mat, nbLignes, nbColonnes, Joueur, Drapeau, nbCoup, "test");


    return 0;
}
