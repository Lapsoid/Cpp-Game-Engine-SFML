#include "entity.h"

Entity::Entity() {
    this->shape = nullptr;
    this->movementSpeed = 0.f;
}

Entity::~Entity() {
    delete this->shape;
}

const sf::FloatRect Entity::getBounds() const {
    return this->shape->getGlobalBounds();
}
const sf::Vector2f Entity::getPosition() const {
    return this->shape->getPosition();
}

void Entity::render(sf::RenderTarget* target) {
    target->draw(*this->shape);
}