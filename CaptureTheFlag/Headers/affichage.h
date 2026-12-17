/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Fonctions pour l'affichage.
*/
#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <iostream>
#include <string>
#include <vector>
#include "type.h"
#include "constantes.h"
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

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief pause fait une pause dans le programme
 * @param [in]ms : durée de la pause en millisecondes
 */
void pause(int ms);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief afficherLogo affiche 3 logos côte à côte, ligne par ligne
 * @param [in]l1 : logo de gauche
 * @param [in]l2 : logo du milieu
 * @param [in]l3 : logo de droite
 * @param [in]delais : pause entre chaque ligne (ms)
 */
void afficherLogo(const BigL& l1, const BigL& l2, const BigL& l3, int delais);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief transformationLogo transforme un caractère de chacun des 2 logos '+' en caractère du 'C'
 * @param [in]i : étape de l'animation (0 à kNbCases - 1)
 * @param [in,out]d2 : logo du milieu
 * @param [in,out]d3 : logo de droite
 */
void transformationLogo(int i, BigL& d2, BigL& d3);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief afficherMenu affiche le menu principal
 */
void afficherMenu();
#endif // AFFICHAGE_H
