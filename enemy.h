#pragma once
#include "entity.h"

class Enemy : public Entity {
public:
    // Constructor y Destructor
    Enemy(float x, float y);
    virtual ~Enemy();

    //funciones
    void update();
};
