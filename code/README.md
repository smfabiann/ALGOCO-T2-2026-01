Fabian San Martin
Rol: 202304650-7
# Documentación

Advertencia: gran parte del código de esta entrega es codigo reutilizado de mi tarea anterior del semestre pasado en este repositorio: https://github.com/INF221-20252/INF221-2025-2-TAREA-2-smfabiann

Por lo que se reultizilo codigo en donde se podia reutilizar.
Contiene codigo generado por IA para manejar las tomas de tiempo y memoria, tambien como para comentar las funciones en los algoritmosy en la generacion de datos validos de inputs. 

## Estructura del Proyecto
- `implementation/algorithms/`: Código fuente de cada algoritmo implementado en C++.
- `implementation/data/`: Carpeta para datos de entrada, resultados y visualizaciones.
    - `inputs/`: Casos de prueba generados.
    - `measurements/`: Resultados de ejecución (tiempo en ms, memoria en KB, satisfacción obtenida).
    - `plots/`: Gráficos generados por los scripts de Python.
- `implementation/scripts/`: Scripts de Python para la generación automática de casos de prueba y las gráficas.
- `implementation/makefile`: Script de compilación automatizada de todos los binarios.
- `implementation/general.cpp`: Orquestador principal en C++ que invoca cada algoritmo, toma los tiempos, mide la memoria máxima residente y guarda los resultados en un CSV.

## Algoritmos Implementados
- **Fuerza Bruta (`brute-force.cpp`)**: Explora de manera exhaustiva todas las combinaciones (mediante Backtracking). Garantiza la solución óptima, pero su complejidad es exponencial. Como supuesto, **si un algoritmo usa mucho tiempo, su ejecución será omitida**. Especificamente, la fuerza bruta está limitada y se omite automáticamente para casos grandes ($N > 8$).
- **Programación Dinámica (`dynamic-programming.cpp`)**: Utiliza un enfoque similar al problema de la mochila (Knapsack agrupado en 2D) para garantizar la solución óptima sin recalcular subproblemas.
- **Greedy 1 (`greedy1.cpp`)**: Selecciona el mejor conjunto de capítulos localmente ordenando todas las opciones según su eficiencia global (satisfacción / costo relativo).
- **Greedy 2 (`greedy2.cpp`)**: Variante Greedy que evalúa y escoge capítulo por capítulo el que presente el mejor ratio marginal (beneficio extra / costo extra).

## Scripts
- `testcases_generator.py`: Genera de manera aleatoria (basado en parámetros) archivos de entrada en `data/inputs/`.
- `plot_generator.py`: Procesa el archivo de `measurements.csv` para generar gráficos de análisis del tiempo, consumo de memoria y calidad de la solución para cada algoritmo.

## Instrucciones de Uso
1. Tener instalados en Python los módulos `pandas` y `matplotlib` para la lectura de datos y generación de gráficos:
   ```bash
   pip install pandas matplotlib
   ```
2. Moverse a la carpeta del proyecto principal:
   ```bash
   cd implementation
   ```
3. Compilar los algoritmos y el programa evaluador:
   ```bash
   make
   ```
4. Generar los casos de prueba:
   ```bash
   python3 scripts/testcases_generator.py
   ```
5. Ejecutar el cordinador de algoritmos:
   ```bash
   ./general
   ```
6. Finalmente, generar los gráficos comparativos:
   ```bash
   python3 scripts/plot_generator.py
   ```

## Dependencias
- **Python 3** (módulos: `pandas`, `matplotlib`)
- **Compilador g++** (estándar C++17, optimización `-O2`)
- **Entorno Linux**
