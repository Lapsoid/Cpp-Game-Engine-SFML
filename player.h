#pragma once
#include "entity.h"

class Player: public Entity {
public:
    // Constructor y Destructor
    Player(float x, float y);
    virtual ~Player();

    //funciones
    void update(const sf::RenderTarget* target);
};