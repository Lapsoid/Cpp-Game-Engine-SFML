# Makefile para Motor C++ SFML

# Compilador y Flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude  # -Iinclude le dice dónde buscar los .h

# Librerías (SFML)
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

# Directorios
SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin

# Archivos fuente y objetos
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))
EXECUTABLE = $(BIN_DIR)/MiJuego

# Regla principal
all: $(EXECUTABLE)

# Crear ejecutable
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Compilación exitosa! Ejecuta con: ./$(EXECUTABLE)"

# Compilar objetos (.cpp -> .o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpiar archivos basura
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean