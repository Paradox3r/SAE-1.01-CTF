/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Constantes utilisées par le main.
*/
#include "affichage.h"
#include "constantes.h"
using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

void afficherLabyrinthe(const matrice2D& labyrinthe) {
    for (const ligne& uneLigne : labyrinthe) {
        for (char cellule : uneLigne) {
            cout << cellule << ' ';
        }
        cout << '\n';
    }
}

void showmatrice2D (const matrice2D & mat)
{
    string limite (mat[0].size()*2, '-');
    cout << ' ' <<  limite << endl;
    for (const ligne & i : mat)
    {
        cout << '|';
        for (const char & val : i)
        {
            if (val == kSymboleJoueur1)
                couleur(KRouge);
            else if (val == kSymboleArrivee)
                couleur(KBleu);
            else if (val == MUR)
                couleur(KMagenta);
            else if (val== kEmpty)
                couleur(KCyan);
            cout << val << ' ';
            couleur(KReset);
        }
        cout << '|' << endl;
    }
    cout << ' ' << limite << endl;
}

