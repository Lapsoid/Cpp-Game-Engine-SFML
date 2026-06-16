#pragma once
#include "state.h"
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include <vector>

class GameState : public State {
private:
    Player* player;
    std::vector<Enemy*> enemies;
    std::vector<Bullet*> bullets;

    float spawnTimer;
    float spawnTimerMax;
    float bulletTimer;
    float bulletTimerMax;

    // Contadores
    sf::Clock gameClock;
    float survivalTime;
    int score;

    // UI Textos
    sf::Text scoreText;
    sf::Text timeText;

    void initVariables();
    void initUI();
    void updateUI();
    void spawnEnemy();
    void spawnBullet();

public:
    GameState(Game* game);
    virtual ~GameState();

    void handleEvent(const sf::Event& event) override;
    void update() override;
    void render(sf::RenderTarget* target) override;
};
