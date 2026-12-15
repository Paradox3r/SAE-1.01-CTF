/**
 * @file scores.h
 * @brief Persistance et classement Top 10 (YAML).
 */

#ifndef SCORES_H
#define SCORES_H
#include <vector>
#include <string>
#include "type.h"
/**
 * @brief chargerScores
 * @param nomFichier
 * @return
 */
std::vector<score> chargerScores(const std::string & nomFichier);

/**
 * @brief ajouterScore
 * @param scores
 * @param nouveauScore
 */
void ajouterScore(std::vector<score> & scores, const score & nouveauScore);

/**
 * @brief sauvegarderScores
 * @param nomFichier
 * @param scores
 */
void sauvegarderScores(const std::string & nomFichier,
                       const std::vector<score> & scores);
#endif // SCORES_H
