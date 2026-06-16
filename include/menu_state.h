#pragma once
#include "state.h"
#include <vector>

class MenuState : public State {
private:
    sf::Text titleText;
    std::vector<sf::Text> menuOptions;
    int selectedIndex;

    void initText();
    void updateSelectionVisuals();

public:
    MenuState(Game* game);
    virtual ~MenuState();

    void handleEvent(const sf::Event& event) override;
    void update() override;
    void render(sf::RenderTarget* target) override;
};
