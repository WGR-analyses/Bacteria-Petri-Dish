#pragma once
#include "CircularBody.hpp"
#include <Utility/Vec2d.hpp>
#include <Interface/Drawable.hpp>
#include <SFML/Graphics.hpp>

class Obstacle:public CircularBody,public Drawable
{
public:
    Obstacle(const Vec2d& pos, double radius);
    void drawOn(sf::RenderTarget &target) const;
    ~Obstacle() {}
private:

};
