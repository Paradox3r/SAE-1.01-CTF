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

bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes) {
    return (ordonnee > 0 && ordonnee < static_cast<int>(nbLignes) - 1 &&
            abscisse > 0 && abscisse < static_cast<int>(nbColonnes) - 1);
}

void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & joueur, position & drapeau) {
    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, kMUR));

    // Moteur aléatoire standard
    random_device generateurMateriel;
    mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = kEmpty;

    std::stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == kMUR) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = kEmpty;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                labyrinthe[suivante.ordonnee][suivante.abscisse] = kEmpty;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }

    // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
    labyrinthe[0][1] = kSymboleJoueur1;
    joueur.abscisse = 1;
    joueur.ordonnee = 0;

    // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == kEmpty) {
            labyrinthe[nbLignes - 1][col] = kSymboleArrivee;
            drapeau.abscisse = col;
            drapeau.ordonnee = nbLignes-1;
            break;
        }
    }
}

bool initJeuFichier (const string & nomFichier, matrice2D & mat, position & posJoueur,
                    position & posDrapeau, position & posLumiere, vector<gardes> & LG, vector<position> & pieges, const parametres & params)
{
    ifstream fichier(nomFichier);

    if (!fichier.is_open())
        return false;

    string ligne;

    unsigned nbLignes;
    unsigned nbColonnes;
    position cle; // creation de la cle
    position porte; // creation de la porte
    // Lecture du nombre de lignes
    getline(fichier, ligne);
    nbLignes = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture du nombre de colonnes
    getline(fichier, ligne);
    nbColonnes = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du joueur
    getline(fichier, ligne); // joueur:

    getline(fichier, ligne); // ordonnee
    posJoueur.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posJoueur.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du drapeau
    getline(fichier, ligne); // drapeau:

    getline(fichier, ligne); // ordonnee
    posDrapeau.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posDrapeau.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position de l'interrupteur
    getline(fichier, ligne); // lumiere:

    getline(fichier, ligne); // ordonnee
    posLumiere.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posLumiere.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // cle si elle existe
    if (ligne.find("cle") != string::npos)
    {
        getline(fichier, ligne); // premier "ordonnee:"
        cle.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

        getline(fichier, ligne);
        cle.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

        // Lecture de la position de la porte
        getline(fichier, ligne); // porte:

        getline(fichier, ligne); // ordonnee
        porte.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

        getline(fichier, ligne); // abscisse
        porte.abscisse = stoi(ligne.substr(ligne.find(':') + 1));
    }

    getline(fichier, ligne); // pieges si il existe
    if (ligne.find("pieges") != string::npos)
        getline(fichier, ligne); // premier "ordonnee:"

    while (ligne.find("ordonnee") != string::npos) {
        position piege; // on créé un nouveau piege vide à chaque tour

        piege.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

        getline(fichier, ligne);
        piege.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

        pieges.push_back(piege); // la taille augmente de 1 pour le prochain piege
        getline(fichier, ligne); // soit piege suivant soit "gardes"
    }
    
    //Lecture des gardes
    
    listeGardes.clear();
    
    if (ligne.find("gardes") != string::npos)
        getline(fichier, ligne); // premier "niveau:"

    while (ligne.find("niveau") != string::npos) {
        gardes garde; // on créé un nouveau garde vide à chaque tour
        garde.nivGarde = stoi(ligne.substr(ligne.find(':') + 1));

        getline(fichier, ligne);
        garde.posGarde.abscisse = stoi(ligne.substr(ligne.find(':') + 1)); // à inverser avec les ordonnées

        getline(fichier, ligne);
        garde.posGarde.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

        getline(fichier, ligne);
        garde.direction = ligne.substr(ligne.find(':') + 2);

        listeGardes.push_back(garde); // la taille augmente de 1 pour le prochain garde
        getline(fichier, ligne); // soit garde suivant soit "grille:"
    }

    // Lecture de la grille

    mat.resize(nbLignes);

    for (unsigned i = 0; i < nbLignes; ++i)
    {
        getline(fichier, ligne);

        mat[i].resize(nbColonnes);

        for (unsigned j = 0; j < nbColonnes; ++j)
        {
            if (ligne[j] == '#')
                mat[i][j] = params.symboleMur;
            else
                mat[i][j] = params.symboleVide;
        }
    }

    // Placement des objets
    mat[posJoueur.ordonnee][posJoueur.abscisse]
        = params.symboleJoueur1;

    mat[posDrapeau.ordonnee][posDrapeau.abscisse]
        = params.symboleDrapeau;

    mat[posLumiere.ordonnee][posLumiere.abscisse]
        = params.symboleLumiere;

    mat[cle.ordonnee][cle.abscisse]
        = params.symboleCle;

    mat[porte.ordonnee][porte.abscisse]
        = params.symbolePorte;

    fichier.close();

    return true;
}

bool initJeuFichier2J (const string & nomFichier, matrice2D & mat, position & posJoueur1, position & posJoueur2,
                    position & posDrapeau1, position & posDrapeau2, const parametres & params)
{
    ifstream fichier(nomFichier);

    if (!fichier.is_open())
        return false;

    string ligne;

    unsigned nbLignes;
    unsigned nbColonnes;

    // Lecture du nombre de lignes
    getline(fichier, ligne);
    nbLignes = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture du nombre de colonnes
    getline(fichier, ligne);
    nbColonnes = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du joueur1
    getline(fichier, ligne); // joueur1:

    getline(fichier, ligne); // ordonnee
    posJoueur1.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posJoueur1.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du joueur2
    getline(fichier, ligne); // joueur2:

    getline(fichier, ligne); // ordonnee
    posJoueur2.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posJoueur2.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du drapeau1
    getline(fichier, ligne); // drapeau1:

    getline(fichier, ligne); // ordonnee
    posDrapeau1.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posDrapeau1.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la position du drapeau2
    getline(fichier, ligne); // drapeau2:

    getline(fichier, ligne); // ordonnee
    posDrapeau2.ordonnee = stoi(ligne.substr(ligne.find(':') + 1));

    getline(fichier, ligne); // abscisse
    posDrapeau2.abscisse = stoi(ligne.substr(ligne.find(':') + 1));

    // Lecture de la grille
    getline(fichier, ligne); // grille:

    mat.resize(nbLignes);

    for (unsigned i = 0; i < nbLignes; ++i)
    {
        getline(fichier, ligne);

        mat[i].resize(nbColonnes);

        for (unsigned j = 0; j < nbColonnes; ++j)
        {
            if (ligne[j] == '#')
                mat[i][j] = params.symboleMur;
            else
                mat[i][j] = params.symboleVide;
        }
    }

    // Placement des joueurs et drapeaux
    mat[posJoueur1.ordonnee][posJoueur1.abscisse]
        = params.symboleJoueur1;

    mat[posJoueur2.ordonnee][posJoueur2.abscisse]
        = params.symboleJoueur2;

    mat[posDrapeau1.ordonnee][posDrapeau1.abscisse]
        = params.symboleDrapeau;

    mat[posDrapeau2.ordonnee][posDrapeau2.abscisse]
        = params.symboleDrapeau;

    fichier.close();

    return true;
}
