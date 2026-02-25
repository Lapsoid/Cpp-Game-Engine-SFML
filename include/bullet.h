#pragma once
#include "entity.h"

class Bullet:public Entity{
public:
    //Constructor y destructor
    Bullet(float x,float y);
    virtual ~Bullet();

    //Funciones
    void update();
};