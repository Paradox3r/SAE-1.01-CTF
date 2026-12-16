#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"
#include <fstream>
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


void moveToken (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup, parametres & params)
{
    switch (tolower(deplacement))
    {
    case 'z':
        if (pos.ordonnee == 0 || mat[pos.ordonnee-1][pos.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            --pos.ordonnee;
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
            ++nbCoup;
        }
        break;
    case 'q':
        if (pos.abscisse == 0 || mat[pos.ordonnee][pos.abscisse-1] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            --pos.abscisse;
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
            ++nbCoup;
        }
        break;
    case 's':
        if (pos.ordonnee+1 >= mat.size() || mat[pos.ordonnee+1][pos.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            ++pos.ordonnee;
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
            ++nbCoup;
        }
        break;
    case 'd':
        if (pos.abscisse+1 >= mat[0].size() || mat[pos.ordonnee][pos.abscisse+1]== params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            ++pos.abscisse;
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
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

map<string, char> chargerConfigYAML (const string & nomFichier, const map<string, char> & configDefaut)
{

    ifstream fConfig (nomFichier);
    if (!fConfig.is_open())
        return configDefaut;
    map<string, char> config;
    string ligne;
    while (getline(fConfig, ligne))
    {
        size_t pos = ligne.find(':');
        string cle = ligne.substr(0, pos);
        char touche = ligne[pos + 2];
        config.insert({cle, touche});
    }
    fConfig.close();
    return config;

}

void initParams (parametres & params, const string & nomFichierConfig)
{
    map<string, char> para = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    params.toucheHaut = para["toucheHaut"];
    params.toucheBas = para["toucheBas"];
    params.toucheDroite = para["toucheDroite"];
    params.toucheGauche = para["toucheGauche"];
    params.symboleJoueur1 = para["symboleJoueur1"];
    params.symboleDrapeau = para["symboleDrapeau"];
    params.symboleMur = para["symboleMur"];
    params.symboleVide = para["symboleVide"];
}

void ppal(matrice2D & mat, const unsigned & nbligne, const unsigned & nbcolonne,
          position & joueur, position & drapeau, ushort & nbcoup, const string & nomFichierConfig)
{
    nbcoup = 0;
    parametres params;
    if(nomFichierConfig!= " ")
        initParams(params, nomFichierConfig);
    genererLabyrinthe(mat, nbligne, nbcolonne, joueur, drapeau);
    showmatrice2D(mat, params);
    while(!(joueur == drapeau))
    {

        char mouv;
        cout << "Saisissez un mouvement" << endl;
        mouv =getch();
        clearScreen();
        moveToken(mat, mouv, joueur, nbcoup, params);
        showmatrice2D(mat, params);
    }
    sonGagnant();
    cout << "Vous avez gagner en " << nbcoup << " coups !"<< endl;
}
