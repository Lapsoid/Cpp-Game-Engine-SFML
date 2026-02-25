#include "bullet.h"

Bullet::Bullet(float x, float y){
    this->shape = new sf::CircleShape(8.f);
    this->shape->setFillColor(sf::Color::Yellow);
    this->movementSpeed = 10.f;
    this->shape->setPosition(x,y);
};

Bullet::~Bullet(){
};

void Bullet::update(){
    this->shape->move(0.f,-movementSpeed);
}