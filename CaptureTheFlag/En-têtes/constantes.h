/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Constantes utilisées par le main.
*/

#ifndef CONSTANTES_H
#define CONSTANTES_H

const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kEmpty = ' ';
constexpr char MUR    = '#';
const unsigned KReset   (0);
const unsigned KNoir    (30);
const unsigned KRouge   (31);
const unsigned KVert    (32);
const unsigned KJaune   (33);
const unsigned KBleu    (34);
const unsigned KMagenta (35);
const unsigned KCyan    (36);

//Constantes utilisées pour la musique
constexpr unsigned int SAMPLE_RATE = 44100;
constexpr double PI = 3.14159265358979323846;
#endif // CONSTANTES_H
