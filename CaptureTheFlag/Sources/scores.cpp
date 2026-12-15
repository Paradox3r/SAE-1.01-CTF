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

vector<score> chargerScores(const string & nomFichier)
{
    vector<score> scores;

    ifstream fichier(nomFichier);

    if (!fichier.is_open())
        return scores;

    score s;

    while (fichier >> s.pseudo >> s.nbCoups)
    {
        scores.push_back(s);
    }

    fichier.close();

    return scores;
}

void ajouterScore(vector<score> & scores, const score & nouveauScore)
{
    scores.push_back(nouveauScore);

    // Tri du plus petit nombre de coups au plus grand
    for (unsigned i = 0; i < scores.size(); i++)
    {
        for (unsigned j = i + 1; j < scores.size(); j++)
        {
            if (scores[i].nbCoups > scores[j].nbCoups)
            {
                score temporaire = scores[i];

                scores[i] = scores[j];

                scores[j] = temporaire;
            }
        }
    }

    // On garde seulement les 10 premiers
    if (scores.size() > 10)
        scores.resize(10);
}

void sauvegarderScores(const string & nomFichier,
                       const vector<score> & scores)
{
    ofstream fichier(nomFichier);

    if (!fichier.is_open())
        cout << "Erreur de lecture du fichier";

    else
        for (unsigned i = 0; i < scores.size(); i++)
        {
            fichier << scores[i].pseudo << " "
                    << scores[i].nbCoups << endl;
        }

    fichier.close();
}
