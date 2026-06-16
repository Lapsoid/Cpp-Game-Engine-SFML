#pragma once
#include "state.h"

class GameOverState : public State {
private:
    sf::Text gameOverText;
    sf::Text statsText;
    sf::Text instructionText;

    int finalScore;
    float finalTime;

    void initText();

public:
    GameOverState(Game* game, int score, float time);
    virtual ~GameOverState();

    void handleEvent(const sf::Event& event) override;
    void update() override;
    void render(sf::RenderTarget* target) override;
};
