#pragma once

#include <array>
#include<SFML/Graphics.hpp>

#include "JSON/JSON.hpp"
#include "MutableNumber.hpp"

class MutableColor
{
public:
    //Constructeur
    MutableColor(j::Value const& config);
    //Getter & setter
    sf::Color getColor() const;

    //methodes
    void mutate();


private:
    //Attributs
    std::array<MutableNumber,4> color;

};
