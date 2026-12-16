/**
 * @date Decembre 2026
 * @author A. Casali
 * @brief Constantes utilisées par le main.
*/

#ifndef CONSTANTES_H
#define CONSTANTES_H
#include <map>
#include <string>
//Constantes pour les symboles
const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'Y';
const char kSymboleArrivee = 'O';
const char kEmpty = ' ';
constexpr char kMUR    = '#';

//Constante pour les couleurs
const unsigned KReset   (0);
const unsigned KNoir    (30);
const unsigned KRouge   (31);
const unsigned KVert    (32);
const unsigned KJaune   (33);
const unsigned KBleu    (34);
const unsigned KMagenta (35);
const unsigned KCyan    (36);

//Constante pour les touches
const char kToucheHautJ1Defaut ='z';
const char kToucheBasJ1Defaut ='s';
const char kToucheGaucheJ1Defaut ='q';
const char kToucheDroiteJ1Defaut ='d';

const char kToucheHautJ2Defaut ='i';
const char kToucheBasJ2Defaut ='k';
const char kToucheGaucheJ2Defaut ='j';
const char kToucheDroiteJ2Defaut ='l';

//Constantes utilisées pour la musique
constexpr unsigned int SAMPLE_RATE = 44100;
constexpr double PI = 3.14159265358979323846;

//Constante pour la map de défaut
const std::map<std::string, char> kConfigDefaut = {
    {"toucheHautJ1",     kToucheHautJ1Defaut},
    {"toucheBasJ1",      kToucheBasJ1Defaut},
    {"toucheGaucheJ1",   kToucheGaucheJ1Defaut},
    {"toucheDroiteJ1",   kToucheDroiteJ1Defaut},
    {"symboleJoueur",  kSymboleJoueur1},
    {"symboleDrapeau", kSymboleArrivee}
};
#endif // CONSTANTES_H
