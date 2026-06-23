/*
 * Fuerza Bruta (Backtracking)
 *
 * Explora todas las combinaciones posibles de prefijos de capítulos
 * por anime. Para cada anime prueba ver 0, 1, ..., q_i capítulos,
 * podando ramas que excedan los recursos (tiempo M o energía E).
 * Garantiza encontrar la solución óptima.
 *
 * Complejidad temporal:  O(prod(q_i + 1))  — exponencial en n
 * Complejidad espacial:  O(n)               — profundidad de recursión
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Estructura para representar un capítulo
struct Chapter {
    int duration;   // t_ij: minutos
    int cost;       // c_ij: energía
    long long value; // v_ij: satisfacción
};

// Estructura para representar un anime
struct Anime {
    string name;
    int numChapters;       // q_i
    long long bonus;       // b_i: bono por completar
    vector<Chapter> chapters;
};

int n, M, E;
vector<Anime> animes;
long long bestSatisfaction;

// Backtracking: para cada anime, prueba todos los prefijos posibles (0..q_i)
void solve(int idx, int usedTime, int usedEnergy, long long currentSat) {
    if (idx == n) {
        if (currentSat > bestSatisfaction)
            bestSatisfaction = currentSat;
        return;
    }

    // Opción: ver 0 capítulos de este anime
    solve(idx + 1, usedTime, usedEnergy, currentSat);

    // Opción: ver k capítulos (k = 1..q_i) de este anime
    int timeAcc = 0;
    int costAcc = 0;
    long long satAcc = 0;

    for (int k = 0; k < animes[idx].numChapters; k++) {
        timeAcc += animes[idx].chapters[k].duration;
        costAcc += animes[idx].chapters[k].cost;
        satAcc  += animes[idx].chapters[k].value;

        int newTime = usedTime + timeAcc;
        int newCost = usedEnergy + costAcc;

        // Poda: si excede recursos, no seguir agregando capítulos
        if (newTime > M || newCost > E)
            break;

        long long sat = currentSat + satAcc;

        // Si se completa el anime, agregar bono
        if (k == animes[idx].numChapters - 1)
            sat += animes[idx].bonus;

        solve(idx + 1, newTime, newCost, sat);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: ./brute-force <archivo_entrada>" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin.is_open()) {
        cerr << "Error: no se pudo abrir " << argv[1] << endl;
        return 1;
    }

    fin >> n >> M >> E;

    animes.resize(n);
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

    bestSatisfaction = 0;
    // caso base de llamada recursiva
    solve(0, 0, 0, 0);

    cout << bestSatisfaction << endl;

    return 0;
}
