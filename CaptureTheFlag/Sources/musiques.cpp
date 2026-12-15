/**
 * @date Decembre 2026
 * @author A. Casali
 * @brief Musique pour le jeu.
*/
#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"

using namespace std;
using namespace sf;
void ajouter_note(vector<Int16>& buffer, double freq, double duree, double volume = 0.5) {
    int nb_echantillons = static_cast<int>(SAMPLE_RATE * duree);
    int attaque = static_cast<int>(SAMPLE_RATE * 0.01); // 10ms
    int relache = static_cast<int>(SAMPLE_RATE * 0.03); // 30ms

    for (int i = 0; i < nb_echantillons; ++i) {
        double env = 1.0;
        if (i < attaque) {
            env = static_cast<double>(i) / attaque;
        } else if (i > nb_echantillons - relache) {
            env = static_cast<double>(nb_echantillons - i) / relache;
        }

        double t = static_cast<double>(i) / SAMPLE_RATE;
        double onde = 0.7 * sin(2.0 * PI * freq * t) + 0.3 * sin(4.0 * PI * freq * t);

        Int16 echantillon = static_cast<Int16>(onde * volume * env * 32767);
        buffer.push_back(echantillon);
    }
}

void ajouter_silence(vector<Int16>& buffer, double duree) {
    int nb_echantillons = static_cast<int>(SAMPLE_RATE * duree);
    buffer.insert(buffer.end(), nb_echantillons, 0);
}

void sonGagnant()
{
    vector<Int16> samples;

    // Fréquences (Do5, Sol#4, La#4)
    const double DO5   = 523.25;
    const double SOLd4 = 415.30;
    const double LAd4  = 466.16;

    // Mélodie "Ta-ta-ta-DAAAA ! Ta-da-ta-DAAAAAAA !"
    ajouter_note(samples, DO5, 0.12);
    ajouter_silence(samples, 0.03);
    ajouter_note(samples, DO5, 0.12);
    ajouter_silence(samples, 0.03);
    ajouter_note(samples, DO5, 0.12);
    ajouter_silence(samples, 0.03);

    ajouter_note(samples, DO5, 0.40);
    ajouter_silence(samples, 0.03);

    ajouter_note(samples, SOLd4, 0.35);
    ajouter_silence(samples, 0.03);
    ajouter_note(samples, LAd4, 0.35);
    ajouter_silence(samples, 0.03);

    ajouter_note(samples, DO5, 0.20);
    ajouter_silence(samples, 0.05);
    ajouter_note(samples, LAd4, 0.15);
    ajouter_silence(samples, 0.02);
    ajouter_note(samples, DO5, 0.85);

    // Chargement des échantillons bruts dans le SoundBuffer SFML (1 canal = Mono)
    SoundBuffer buffer;
    if (!buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE)) {
        cerr << "Erreur lors du chargement des samples audio." << endl;
    }

    // Lecture du son (asynchrone par défaut dans SFML)
    Sound sound(buffer);
    sound.play();

    // Dans un programme console sans boucle de jeu, on attend la fin de la lecture
    while (sound.getStatus() == Sound::Playing) {
        sleep(milliseconds(50));
    }
}
