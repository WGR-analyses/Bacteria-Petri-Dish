#pragma once

#include "CircularBody.hpp"

#include<SFML/Graphics.hpp>
#include <Utility/Types.hpp>
#include <Utility/Vec2d.hpp>

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"

class Nutriment:public CircularBody, public Drawable, public Updatable
{
public:
    Nutriment(Quantity quantite,Vec2d position);
    Quantity takeQuantity(Quantity);
    void setQuantity(Quantity);
    void drawOn(sf::RenderTarget& target) const;
    virtual j::Value const& getConfig() const = 0;
    void update(sf::Time dt) ;



protected: //TODO: Protected ou private?
    Quantity quantite;
    //Cette méthode permet de calculer le rayon, si on décide de changer la relation entre quantité et rayon ( une relation exponnetielle au lieux de linéaire par exemple)
    double calculerRayon();

};
