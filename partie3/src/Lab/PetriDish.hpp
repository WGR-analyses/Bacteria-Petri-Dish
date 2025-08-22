#pragma once

#include <vector>
#include <SFML/Graphics.hpp>
#include<Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>

#include "Bacterium.hpp"
#include "Nutriment.hpp"
#include "CircularBody.hpp"

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"

class PetriDish:public CircularBody, public Drawable, public Updatable
{
public:
    PetriDish(double rayon, Vec2d centre);
    PetriDish(const PetriDish& ) = delete;
    PetriDish& operator=(const PetriDish& c) = delete;
    ~PetriDish();

    bool addBacterium(Bacterium*,bool new_born = false);
    bool addNutriment(Nutriment*);
    void update(sf::Time dt);
    void drawOn(sf::RenderTarget& targetWindow) const;
    void reset();

    Nutriment* getNutrimentColliding(CircularBody const& body);
    //Control de la température
    double getTemperature()const;
    void setTemperature(double temp);
    void resetTemperature();
    //Controle de la puissance/GradExp
    double getPuissance()const;
    void setPuissance(double p);
    void resetPuissance();

    double getPositionScore(const Vec2d&) const;




private:
    //----------METHODES PRIVEES----------
    void viderBacteries();
    void viderNutriments();
    void checkNutriments();
    void checkBacteries();
    void afficherNutriments(sf::RenderTarget& targetindow) const;
    void afficherBacteries(sf::RenderTarget& targetWindow) const;
    void viderClones();
    //----------ATTRIBUTS----------
    std::vector<Bacterium *> bacteries;
    std::vector<Nutriment *> nutriments;
    double temperature;
    double puissance;
    std::vector<Bacterium*> clones;


};
