#include "Obstacle.hpp"
#include <Application.hpp>

Obstacle::Obstacle(const Vec2d &pos, double radius):CircularBody(pos,radius)
{

}

void Obstacle::drawOn(sf::RenderTarget &target) const
{
    target.draw(buildAnnulus(getPosition(),getRadius(),sf::Color::Black,5));
}
