/**
 * @date Janvier 2027
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Menu principal et lancement des modes de jeu.
 * @note Organisation et code réalisés avec l'aide d'une IA (Claude, Anthropic),
 *       sauf afficherMenu et demanderDimensions, déplacées depuis animation.cpp et main.cpp.
*/

//les bibliothèques du C++ ici
#include <iostream>
#include <fstream>
#include <string>

//les bibliothèques maison ici
#include "constantes.h"
#include "type.h"
#include "affichage.h"
#include "animation.h"
#include "jeu.h"
#include "menu.h"
using namespace std;

// ============================================================
//  AFFICHAGE
// ============================================================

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

// ============================================================
//  OUTILS DU MENU (utilisés seulement dans ce fichier)
// ============================================================

// lit une ligne au clavier et renvoie son premier caractère
// (ligne vide : ' ', plus rien à lire : '0' pour quitter)
char lireChoix()
{
    string saisie;
    if (!getline(cin, saisie))
        return '0';
    if (saisie.empty())
        return ' ';
    return saisie[0];
}

// laisse le temps de lire l'écran avant de revenir au menu
void attendreEntree()
{
    cout << endl << "Appuyez sur Entree pour revenir au menu";
    string saisie;
    getline(cin, saisie);
}

// cherche un fichier du projet, que le jeu soit lancé depuis CaptureTheFlag
// ou depuis le dossier build de Qt Creator. Renvoie "" s'il est introuvable
string trouverFichier(const string & nom)
{
    const vector<string> dossiers = {"", "../", "../../"};
    for (const string & dossier : dossiers)
    {
        ifstream fichier(dossier + nom);
        if (fichier.is_open())
            return dossier + nom;
    }
    cout << "Fichier introuvable : " << nom << endl;
    return "";
}

// demande la taille du labyrinthe (code venant du main)
void demanderDimensions(unsigned & nbLignes, unsigned & nbColonnes)
{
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
}

// ============================================================
//  UNE FONCTION PAR CHOIX DU MENU
// ============================================================

// [1] course à deux joueurs
void lancerCourse()
{
    cout << "Quelle course (1, 2 ou 3) ? ";
    char numero = lireChoix();
    if (numero < '1' || numero > '3')
    {
        cout << "Cette course n'existe pas" << endl;
        return;
    }

    string niveau = trouverFichier(string("Levels/course") + numero + ".yaml");
    if (niveau == "")
        return;

    matrice2D mat;
    position Joueur1;
    position Joueur2;
    position Drapeau1;
    position Drapeau2;
    course2J(mat, niveau, Joueur1, Joueur2, Drapeau1, Drapeau2, " ");
}

// [2] campagne : niveau 1 pour l'instant, comme dans l'ancien main
void lancerCampagne()
{
    string niveau = trouverFichier("Levels/niveau1.yaml");
    if (niveau == "")
        return;

    matrice2D mat;
    position Joueur1;
    position Drapeau1;
    ushort nbCoup;
    chargerNiveau(niveau, mat, Joueur1, Drapeau1, nbCoup, " ");
}

// [3] labyrinthe aléatoire
// A activer quand aleatoire aura les mêmes paramètres dans jeu.h et dans jeu.cpp :
// enlever le cout et les // devant les lignes en dessous
void lancerLabyrintheInfini()
{
    cout << "Mode bientot disponible" << endl;
    //matrice2D mat;
    //position Joueur1;
    //position Drapeau1;
    //ushort nbCoup;
    //unsigned nbLignes = 0;
    //unsigned nbColonnes = 0;
    //demanderDimensions(nbLignes, nbColonnes);
    //aleatoire(mat, nbLignes, nbColonnes, Joueur1, Drapeau1, nbCoup, " ");
}

// [4] affiche le contenu de regles.txt
void afficherRegles()
{
    string nom = trouverFichier("regles.txt");
    if (nom == "")
        return;

    ifstream fichier(nom);
    string uneLigne;
    bool vide = true;
    while (getline(fichier, uneLigne))
    {
        cout << uneLigne << endl;
        vide = false;
    }
    if (vide)
        cout << "Les regles ne sont pas encore ecrites" << endl;
}

// [5] montre les touches (les modifier n'est pas encore possible)
void menuParametres()
{
    parametres params;
    cout << "            Haut  Bas  Gauche  Droite" << endl;
    cout << "Joueur 1 :   " << params.toucheHautJ1 << "     " << params.toucheBasJ1
         << "     " << params.toucheGaucheJ1 << "       " << params.toucheDroiteJ1 << endl;
    cout << "Joueur 2 :   " << params.toucheHautJ2 << "     " << params.toucheBasJ2
         << "     " << params.toucheGaucheJ2 << "       " << params.toucheDroiteJ2 << endl;
}

// ============================================================
//  MENU PRINCIPAL
// ============================================================

// Le menu appelle le jeu, jamais l'inverse : quand une partie finit,
// sa fonction se termine et la boucle réaffiche le menu
void menuPrincipal()
{
    char choix = ' ';
    while (choix != '0')
    {
        cout << "[0] Quitter" << endl;
        afficherMenu();
        choix = lireChoix();
        couleur(KReset); // afficherMenu laisse le texte en rouge
        clearScreen();

        switch (choix)
        {
        case '1':
            lancerCourse();
            break;
        case '2':
            lancerCampagne();
            break;
        case '3':
            lancerLabyrintheInfini();
            break;
        case '4':
            afficherRegles();
            break;
        case '5':
            menuParametres();
            break;
        case '0':
            cout << "A bientot !" << endl;
            break;
        default:
            cout << "Choix invalide" << endl;
        }

        if (choix != '0')
        {
            attendreEntree();
            clearScreen();
        }
    }
}
