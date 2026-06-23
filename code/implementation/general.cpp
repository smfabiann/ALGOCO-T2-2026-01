/*
 * Programa principal: ejecuta cada algoritmo sobre todos los casos de prueba,
 * mide tiempo y memoria (fork + pipe + wait4), y escribe los resultados en CSV.
 */

 /*
 IA DISCLAIMER: este codigo fue generado con IA para manejar las tomas de tiempo y de memoria. El de mi tarea anterior era de 400 lineas y hecho especificamente para la tarea anterior por lo que no pude usarlo. Este es mas simple. Se reutilizo codigo donde se podia.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <filesystem>
#include <sys/wait.h>
#include <sys/resource.h>
#include <unistd.h>

using namespace std;
namespace fs = std::filesystem;

struct Measurement {
    string algorithm;
    string testcase;
    int n;
    double time_ms;
    long memory_kb;
    string satisfaction;
    bool success;
};

// Extrae n del nombre del testcase: testcases_{n}_{i}
int parseN(const string& testcase) {
    size_t first = testcase.find('_');
    size_t second = testcase.find('_', first + 1);
    return stoi(testcase.substr(first + 1, second - first - 1));
}

// Lista archivos testcases_*.txt en un directorio (usando std::filesystem)
vector<string> listTestcases(const string& dir) {
    vector<string> files;
    if (!fs::exists(dir)) return files;

    for (const auto& entry : fs::directory_iterator(dir)) {
        string name = entry.path().filename().string();
        if (name.find("testcases_") == 0 && name.size() > 4 && name.rfind(".txt") == name.size() - 4) {
            files.push_back(name);
        }
    }
    sort(files.begin(), files.end());
    return files;
}

// Ejecuta un algoritmo y mide tiempo + memoria
Measurement runAndMeasure(const string& algoPath, const string& algoName,
                          const string& inputPath, const string& testcase, int n) {
    Measurement m{algoName, testcase, n, 0, 0, "", false};

    // Pipe para capturar stdout del hijo
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        m.satisfaction = "PIPE_ERROR";
        return m;
    }

    auto start = chrono::high_resolution_clock::now();

    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        m.satisfaction = "FORK_ERROR";
        return m;
    }

    if (pid == 0) {
        // Proceso hijo: redirigir stdout al pipe y ejecutar algoritmo
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execl(algoPath.c_str(), algoPath.c_str(), inputPath.c_str(), nullptr);
        _exit(1);
    }

    // Proceso padre: leer output y esperar al hijo
    close(pipefd[1]);

    string output;
    char buf[256];
    ssize_t bytesRead;
    while ((bytesRead = read(pipefd[0], buf, sizeof(buf) - 1)) > 0) {
        buf[bytesRead] = '\0';
        output += buf;
    }
    close(pipefd[0]);

    // wait4 obtiene rusage del hijo (incluye ru_maxrss = peak RSS en KB)
    struct rusage usage;
    int status;
    wait4(pid, &status, 0, &usage);

    auto end = chrono::high_resolution_clock::now();

    m.time_ms = chrono::duration<double, milli>(end - start).count();
    m.memory_kb = usage.ru_maxrss;

    // Limpiar whitespace final del output
    while (!output.empty() && (output.back() == '\n' || output.back() == '\r' || output.back() == ' '))
        output.pop_back();

    m.satisfaction = output.empty() ? "NO_OUTPUT" : output;
    m.success = WIFEXITED(status) && WEXITSTATUS(status) == 0 && !output.empty();

    return m;
}

int main() {
    string inputDir = "data/inputs";
    string measureDir = "data/measurements";
    string algoDir = "algorithms";

    fs::create_directories(measureDir);

    // Algoritmos: {nombre, max_n (0 = sin límite)}
    // Brute-force se limita a n <= 8 por su complejidad exponencial
    vector<pair<string, int>> algorithms = {
        {"brute-force", 8},
        {"dynamic-programming", 0},
        {"greedy1", 0},
        {"greedy2", 0},
    };

    vector<string> testcases = listTestcases(inputDir);
    if (testcases.empty()) {
        cerr << "No se encontraron casos de prueba en " << inputDir << endl;
        return 1;
    }

    cout << "Casos de prueba encontrados: " << testcases.size() << endl << endl;

    vector<Measurement> results;

    for (const auto& [algoName, maxN] : algorithms) {
        string algoPath = algoDir + "/" + algoName;

        if (access(algoPath.c_str(), X_OK) != 0) {
            cerr << "Aviso: " << algoPath << " no encontrado, saltando." << endl;
            continue;
        }

        cout << "=== " << algoName << " ===" << endl;

        for (const auto& tc : testcases) {
            // Quitar .txt para obtener nombre del testcase
            string testcase = tc.substr(0, tc.size() - 4);
            int n = parseN(testcase);

            if (maxN > 0 && n > maxN) continue;

            cout << "  " << testcase << " (n=" << n << ")... " << flush;

            Measurement m = runAndMeasure(algoPath, algoName, inputDir + "/" + tc, testcase, n);

            if (m.success) {
                cout << fixed << setprecision(1)
                     << m.time_ms << " ms, "
                     << m.memory_kb << " KB, "
                     << "sat=" << m.satisfaction << endl;
            } else {
                cout << "FALLO" << endl;
            }

            results.push_back(m);
        }
        cout << endl;
    }

    // Escribir CSV con resultados
    string csvPath = measureDir + "/measurements.csv";
    ofstream fout(csvPath);
    fout << "algorithm,testcase,n,time_ms,memory_kb,satisfaction" << endl;
    for (const auto& r : results) {
        fout << r.algorithm << ","
             << r.testcase << ","
             << r.n << ","
             << fixed << setprecision(2) << r.time_ms << ","
             << r.memory_kb << ","
             << r.satisfaction << endl;
    }
    fout.close();

    cout << "Resultados escritos en " << csvPath << endl;
    cout << "Total mediciones: " << results.size() << endl;

    return 0;
}
