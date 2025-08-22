#pragma once

#include "PetriDish.hpp"
#include "CircularBody.hpp"


class Lab
{
public:
    Lab();
    void update(sf::Time dt);
    void drawOn(sf::RenderTarget& targetWindow) const;
    void reset();
    bool contains(const CircularBody&  b);
    void addNutriment(Nutriment*);
    double getTemperature()const;
    void decreaseTemperature();
    void increaseTemperature();
    void resetTemperature();

private:
    PetriDish boiteDePetri;

};
