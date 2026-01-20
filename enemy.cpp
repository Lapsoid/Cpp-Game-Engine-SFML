#include "enemy.h"

Enemy::Enemy(float x, float y){
    this->shape = new sf::RectangleShape(sf::Vector2f(50.f,50.f));
    this->shape->setFillColor(sf::Color::Red);
    this->movementSpeed = 4.f;
    this->shape->setPosition(x,y);
}

Enemy::~Enemy() {
}

void Enemy::update(){
    this->shape->move(0.f,movementSpeed);
}