/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Constantes utilisées par le main.
*/
#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <iostream>
#include <vector>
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
void showmatrice2D (const std::vector<std::vector<char>> & mat);
#endif // AFFICHAGE_H
