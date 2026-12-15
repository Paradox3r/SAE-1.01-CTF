/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Contient les types perso et les structs
 */



#ifndef TYPE_H
#define TYPE_H
#include <map>
#include <vector>
#include "constantes.h"
typedef std::vector <char> ligne; // un type représentant une ligne de la grille
typedef std::vector <ligne> matrice2D; // un type représentant la grille
struct position {
    unsigned abscisse;
    unsigned ordonnee;

    bool operator == (const position & autre) const
    {
        return (abscisse == autre.abscisse) && (ordonnee == autre.ordonnee);
    }
}; // un type représentant une coordonnée dans la grille

//struct pour les paramètres
struct parametres {
    char toucheHaut   = kToucheHautDefaut;
    char toucheBas    = kToucheBasDefaut;
    char toucheGauche = kToucheGaucheDefaut;
    char toucheDroite = kToucheDroiteDefaut;

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMUR;
    char symboleVide    = kEmpty;

    unsigned couleurJoueur  = KRouge;
    unsigned couleurDrapeau = KBleu;
    unsigned couleurMur     = KMagenta;
};

struct score {
    std::string pseudo;
    unsigned nbCoups;
    std::string niveau; // ex: "niveau1.yaml" ou "Aleatoire 11x11"
};

#endif // TYPE_H
