/*
 * Greedy 2 — Selección incremental capítulo a capítulo
 *
 * En cada iteración elige el siguiente capítulo (de cualquier anime)
 * que maximice el ratio marginal: satisfacción / (tiempo/M + costo/E).
 * Incluye el bono si ese capítulo completa un anime. Repite hasta
 * que no quepan más capítulos.
 * No garantiza la solución óptima.
 *
 * Complejidad temporal:  O(n · P)  donde P = suma de q_i (total de capítulos)
 * Complejidad espacial:  O(n)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct Chapter {
    int duration;    // t_ij: minutos
    int cost;        // c_ij: energía
    long long value; // v_ij: satisfacción
};

struct Anime {
    string name;
    int numChapters;       // q_i
    long long bonus;       // b_i: bono por completar
    vector<Chapter> chapters;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: ./greedy2 <archivo_entrada>" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin.is_open()) {
        cerr << "Error: no se pudo abrir " << argv[1] << endl;
        return 1;
    }

    int n, M, E;
    fin >> n >> M >> E;

    vector<Anime> animes(n);
    for (int i = 0; i < n; i++) {
        fin >> animes[i].name >> animes[i].numChapters >> animes[i].bonus;
        animes[i].chapters.resize(animes[i].numChapters);
        for (int j = 0; j < animes[i].numChapters; j++) {
            fin >> animes[i].chapters[j].duration
                >> animes[i].chapters[j].cost
                >> animes[i].chapters[j].value;
        }
    }
    fin.close();

    // Estado: cuántos capítulos llevamos vistos de cada anime
    vector<int> watched(n, 0);
    vector<bool> blocked(n, false);
    int usedTime = 0, usedEnergy = 0;
    long long totalSat = 0;

    // Greedy incremental: en cada iteración, elegir el siguiente capítulo
    // (entre todos los animes) que maximice la ganancia marginal por costo marginal.
    // Si completar el anime da bono, se incluye en la ganancia marginal.
    while (true) {
        int bestAnime = -1;
        double bestRatio = -1.0;

        for (int i = 0; i < n; i++) {
            if (blocked[i]) continue;
            if (watched[i] >= animes[i].numChapters) continue;

            // Siguiente capítulo a ver
            const Chapter& ch = animes[i].chapters[watched[i]];

            // Verificar si cabe en los recursos restantes
            if (usedTime + ch.duration > M || usedEnergy + ch.cost > E) {
                blocked[i] = true;
                continue;
            }

            // Ganancia marginal: satisfacción del capítulo + bono si completa
            long long margSat = ch.value;
            if (watched[i] + 1 == animes[i].numChapters)
                margSat += animes[i].bonus;

            // Ratio marginal normalizado
            double ratio = (double)margSat / ((double)ch.duration / M + (double)ch.cost / E);

            if (ratio > bestRatio) {
                bestRatio = ratio;
                bestAnime = i;
            }
        }

        // Si no se encontró ningún capítulo factible, terminar
        if (bestAnime == -1) break;

        // Agregar el siguiente capítulo del mejor anime
        const Chapter& ch = animes[bestAnime].chapters[watched[bestAnime]];
        usedTime += ch.duration;
        usedEnergy += ch.cost;
        totalSat += ch.value;
        watched[bestAnime]++;

        // Si se completó el anime, agregar bono
        if (watched[bestAnime] == animes[bestAnime].numChapters)
            totalSat += animes[bestAnime].bonus;
    }

    cout << totalSat << endl;

    return 0;
}
