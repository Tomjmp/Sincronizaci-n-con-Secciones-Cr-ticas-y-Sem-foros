# Makefile — Sincronización con semáforos POSIX
# Compila y ejecuta ambas versiones del programa para comparar resultados.

CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LIBS     = -lpthread

# Nombres de los ejecutables
BIN_SYNC    = programa_sincronizado
BIN_NO_SYNC = programa_sin_sync

.PHONY: all clean run

# Compilar ambos programas
all: $(BIN_SYNC) $(BIN_NO_SYNC)

$(BIN_SYNC): main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIBS)

$(BIN_NO_SYNC): sin_sincronizacion.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIBS)

# Ejecutar ambos programas en secuencia para comparar resultados
run: all
	@echo "========================================================"
	@echo "  CON SINCRONIZACIÓN (semáforo POSIX)"
	@echo "========================================================"
	./$(BIN_SYNC)
	@echo ""
	@echo "========================================================"
	@echo "  SIN SINCRONIZACIÓN (condición de carrera)"
	@echo "========================================================"
	./$(BIN_NO_SYNC)

clean:
	rm -f $(BIN_SYNC) $(BIN_NO_SYNC)
