#include "game_state.h"
#include "game.h"
#include "menu_state.h"
#include "game_over_state.h"
#include <iostream>

GameState::GameState(Game* game) : State(game) {
    this->initVariables();
    this->initUI();
    this->gameClock.restart();
}

GameState::~GameState() {
    delete this->player;

    for (auto* enemy : this->enemies) {
        delete enemy;
    }
    this->enemies.clear();

    for (auto* bullet : this->bullets) {
        delete bullet;
    }
    this->bullets.clear();
}

void GameState::initVariables() {
    this->player = new Player(
        (this->game->getWindow()->getSize().x - 80.f) / 2.f, 
        (this->game->getWindow()->getSize().y - 80.f) / 2.f
    );

    this->spawnTimerMax = 30.f;
    this->spawnTimer = this->spawnTimerMax;
    this->bulletTimer = 5.f;
    this->bulletTimerMax = this->bulletTimer;

    this->score = 0;
    this->survivalTime = 0.f;
}

void GameState::initUI() {
    // Texto de Puntuación (Esquina superior izquierda)
    this->scoreText.setFont(this->game->getFont());
    this->scoreText.setString("Eliminados: 0");
    this->scoreText.setCharacterSize(24);
    this->scoreText.setFillColor(sf::Color::White);
    this->scoreText.setPosition(20.f, 20.f);
    this->scoreText.setOutlineColor(sf::Color::Black);
    this->scoreText.setOutlineThickness(1.5f);

    // Texto de Tiempo (Esquina superior derecha)
    this->timeText.setFont(this->game->getFont());
    this->timeText.setString("Tiempo: 0s");
    this->timeText.setCharacterSize(24);
    this->timeText.setFillColor(sf::Color::White);
    this->timeText.setPosition(this->game->getWindow()->getSize().x - 200.f, 20.f);
    this->timeText.setOutlineColor(sf::Color::Black);
    this->timeText.setOutlineThickness(1.5f);
}

void GameState::updateUI() {
    // Actualizar score text
    this->scoreText.setString("Eliminados: " + std::to_string(this->score));

    // Actualizar time text
    int seconds = static_cast<int>(this->survivalTime);
    this->timeText.setString("Tiempo: " + std::to_string(seconds) + "s");
}

void GameState::spawnEnemy() {
    float x = static_cast<float>(rand() % (this->game->getWindow()->getSize().x - 50));
    float y = -50.f;
    this->enemies.push_back(new Enemy(x, y));
}

void GameState::spawnBullet() {
    // Dispara desde el centro superior del jugador
    float x = this->player->getPosition().x + this->player->getBounds().width / 2.f - 8.f; // -8.f para centrar el radio de la bala
    float y = this->player->getPosition().y;
    this->bullets.push_back(new Bullet(x, y));
}

void GameState::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            // Regresar al menú principal
            this->game->changeState(new MenuState(this->game));
        }
    }
}

void GameState::update() {
    // 1. Actualizar jugador
    this->player->update(this->game->getWindow());

    // 2. Actualizar tiempo
    this->survivalTime = this->gameClock.getElapsedTime().asSeconds();
    this->updateUI();

    // 3. Spawneo de enemigos
    this->spawnTimer += 1.f;
    if (this->spawnTimer >= this->spawnTimerMax) {
        this->spawnEnemy();
        this->spawnTimer = 0.f;
    }

    // 4. Actualizar Enemigos
    for (auto it = this->enemies.begin(); it != this->enemies.end(); ) {
        Enemy* enemy = *it;
        enemy->update();

        // Colisión enemigo-jugador -> Transicionar a GameOverState
        if (this->player->getBounds().intersects(enemy->getBounds())) {
            this->game->changeState(new GameOverState(this->game, this->score, this->survivalTime));
            return; // Detener actualización inmediatamente ya que el estado fue destruido
        }

        // Fuera de pantalla por abajo
        if (enemy->getPosition().y > this->game->getWindow()->getSize().y) {
            delete enemy;
            it = this->enemies.erase(it);
        } else {
            ++it;
        }
    }

    // 5. Spawneo de balas (Espacio)
    this->bulletTimer += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && this->bulletTimer >= this->bulletTimerMax) {
        this->spawnBullet();
        this->bulletTimer = 0.f;
    }

    // 6. Actualizar Balas y Colisiones de Balas
    for (auto itBullet = this->bullets.begin(); itBullet != this->bullets.end(); ) {
        Bullet* bullet = *itBullet;
        bullet->update();

        bool bulletRemoved = false;

        // Bucle colisiones Bala-Enemigo
        for (auto itEnemy = this->enemies.begin(); itEnemy != this->enemies.end(); ) {
            Enemy* enemy = *itEnemy;

            if (bullet->getBounds().intersects(enemy->getBounds())) {
                // Eliminar enemigo de memoria y vector
                delete enemy;
                itEnemy = this->enemies.erase(itEnemy);

                // Eliminar bala de memoria y vector
                delete bullet;
                itBullet = this->bullets.erase(itBullet);
                bulletRemoved = true;

                // Incrementar contador de cuadrados eliminados
                this->score++;
                break; // Romper bucle de enemigos para esta bala
            } else {
                ++itEnemy;
            }
        }

        if (!bulletRemoved) {
            // Fuera de pantalla por arriba
            if (bullet->getPosition().y < 0.f) {
                delete bullet;
                itBullet = this->bullets.erase(itBullet);
            } else {
                ++itBullet;
            }
        }
    }
}

void GameState::render(sf::RenderTarget* target) {
    // Dibujar jugador
    this->player->render(target);

    // Dibujar enemigos
    for (auto* enemy : this->enemies) {
        enemy->render(target);
    }

    // Dibujar balas
    for (auto* bullet : this->bullets) {
        bullet->render(target);
    }

    // Dibujar HUD
    target->draw(this->scoreText);
    target->draw(this->timeText);
}
