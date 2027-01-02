/**
 * @file chemin.h
 * @brief Déplacement et recherche de chemin des gardes.
 */

#ifndef CHEMIN_H
#define CHEMIN_H
#include "type.h"

/**
 * @brief deplacementGarde : déplacement des gardes
 * @param mat[in] grille de jeu
 * @param destination[in] position de la case destination du garde
 * @param posGarde[in out] position actuelle du garde
 * @param params[in] paramètres récurrents 
 */
void deplacementGarde(matrice2D & mat, const position & destination, position & posGarde, const parametres & params);

/**
 * @brief paterneGarde : gère les déplacements des gardes suivant le niveau
 * @param mat[in] grille de jeu
 * @param posGarde[in] position actuelle du garde
 * @param joueur[in] position actuelle du joueur pour la poursuite
 * @param nivGarde[in] niveau du garde
 * @param direction[in] direction pour le niveau 2
 * @param params[in] paramètres récurrents
 */
void paterneGarde(matrice2D & mat, position & posGarde, const position & joueur, unsigned int nivGarde, std::string & direction, parametres & params);

/**
 * @brief collisionGarde : renvoie true si le joueur est sur la position d'un garde
 * @param joueur[in] position du joueur
 * @param listeGardes[in] vecteur contenant des gardes
 * @return booléen
 */
bool collisionGarde(const position & joueur, const std::vector<gardes> & listeGardes);

/**
 * @brief distanceManhattan Distance en pas entre deux éléments sans prendre compte des obsctacles
 * @param a[in] point a
 * @param b[in] point b
 * @return un entier naturel qui correspond à la distance en pas
 */
unsigned distanceManhattan(const position & a, const position & b);

/**
 * @brief voisinsLibres
 * @param mat[in] grille de jeu
 * @param pos[in] position actuelle de l'élément
 * @param params[in] paramètres récurrents
 * @return renvoie un vecteur avec les cases voisines libres
 */
std::vector<position> voisinsLibres(const matrice2D & mat, const position & pos, const parametres & params);

/**
 * @brief prochainPas calcul le chemin afin de poursuivre le joueur
 * @param mat[in] grille de jeu
 * @param garde[in] position du garde
 * @param joueur[in] position du joueur
 * @param params[in] paramètres récurrents
 * @return case choisie
 */
position prochainPas(const matrice2D & mat, const position & garde, const position & joueur,
                     const parametres & params);

/**
 * @brief joueurVisible : cherche si le joueur est atteignable en 4 case 
 * @param mat[in] grille du jeu
 * @param garde[in] position du garde
 * @param joueur[in] position du joueur
 * @param params[in] paramètres récurrents
 * @return 
 */
bool joueurVisible(const matrice2D & mat, const position & garde,
                   const position & joueur, const parametres & params);


position pasAuHasard(const matrice2D & mat, const position & garde, const parametres & params);
#endif // CHEMIN_H
