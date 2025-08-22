#pragma once

#include "CircularBody.hpp"

#include<SFML/Graphics.hpp>
#include <Utility/Types.hpp>
#include <Utility/Vec2d.hpp>

class Nutriment:public CircularBody
{
public:
    Nutriment(Quantity quantite,Vec2d position);
    Quantity takeQuantity(Quantity);
    void setQuantity(Quantity);
    void drawOn(sf::RenderTarget& target) const;
    j::Value const& getConfig() const;
    void update(sf::Time dt) ;


private:
    Quantity quantite;
    //Cette méthode permet de calculer le rayon, si on décide de changer la relation entre quantité et rayon ( une relation exponnetielle au lieux de linéaire par exemple)
    double calculerRayon();

};
