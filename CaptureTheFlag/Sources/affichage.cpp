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
void visionClair (const matrice2D & mat, position & joueur, parametres & params)
{
    string limite(mat[0].size(), '-');
    cout << limite << endl;
    for (size_t y = 0; y < mat.size(); ++y)
    {
        cout << '|';

        for (size_t x = 0; x < mat[y].size(); ++x)
        {
            char val = params.symboleVide; //valeur par defaut si non visible

            int dx = x - joueur.abscisse;
            int dy = y - joueur.ordonnee;

            // Distance maximale de 5 cases
            if (dx * dx + dy * dy <= 25)
            {
                bool visible = true;

                // Vérification des murs entre le joueur et la case
                for (int i = 1; i < 5; ++i)
                {
                    unsigned xm = joueur.abscisse + dx * i / 5;
                    unsigned ym = joueur.ordonnee + dy * i / 5;

                    if (mat[ym][xm] == params.symboleMur)
                        visible = false;
                }

                if (visible)
                    val = mat[y][x];
            }

            // Affichage de la valeur
            if (val == params.symboleJoueur1)
                couleur(params.couleurJoueur1);
            else if (val == params.symboleJoueur2)
                couleur(params.couleurJoueur2);
            else if (val == params.symboleDrapeau)
                couleur(params.couleurDrapeau);
            else if (val == params.symboleLumiere)
                couleur(params.couleurLumiere);
            else if (val == params.symboleMur)
                couleur(params.couleurMur);
            else if (val== params.symboleCle)
                couleur(params.couleurCle);
            else if (val== params.symbolePorte)
                couleur(params.couleurPorte);
            else
                couleur(params.couleurVide);

            cout << val;
            couleur(KReset);
        }

        cout << '|' << endl;
    }

    cout << limite << endl;
}


void visionSombre (const matrice2D & mat, position & joueur, parametres & params)
{
    string limite(mat[0].size(), '-');
    cout << limite << endl;
    for (size_t y = 0; y < mat.size(); ++y)
    {
        cout << '|';

        for (size_t x = 0; x < mat[y].size(); ++x)
        {
            char val = params.symboleVide; //valeur par defaut si non visible

            int dx = x - joueur.abscisse;
            int dy = y - joueur.ordonnee;

            // Distance maximale de 2 cases
            if (dx * dx + dy * dy <= 4)
            {
                bool visible = true;

                // Vérification des murs entre le joueur et la case
                for (int i = 1; i < 2; ++i)
                {
                    unsigned xm = joueur.abscisse + dx * i / 2;
                    unsigned ym = joueur.ordonnee + dy * i / 2;

                    if (mat[ym][xm] == params.symboleMur)
                        visible = false;
                }

                if (visible)
                    val = mat[y][x];
            }

            // Affichage de la valeur
            if (val == params.symboleJoueur1)
                couleur(params.couleurJoueur1);
            else if (val == params.symboleJoueur2)
                couleur(params.couleurJoueur2);
            else if (val == params.symboleDrapeau)
                couleur(params.couleurDrapeau);
            else if (val == params.symboleLumiere)
                couleur(params.couleurLumiere);
            else if (val == params.symboleMur)
                couleur(params.couleurMur);
            else if (val== params.symboleCle)
                couleur(params.couleurCle);
            else if (val== params.symbolePorte)
                couleur(params.couleurPorte);
            else
                couleur(params.couleurVide);

            cout << val;
            couleur(KReset);
        }

        cout << '|' << endl;
    }

    cout << limite << endl;
}


void afficherScores(const vector<score> & scores)
{
    cout << "===== TOP 10 =====" << endl;

    for (size_t i = 0; i < scores.size(); ++i)
    {
        cout << i + 1 << ". "
             << scores[i].pseudo << " : "
             << scores[i].nbCoups << " coups"
             << endl;
    }
}
