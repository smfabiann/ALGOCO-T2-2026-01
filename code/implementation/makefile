CXX = g++
CXXFLAGS = -O2 -std=c++17

ALGO_DIR = algorithms
ALGORITHMS = brute-force dynamic-programming greedy1 greedy2
ALGO_BINS = $(addprefix $(ALGO_DIR)/, $(ALGORITHMS))

.PHONY: all clean run generate

# Compilar todo
all: $(ALGO_BINS) general

# Compilar cada algoritmo
$(ALGO_DIR)/%: $(ALGO_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Compilar herramienta de medición
general: general.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Ejecutar mediciones
run: all
	./general

# Generar casos de prueba
generate:
	python3 scripts/testcases_generator.py

# Limpiar binarios
clean:
	rm -f $(ALGO_BINS) general
