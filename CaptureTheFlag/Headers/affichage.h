/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Fonctions pour l'affichage.
*/
#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <iostream>
#include <vector>
#include "type.h"
/**
 * @author A. Casali
 * @brief clearScreen clear le terminal
 */
void clearScreen ();
/**
 * @author A. Casali
 * @brief couleur change la couleur d'écriture
 * @param [in]coul : couleur que l'on veut utiliser
 */
void couleur (const unsigned & coul);
/**
 * @brief afficherLabyrinthe affiche le labyrinthe dans le terminal
 * @param [in]labyrinthe : labyrinthe à afficher
 */
void afficherLabyrinthe(const std::vector<std::vector<char>> & labyrinthe);
/**
 * @brief showmatrice2D affiche la matrice dans le terminal
 * @param [in]mat : matrice à afficher
 */
void showmatrice2D (const std::vector<std::vector<char>> & mat, parametres & params);

/**
 * @brief afficherScores
 * @param scores
 */
void afficherScores(const std::vector<score> & scores);
/**
 * @brief visionClair
 * @param mat
 * @param joueur
 * @param params
 */
void visionClair (const matrice2D & mat, position & joueur, parametres & params);

/**
 * @brief visionSombre
 * @param mat
 * @param joueur
 * @param params
 */
void visionSombre (const matrice2D & mat, position & joueur, parametres & params);
#endif // AFFICHAGE_H
