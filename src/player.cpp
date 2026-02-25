#include "player.h"

Player::Player(float x, float y){
    this->shape=new sf::CircleShape( 40.f );
    this->shape->setFillColor(sf::Color::Cyan);
    this->movementSpeed = 5.f;
    this->shape->setPosition(x, y);
}

Player::~Player() {
}


void Player::update(const sf::RenderTarget* target) {
    //Mover arriba
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::W)){
        this->shape->move(0.f,-movementSpeed);
    }

    //Mover anbajo
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::S)){
        this->shape->move(0.f,movementSpeed);
    }

    //Mover izquierda
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)){
        this->shape->move(-movementSpeed,0.f);
    }

    //Mover derecha
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)){
        this->shape->move(movementSpeed,0.f);
    }

// Limites de la ventana //

    //Limite izquierdo
    if (this->shape->getPosition().x <0)
    {
        this->shape->setPosition(0.f, this->shape->getPosition().y);
    }

    //Limite superior
    if (this->shape->getPosition().y < 0)
    {
        this->shape->setPosition(this->shape->getPosition().x, 0.f);
    }

    //Limite derecho
    if(this->shape->getPosition().x + this->shape->getGlobalBounds().width > target->getSize().x){
        this->shape->setPosition(target->getSize().x - this->shape->getGlobalBounds().width, this->shape->getPosition().y);
    }

    //Limite inferior
    if(this->shape->getPosition().y + this->shape->getGlobalBounds().height > target->getSize().y){
        this->shape->setPosition(this->shape->getPosition().x,target->getSize().y - this->shape->getGlobalBounds().height);
    }
}