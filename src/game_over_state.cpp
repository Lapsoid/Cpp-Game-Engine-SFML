#include "game_over_state.h"
#include "game.h"
#include "menu_state.h"
#include <iomanip>
#include <sstream>

GameOverState::GameOverState(Game* game, int score, float time) 
    : State(game), finalScore(score), finalTime(time) {
    this->initText();
}

GameOverState::~GameOverState() {
}

void GameOverState::initText() {
    float windowWidth = static_cast<float>(this->game->getWindow()->getSize().x);

    // 1. Título "FIN DEL JUEGO"
    this->gameOverText.setFont(this->game->getFont());
    this->gameOverText.setString("FIN DEL JUEGO");
    this->gameOverText.setCharacterSize(55);
    this->gameOverText.setFillColor(sf::Color(255, 30, 30)); // Rojo intenso
    this->gameOverText.setOutlineColor(sf::Color(100, 0, 0));
    this->gameOverText.setOutlineThickness(3.f);

    sf::FloatRect goBounds = this->gameOverText.getLocalBounds();
    this->gameOverText.setOrigin(goBounds.left + goBounds.width / 2.f, goBounds.top + goBounds.height / 2.f);
    this->gameOverText.setPosition(windowWidth / 2.f, 150.f);

    // 2. Texto de Estadísticas finales (Score y Tiempo)
    std::stringstream ss;
    ss << "Eliminados: " << this->finalScore << "  |  Tiempo: " << std::fixed << std::setprecision(1) << this->finalTime << "s";
    
    this->statsText.setFont(this->game->getFont());
    this->statsText.setString(ss.str());
    this->statsText.setCharacterSize(26);
    this->statsText.setFillColor(sf::Color(255, 215, 0)); // Dorado
    this->statsText.setOutlineColor(sf::Color::Black);
    this->statsText.setOutlineThickness(1.5f);

    sf::FloatRect statsBounds = this->statsText.getLocalBounds();
    this->statsText.setOrigin(statsBounds.left + statsBounds.width / 2.f, statsBounds.top + statsBounds.height / 2.f);
    this->statsText.setPosition(windowWidth / 2.f, 280.f);

    // 3. Instrucciones para continuar/salir
    this->instructionText.setFont(this->game->getFont());
    this->instructionText.setString("Presiona ENTER para volver al Menu\nPresiona ESCAPE para salir del juego");
    this->instructionText.setCharacterSize(20);
    this->instructionText.setFillColor(sf::Color(180, 180, 180));
    this->instructionText.setOutlineColor(sf::Color::Black);
    this->instructionText.setOutlineThickness(1.f);

    sf::FloatRect insBounds = this->instructionText.getLocalBounds();
    this->instructionText.setOrigin(insBounds.left + insBounds.width / 2.f, insBounds.top + insBounds.height / 2.f);
    this->instructionText.setPosition(windowWidth / 2.f, 440.f);
}

void GameOverState::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            // Regresar al Menú Principal
            this->game->changeState(new MenuState(this->game));
        } else if (event.key.code == sf::Keyboard::Escape) {
            // Salir del juego
            this->game->getWindow()->close();
        }
    }
}

void GameOverState::update() {
    // Sin lógica dinámica por ahora
}

void GameOverState::render(sf::RenderTarget* target) {
    target->draw(this->gameOverText);
    target->draw(this->statsText);
    target->draw(this->instructionText);
}
