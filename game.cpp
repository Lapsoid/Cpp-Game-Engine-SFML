#include "game.h"

// Constructor: Inicializamos variables
Game::Game() {
    this->videoMode.height = 600;
    this->videoMode.width = 800;
    this->window = new sf::RenderWindow(this->videoMode, "Mi Primer Motor C++", sf::Style::Titlebar | sf::Style::Close);
    this->window->setFramerateLimit(60); // Limitar a 60 FPS

    // Configurar nuestro círculo
    this->player = new Player((this->window->getSize().x - 80)/2, (this->window->getSize().y - 80)/2);

    //configurar el temporizador de enemigos y balas
    this ->spawnTimerMax = 30.f;
    this->spawnTimer  = this->spawnTimerMax;
    this->bulletTimer = 5.f;
    this->bulletTimerMax = this->bulletTimer;
}

// Destructor: Limpiamos memoria (¡Muy importante en C++!)
Game::~Game() {
    delete this->player;
    delete this->window;
}

// El Bucle Principal
void Game::run() {
    while (this->window->isOpen()) {
        this->processEvents();
        this->update();
        this->render();
    }
}

void Game::processEvents() {
    while (this->window->pollEvent(this->ev)) {
        if (this->ev.type == sf::Event::Closed){
            this->window->close();
        }
        
        // Cerrar con Escape
        if (this->ev.type == sf::Event::KeyPressed && this->ev.key.code == sf::Keyboard::Escape){
            this->window->close();
        }
    }
}
void Game::spawnEnemy(){
    this->enemy = new Enemy(static_cast<float>(rand() % (this->window->getSize().x - 50)),-50.f);
    this->enemies.push_back(this->enemy);
}

void Game::spawnBullet(){
    this->bullet = new Bullet((this->player->getPosition().x+this->player->getBounds().width/2),this->player->getPosition().y);
    this->bullets.push_back(this->bullet);
}

void Game::update() {
// lógica de movimiento, físicas, colisiones... //
    
this->player->update(this->window);

//Actualizar el temporizador de spawn
    this->spawnTimer += 1.f;
    if(this->spawnTimer >= this->spawnTimerMax){
        spawnEnemy();
        this->spawnTimer = 0.f;
    }
//Logica del enemigo
    for (auto it = this->enemies.begin(); it != this->enemies.end(); ){
        Enemy* enemy = *it;
                enemy->update();

                //Eliminacion por colision con el jugador
                if(this->player->getBounds().intersects(enemy->getBounds())){
                    this->window->close(); //Cerrar el juego
                }

                //Eliminacion por salir de la pantalla
                if(enemy->getPosition().y > this->window->getSize().y){
                    // ¡IMPORTANTE! Liberar memoria antes de borrar el puntero
                    delete enemy;

                    it = this->enemies.erase(it); //Eliminar enemigo
                }
                else{
                    ++it;
                }
        }  
//Logica de las balas
    this->bulletTimer += 1.f;
if(sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && this->bulletTimer >= this->bulletTimerMax){
    spawnBullet();
    this->bulletTimer = 0.f; // Resetear timer
}

// Bucle de Balas
for (auto itBullet = this->bullets.begin(); itBullet != this->bullets.end(); ){
    Bullet* bullet = *itBullet;
    bullet->update();

    bool bulletRemoved = false; // Bandera para saber si borramos la bala

    // bucle de colision
    // Por cada bala, revisamos TODOS los enemigos
    for (auto itEnemy = this->enemies.begin(); itEnemy != this->enemies.end(); ){
        Enemy* enemy = *itEnemy;

        if(bullet->getBounds().intersects(enemy->getBounds())){
            // ¡COLISIÓN DETECTADA!
            
            // 1. Borrar Enemigo
            delete enemy;
            itEnemy = this->enemies.erase(itEnemy);

            // 2. Borrar Bala (Marcamos que se borró para no avanzar el iterador de balas incorrectamente)
            delete bullet;
            itBullet = this->bullets.erase(itBullet);
            bulletRemoved = true;

            // Rompemos el bucle de enemigos porque esta bala ya no existe
            break; 
        }
        else {
            ++itEnemy;
        }
    }

    // Solo verificamos si salió de pantalla SI NO fue destruida por colisión
    if(!bulletRemoved){
        if(bullet->getPosition().y < 0){ // < 0 porque va hacia arriba
            delete bullet;
            itBullet = this->bullets.erase(itBullet);
        }
        else{
            ++itBullet;
        }
    }
}
}

void Game::render() {
    this->window->clear(sf::Color::Black); // 1. Limpiar frame anterior
    this->player->render(this->window);       // 2. Dibuja al jugador 
    for (auto* enemy : this->enemies) {
        // Le decimos al enemigo: "Dibújate en mi ventana"
        enemy->render(this->window);
    }
    for(auto* bullet:this->bullets){
        bullet->render(this->window);
    }
    this->window->display();               // 3. Mostrar frame nuevo
}