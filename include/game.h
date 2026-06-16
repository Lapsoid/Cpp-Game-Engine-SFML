#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

class State;

class Game {
public:
    // Constructor y Destructor
    Game();
    virtual ~Game();

    // Función principal para iniciar el juego
    void run();

    // Gestor de estados
    void pushState(State* state);
    void popState();
    void changeState(State* state);

    // Getters
    sf::RenderWindow* getWindow() { return this->window; }
    sf::Font& getFont() { return this->font; }

private:
    void initWindow();
    void initStates();
    void initFont();

    void processEvents();
    void update();
    void render();

private:
    sf::RenderWindow* window;
    sf::VideoMode videoMode;
    sf::Event ev;
    sf::Font font;

    std::vector<State*> states;
};