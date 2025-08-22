#pragma once

#include <vector>
#include <SFML/Graphics.hpp>
#include<Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>

#include "Bacterium.hpp"
#include "Nutriment.hpp"
#include "CircularBody.hpp"

class PetriDish:public CircularBody
{
public:
    PetriDish(double rayon, Vec2d centre);
    PetriDish(const PetriDish& ) = delete;
    PetriDish& operator=(const PetriDish& c) = delete;
    ~PetriDish();

    bool addBacterium(Bacterium*);
    bool addNutriment(Nutriment*);
    void update(sf::Time dt);
    void drawOn(sf::RenderTarget& targetWindow) const;
    void reset();

    double getTemperature()const;
    void setTemperature(double temp);
    void resetTemperature();


private:
    std::vector<Bacterium *> bacteries;
    std::vector<Nutriment *> nutriments;
    void viderBacteries();
    void viderNutriments();
    void checkNutriments();
    void afficherNutriments(sf::RenderTarget& targetWindow) const;
    double temperature;


};
