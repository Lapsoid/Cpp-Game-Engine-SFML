#include "menu_state.h"
#include "game.h"
#include "game_state.h"

MenuState::MenuState(Game* game) : State(game) {
    this->selectedIndex = 0;
    this->initText();
    this->updateSelectionVisuals();
}

MenuState::~MenuState() {
}

void MenuState::initText() {
    float windowWidth = static_cast<float>(this->game->getWindow()->getSize().x);

    // Configurar Título Principal
    this->titleText.setFont(this->game->getFont());
    this->titleText.setString("SPACE SHOOTER");
    this->titleText.setCharacterSize(60);
    this->titleText.setFillColor(sf::Color(0, 200, 255)); // Azul neón
    this->titleText.setOutlineColor(sf::Color(0, 80, 150));
    this->titleText.setOutlineThickness(3.f);

    // Centrar origen del título
    sf::FloatRect titleBounds = this->titleText.getLocalBounds();
    this->titleText.setOrigin(titleBounds.left + titleBounds.width / 2.f, titleBounds.top + titleBounds.height / 2.f);
    this->titleText.setPosition(windowWidth / 2.f, 130.f);

    // Configurar Opciones del Menú
    std::vector<std::string> options = {"JUGAR", "SALIR"};
    float startY = 300.f;
    float spacingY = 70.f;

    for (size_t i = 0; i < options.size(); i++) {
        sf::Text optionText;
        optionText.setFont(this->game->getFont());
        optionText.setString(options[i]);
        optionText.setCharacterSize(35);
        optionText.setFillColor(sf::Color::White);
        optionText.setOutlineThickness(1.f);
        optionText.setOutlineColor(sf::Color::Black);

        // Centrar origen de la opción
        sf::FloatRect optBounds = optionText.getLocalBounds();
        optionText.setOrigin(optBounds.left + optBounds.width / 2.f, optBounds.top + optBounds.height / 2.f);
        optionText.setPosition(windowWidth / 2.f, startY + (i * spacingY));

        this->menuOptions.push_back(optionText);
    }
}

void MenuState::updateSelectionVisuals() {
    for (size_t i = 0; i < this->menuOptions.size(); i++) {
        if (static_cast<int>(i) == this->selectedIndex) {
            // Estilo seleccionado: color amarillo brillante y escala aumentada
            this->menuOptions[i].setFillColor(sf::Color(255, 215, 0));
            this->menuOptions[i].setScale(1.15f, 1.15f);
            this->menuOptions[i].setOutlineColor(sf::Color(139, 69, 19));
            this->menuOptions[i].setOutlineThickness(2.f);
        } else {
            // Estilo normal
            this->menuOptions[i].setFillColor(sf::Color(200, 200, 200));
            this->menuOptions[i].setScale(1.f, 1.f);
            this->menuOptions[i].setOutlineColor(sf::Color::Black);
            this->menuOptions[i].setOutlineThickness(1.f);
        }
    }
}

void MenuState::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        // Navegar hacia arriba
        if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
            this->selectedIndex--;
            if (this->selectedIndex < 0) {
                this->selectedIndex = static_cast<int>(this->menuOptions.size()) - 1;
            }
            this->updateSelectionVisuals();
        }
        // Navegar hacia abajo
        else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
            this->selectedIndex++;
            if (this->selectedIndex >= static_cast<int>(this->menuOptions.size())) {
                this->selectedIndex = 0;
            }
            this->updateSelectionVisuals();
        }
        // Seleccionar
        else if (event.key.code == sf::Keyboard::Enter) {
            if (this->selectedIndex == 0) {
                // Jugar: Cambiamos al estado de juego activo
                this->game->changeState(new GameState(this->game));
            } else if (this->selectedIndex == 1) {
                // Salir
                this->game->getWindow()->close();
            }
        }
        // Escape para cerrar juego desde el menú
        else if (event.key.code == sf::Keyboard::Escape) {
            this->game->getWindow()->close();
        }
    }
}

void MenuState::update() {
    // Aquí se podrían agregar micro-animaciones en el menú (ej. oscilar escala del título)
}

void MenuState::render(sf::RenderTarget* target) {
    target->draw(this->titleText);
    for (auto& option : this->menuOptions) {
        target->draw(option);
    }
}
