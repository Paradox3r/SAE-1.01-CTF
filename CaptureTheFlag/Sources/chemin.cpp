#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"
#include <cstdlib>

using namespace std;

void deplacementGarde(matrice2D & mat, const position & destination, position & posGarde, const parametres & params){
    mat[posGarde.ordonnee][posGarde.abscisse] = params.symboleVide;   // effacer l'ancienne case
    posGarde = destination;                                           // bouger
    mat[posGarde.ordonnee][posGarde.abscisse] = params.symboleGardes; // dessiner la nouvelle
}



void paterneGarde(matrice2D & mat, position & posGarde, const position & joueur, unsigned int nivGarde, string & direction, parametres & params){
    //rentre dans le cas correspondant au niveau du garde

    if (nivGarde == 2){
        //rentre dans le cas correspondant a l'instruction 'direction' donnée dans le .yaml

        if (direction == "droite"){ //cas : droite
            if (mat[posGarde.ordonnee][posGarde.abscisse + 1] != params.symboleMur)//on vérifie si il y a un mur
                deplacementGarde(mat, {posGarde.abscisse + 1,posGarde.ordonnee},
                                 posGarde, params); //le garde avance si il n'y a rien

            else{
                direction = "gauche" ; //sinon le garde fait demi-tour
                deplacementGarde(mat, {posGarde.abscisse - 1,posGarde.ordonnee},
                                 posGarde, params);
            }
        }


        else if (direction == "gauche"){ //cas : gauche
            if (mat[posGarde.ordonnee][posGarde.abscisse - 1] != params.symboleMur)
                deplacementGarde(mat, {posGarde.abscisse - 1,posGarde.ordonnee},
                                 posGarde, params);

            else{
                direction = "droite" ;
                deplacementGarde(mat, {posGarde.abscisse + 1,posGarde.ordonnee},
                                 posGarde, params);
            }
        }


        else if (direction == "haut"){ //cas : haut
            if (mat[posGarde.ordonnee - 1][posGarde.abscisse] != params.symboleMur)
                deplacementGarde(mat, {posGarde.abscisse,posGarde.ordonnee - 1},
                                 posGarde, params);

            else{
                direction = "bas" ;
                deplacementGarde(mat, {posGarde.abscisse,posGarde.ordonnee + 1},
                                 posGarde, params);
            }
        }


        else if(direction == "bas"){ //cas : bas
            if (mat[posGarde.ordonnee + 1][posGarde.abscisse] != params.symboleMur)
                deplacementGarde(mat, {posGarde.abscisse,posGarde.ordonnee + 1},
                                 posGarde, params);

            else{
                direction = "haut" ;
                deplacementGarde(mat, {posGarde.abscisse,posGarde.ordonnee - 1},
                                 posGarde, params);
            }
        }


        else
            cerr << "la direction du .yaml n'est pas valide" << endl ; // renvoie d'une erreur si la direction n'est pas reconnue
    }
    else if (nivGarde == 3){
        position destination;

        if (joueurVisible(mat, posGarde, joueur, params))
            destination = prochainPas(mat, posGarde, joueur, params) ;
        else
            destination = pasAuHasard(mat, posGarde, params);

        deplacementGarde(mat, destination, posGarde, params);
        }
}

bool collisionGarde(const position & joueur, const vector<gardes> & listeGardes){
    // on parcourt les gardes :
    for (const gardes & garde : listeGardes) {
        if (garde.posGarde == joueur) //si le joueur est sur la position d'un garde on renvoie true
            return true ;
    }
    return false ; //le joueur n'est pas sur la position d'un garde
}

unsigned distanceManhattan(const position & a, const position & b){

    unsigned diffAbscisses ;
    unsigned diffOrdonnees ;

    //calcul de l'écart entre les abscisses (positif)

    if (a.abscisse > b.abscisse)// pour éviter les nombres négatifs
        diffAbscisses = a.abscisse - b.abscisse ;
    else
        diffAbscisses = b.abscisse - a.abscisse ;

    //calcul de l'écart entre les ordonnées (positif)

    if (a.ordonnee > b.ordonnee)// pour éviter les nombres négatifs
        diffOrdonnees = a.ordonnee - b.ordonnee ;
    else
        diffOrdonnees = b.ordonnee - a.ordonnee ;


    // renvoie la somme des deux
    return diffAbscisses + diffOrdonnees ;
}

vector<position> voisinsLibres(const matrice2D & mat, const position & pos, const parametres & params){
    vector<position> voisins;

    // case du haut
    if (pos.ordonnee > 0 && mat[pos.ordonnee - 1][pos.abscisse] != params.symboleMur)
        voisins.push_back({pos.abscisse, pos.ordonnee - 1});

    // case du bas
    if (pos.ordonnee + 1 < mat.size() && mat[pos.ordonnee + 1][pos.abscisse] != params.symboleMur)
        voisins.push_back({pos.abscisse, pos.ordonnee + 1});

    // case de gauche
    if (pos.abscisse > 0 && mat[pos.ordonnee][pos.abscisse - 1] != params.symboleMur)
        voisins.push_back({pos.abscisse - 1, pos.ordonnee});

    // case de droite
    if (pos.abscisse + 1 < mat[0].size() && mat[pos.ordonnee][pos.abscisse + 1] != params.symboleMur)
        voisins.push_back({pos.abscisse + 1, pos.ordonnee});

    return voisins;
}

position prochainPas(const matrice2D & mat, const position & garde,
                     const position & joueur, const parametres & params){

    position meilleure = garde; // au départ, on reste sur place

    for (const position & voisin : voisinsLibres(mat, garde, params)) {
        if (distanceManhattan(voisin, joueur) < distanceManhattan(meilleure, joueur)
            && joueurVisible(mat, voisin, joueur, params))
            meilleure = voisin ;
    }
    return meilleure;
}

bool joueurVisible(const matrice2D & mat, const position & garde,
                   const position & joueur, const parametres & params){

    if (garde == joueur)
        return true ;

    if (distanceManhattan(joueur, garde) > kRayonDetection)
        return false ;

    for (const position & voisin : voisinsLibres(mat, garde, params)) {
        if (distanceManhattan(voisin, joueur) < distanceManhattan(garde, joueur)
            && joueurVisible(mat, voisin, joueur, params))
            return true ;
    }
    return false; // aucun chemin direct
}

position pasAuHasard(const matrice2D & mat, const position & garde, const parametres & params){
    vector<position> voisins = voisinsLibres(mat, garde, params);
    if (voisins.empty())
        return garde; // enfermé : il reste sur place

    size_t indice = rand() % voisins.size(); // un indice au hasard
    return voisins[indice];
}    
