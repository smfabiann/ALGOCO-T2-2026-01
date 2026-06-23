/*
 * Greedy 1 — Selección por eficiencia global
 *
 * Genera todas las opciones (anime, prefijo de k capítulos) y calcula
 * una eficiencia normalizada: satisfacción / (tiempo/M + costo/E).
 * Ordena las opciones por eficiencia descendente y selecciona la
 * mejor opción que quepa sin repetir animes ya elegidos.
 * No garantiza la solución óptima.
 *
 * Complejidad temporal:  O(P log P)  donde P = suma de q_i (total de capítulos)
 * Complejidad espacial:  O(P)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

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

// Representa una opción: ver un prefijo de k capítulos de un anime
struct Option {
    int animeIdx;
    int prefixLen;
    int totalTime;
    int totalCost;
    long long totalSat;
    double efficiency;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: ./greedy1 <archivo_entrada>" << endl;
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

    // Generar todas las opciones posibles (anime, prefijo)
    // Para cada anime, cada prefijo k=1..q_i es una opción
    vector<Option> options;

    for (int i = 0; i < n; i++) {
        int prefTime = 0, prefCost = 0;
        long long prefSat = 0;

        for (int k = 0; k < animes[i].numChapters; k++) {
            prefTime += animes[i].chapters[k].duration;
            prefCost += animes[i].chapters[k].cost;
            prefSat  += animes[i].chapters[k].value;

            if (prefTime > M || prefCost > E) break;

            long long sat = prefSat;
            if (k == animes[i].numChapters - 1)
                sat += animes[i].bonus;

            // Eficiencia normalizada: satisfacción / (tiempo/M + costo/E)
            // Esto pondera ambos recursos proporcionalmente a su presupuesto
            double eff = (double)sat / ((double)prefTime / M + (double)prefCost / E);

            options.push_back({i, k + 1, prefTime, prefCost, sat, eff});
        }
    }

    // Ordenar por eficiencia descendente
    sort(options.begin(), options.end(), [](const Option& a, const Option& b) {
        return a.efficiency > b.efficiency;
    });

    // Selección greedy: tomar la mejor opción que quepa,
    // sin repetir animes ya seleccionados
    vector<bool> selected(n, false);
    int remainTime = M, remainEnergy = E;
    long long totalSat = 0;

    for (const auto& opt : options) {
        if (selected[opt.animeIdx]) continue;
        if (opt.totalTime <= remainTime && opt.totalCost <= remainEnergy) {
            selected[opt.animeIdx] = true;
            remainTime -= opt.totalTime;
            remainEnergy -= opt.totalCost;
            totalSat += opt.totalSat;
        }
    }

    cout << totalSat << endl;

    return 0;
}
