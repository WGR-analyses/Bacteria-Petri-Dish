#pragma once

#include "PetriDish.hpp"

#include "CircularBody.hpp"

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"
#include "NutrimentGenerator.hpp"

class Lab:public Drawable, public Updatable
{
public:
    Lab();
    //Gestion graphique
    void update(sf::Time dt);
    void drawOn(sf::RenderTarget& targetWindow) const;

    void reset();
    bool contains(const CircularBody&  b);
    void addNutriment(Nutriment*);
    //Gestion de la température
    double getTemperature()const;
    void decreaseTemperature();
    void increaseTemperature();
    //Gestion de la puissance
    double getGradientExponent()const;
    void decreaseGradientExponent();
    void increaseGradientExponent();
    double getPositionScore(const Vec2d&) const;

    void resetControls();
    void addBacterium(Bacterium*,bool new_born = false);
    bool doesCollideWithDish(CircularBody const& body);
    Nutriment* getNutrimentColliding(CircularBody const& body);

private:
    PetriDish boiteDePetri;
    NutrimentGenerator gen;

};
