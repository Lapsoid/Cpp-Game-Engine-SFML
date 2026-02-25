#pragma once // Evita que el archivo se incluya duplicado
#include <vector>
#include "player.h"
#include "enemy.h"
#include "bullet.h"

class Game {
public:
    // Constructor y Destructor
    Game();
    virtual ~Game();

    // Función principal para iniciar el juego
    void run();

private:
    // Funciones internas del bucle (nadie fuera de la clase debe tocarlas)
    void processEvents();
    void update();
    void render();
    
    // Lógica de enemigos
    std::vector<Enemy*> enemies; // Aquí guardaremos a todos
    std::vector<Bullet*> bullets; // Aquí guardaremos a todas las balas
    float spawnTimer;     // Contador actual
    float spawnTimerMax;  // Límite para que nazca uno nuevo
    float bulletTimer;  //Contador 
    float bulletTimerMax; //Límite para disparar

    // Funciones privadas de ayuda
    void spawnEnemy();
    void spawnBullet();

private:
    // Variables del motor
    sf::RenderWindow* window;
    sf::VideoMode videoMode;
    sf::Event ev;

    // Objetos del juego (clases para esto)
    Player* player;
    Enemy* enemy;
    Bullet* bullet;
};