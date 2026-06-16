#include "game.h"
#include "state.h"
#include "menu_state.h"
#include <iostream>

// Constructor: Inicializamos variables
Game::Game() {
    this->initWindow();
    this->initFont();
    this->initStates();
}

// Destructor: Limpiamos memoria
Game::~Game() {
    // Liberar memoria de todos los estados restantes
    while (!this->states.empty()) {
        delete this->states.back();
        this->states.pop_back();
    }
    delete this->window;
}

// Inicializadores
void Game::initWindow() {
    this->videoMode.height = 600;
    this->videoMode.width = 800;
    this->window = new sf::RenderWindow(this->videoMode, "Mi Primer Motor C++", sf::Style::Titlebar | sf::Style::Close);
    this->window->setFramerateLimit(60);
}

void Game::initFont() {
    if (!this->font.loadFromFile("assets/font.ttf")) {
        std::cerr << "ERROR::GAME::INITFONT:: Fallo al cargar assets/font.ttf" << std::endl;
    }
}

void Game::initStates() {
    // Arrancamos con el menú
    this->pushState(new MenuState(this));
}

// Gestión de Estados
void Game::pushState(State* state) {
    this->states.push_back(state);
}

void Game::popState() {
    if (!this->states.empty()) {
        delete this->states.back();
        this->states.pop_back();
    }
}

void Game::changeState(State* state) {
    if (!this->states.empty()) {
        delete this->states.back();
        this->states.pop_back();
    }
    this->states.push_back(state);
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
        if (this->ev.type == sf::Event::Closed) {
            this->window->close();
        }
        
        // Propagar evento al estado actual
        if (!this->states.empty()) {
            this->states.back()->handleEvent(this->ev);
        }
    }
}

void Game::update() {
    if (!this->states.empty()) {
        this->states.back()->update();
    } else {
        this->window->close();
    }
}

void Game::render() {
    this->window->clear(sf::Color::Black); // Limpiar frame anterior
    
    if (!this->states.empty()) {
        this->states.back()->render(this->window); // Dibujar estado actual
    }
    
    this->window->display(); // Mostrar frame nuevo
}