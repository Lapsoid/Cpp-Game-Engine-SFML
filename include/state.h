#pragma once
#include <SFML/Graphics.hpp>

class Game;

class State {
protected:
    Game* game;
public:
    State(Game* game) : game(game) {}
    virtual ~State() {}

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update() = 0;
    virtual void render(sf::RenderTarget* target) = 0;
};
