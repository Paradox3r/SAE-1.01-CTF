#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"

using namespace std;

void initmat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau)
{
    mat.resize(nbligne);
    for (ligne & i : mat)
    {
        i.resize(nbColumn);
        for (char & val : i)
            val=kEmpty;
    }
    positionJoueur.abscisse = nbColumn-1;
    positionJoueur.ordonnee = 0;
    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne-1;
    mat[positionJoueur.ordonnee][positionJoueur.abscisse]=kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse]=kSymboleArrivee;
}


void moveToken (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup)
{
    switch (tolower(deplacement))
    {
    case 'z':
        if (pos.ordonnee == 0 || mat[pos.ordonnee-1][pos.abscisse] == kMUR)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=kEmpty;
            --pos.ordonnee;
            mat[pos.ordonnee][pos.abscisse]=kSymboleJoueur1;
            ++nbCoup;
        }
        break;
    case 'q':
        if (pos.abscisse == 0 || mat[pos.ordonnee][pos.abscisse-1] == kMUR)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=kEmpty;
            --pos.abscisse;
            mat[pos.ordonnee][pos.abscisse]=kSymboleJoueur1;
            ++nbCoup;
        }
        break;
    case 's':showmatrice2D(mat);
        if (pos.ordonnee+1 >= mat.size() || mat[pos.ordonnee+1][pos.abscisse] == kMUR)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=kEmpty;
            ++pos.ordonnee;
            mat[pos.ordonnee][pos.abscisse]=kSymboleJoueur1;
            ++nbCoup;
        }
        break;
    case 'd':
        if (pos.abscisse+1 >= mat[0].size() || mat[pos.ordonnee][pos.abscisse+1]== kMUR)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=kEmpty;
            ++pos.abscisse;
            mat[pos.ordonnee][pos.abscisse]=kSymboleJoueur1;
            ++nbCoup;
        }
        break;
    }
}


// Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}


void ppal(matrice2D & mat, const unsigned & nbligne, const unsigned & nbcolonne,
          position & joueur, position & drapeau, ushort & nbcoup)
{
    nbcoup = 0;
    genererLabyrinthe(mat, nbligne, nbcolonne, joueur, drapeau);
    showmatrice2D(mat);
    while(!(joueur == drapeau))
    {

        char mouv;
        cout << "Saisissez un mouvement" << endl;
        mouv =getch();
        clearScreen();
        moveToken(mat, mouv, joueur, nbcoup);
        showmatrice2D(mat);
    }
    sonGagnant();
    cout << "Vous avez gagner en " << nbcoup << " coups !"<< endl;
}
