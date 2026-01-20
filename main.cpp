#include "game.h"
#include <cstdlib> // Para rand()
#include <ctime>   // Para time()

int main() {
    std::srand(static_cast<unsigned>(time(NULL))); // Activar aleatoriedad real
    
    // Instanciamos el motor
    Game game;

    // Arrancamos el bucle
    game.run();

    return 0;
}