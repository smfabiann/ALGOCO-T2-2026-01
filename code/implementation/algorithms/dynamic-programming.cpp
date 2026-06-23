/*
 * Programación Dinámica (Knapsack Agrupado 2D)
 *
 * Modela el problema como una mochila agrupada con dos restricciones
 * (tiempo M y energía E). Cada anime es un grupo cuyas opciones son
 * los prefijos de capítulos (0, 1, ..., q_i). Llena una tabla
 * dp[m][e] con la máxima satisfacción alcanzable.
 * Garantiza encontrar la solución óptima.
 *
 * Complejidad temporal:  O(n · Q · M · E)  donde Q = max(q_i)
 * Complejidad espacial:  O(M · E)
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

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: ./dynamic-programming <archivo_entrada>" << endl;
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

    // dp[m][e] = máxima satisfacción usando a lo más m minutos y e energía
    vector<vector<long long>> dp(M + 1, vector<long long>(E + 1, 0));

    // Knapsack agrupado: cada anime es un grupo,
    // las opciones son los distintos prefijos (0, 1, ..., q_i capítulos)
    for (int i = 0; i < n; i++) {
        // tmp = dp (opción k=0: no ver nada de este anime)
        vector<vector<long long>> tmp = dp;

        // Acumuladores de prefijo para anime i
        int prefTime = 0, prefCost = 0;
        long long prefSat = 0;

        for (int k = 0; k < animes[i].numChapters; k++) {
            prefTime += animes[i].chapters[k].duration;
            prefCost += animes[i].chapters[k].cost;
            prefSat  += animes[i].chapters[k].value;

            // Poda: si el prefijo ya excede los recursos, no seguir
            if (prefTime > M || prefCost > E) break;

            long long sat = prefSat;
            // Agregar bono si se completa el anime
            if (k == animes[i].numChapters - 1)
                sat += animes[i].bonus;

            // Actualizar tmp usando dp (asegura elegir a lo más un prefijo por anime)
            for (int m = prefTime; m <= M; m++) {
                for (int e = prefCost; e <= E; e++) {
                    long long candidate = dp[m - prefTime][e - prefCost] + sat;
                    if (candidate > tmp[m][e])
                        tmp[m][e] = candidate;
                }
            }
        }

        // Avanzar: dp <- tmp
        dp = move(tmp);
    }

    cout << dp[M][E] << endl;

    return 0;
}
