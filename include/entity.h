#pragma once
#include <SFML/Graphics.hpp>

class Entity {
protected:
    sf::Shape* shape;
    float movementSpeed;

    void initVariables();
    void initShape();

public:
    // Constructor y Destructor
    Entity();
    virtual ~Entity();

    virtual const sf::FloatRect getBounds() const;
    virtual const sf::Vector2f getPosition() const;

    //funciones
    virtual void render(sf::RenderTarget* target);
};