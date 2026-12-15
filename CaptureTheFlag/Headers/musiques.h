/**
 * @date Decembre 2026
 * @author A. Casali
 * @brief Musique pour le jeu.
*/
#ifndef MUSIQUE_H
#define MUSIQUE_H
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <cmath>
/**
 * @brief ajouter_note
 * @param buffer
 * @param freq
 * @param duree
 * @param volume
 */
void ajouter_note(std::vector<sf::Int16>& buffer, double freq, double duree, double volume);
/**
 * @brief ajouter_silence
 * @param buffer
 * @param duree
 */
void ajouter_silence(std::vector<sf::Int16>& buffer, double duree);
/**
 * @brief sonGagnant
 */
void sonGagnant();
#endif // MUSIQUE_H
