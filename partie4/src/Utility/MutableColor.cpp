#include "MutableColor.hpp"

//Constructeur RGBA
MutableColor::MutableColor(j::Value const& config):color({MutableNumber(config["r"]),MutableNumber(config["g"]),MutableNumber(config["b"]),MutableNumber(config["a"])}) {}
//Getter & setter
sf::Color MutableColor::getColor()const
{
    return { static_cast<sf::Uint8>(color[0].get() * 255),
             static_cast<sf::Uint8>(color[1].get() * 255),
             static_cast<sf::Uint8>(color[2].get() * 255),
             static_cast<sf::Uint8>(color[3].get() * 255) };
}

//methodes
void MutableColor::mutate()
{
    for(auto& in : color) {
        in.mutate();
    }
}
