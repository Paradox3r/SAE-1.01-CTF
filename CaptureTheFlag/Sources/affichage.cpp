/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Fonction pour l'affichage.
*/
#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"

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

void showmatrice2D (const matrice2D & mat, parametres & params)
{
    string limite (mat[0].size(), '-');
    cout << limite << endl;
    for (const ligne & i : mat)
    {
        cout << '|';
        for (const char & val : i)
        {
            if (val == params.symboleJoueur1)
                couleur(KRouge);
            else if (val == params.symboleJoueur2)
                couleur(KVert);
            else if (val == params.symboleDrapeau)
                couleur(KBleu);
            else if (val == params.symboleMur)
                couleur(KMagenta);
            else if (val== params.symboleVide)
                couleur(KCyan);
            cout << val ;
            couleur(KReset);
        }
        cout << '|' << endl;
    }
    cout << limite << endl;
}

void afficherScores(const vector<score> & scores)
{
    cout << "===== TOP 10 =====" << endl;

    for (unsigned i = 0; i < scores.size(); i++)
    {
        cout << i + 1 << ". "
             << scores[i].pseudo << " : "
             << scores[i].nbCoups << " coups"
             << endl;
    }
}
