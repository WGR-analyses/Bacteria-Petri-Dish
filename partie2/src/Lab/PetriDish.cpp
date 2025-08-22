#include "PetriDish.hpp"
#include <Application.hpp>

PetriDish::PetriDish(double rayon, Vec2d centre):CircularBody(centre,rayon)
{
    temperature = getAppConfig()["petri dish"]["temperature"]["default"].toDouble() ;

}
double PetriDish::getTemperature()const
{
    return temperature;
}
bool PetriDish::addBacterium(Bacterium*)
{
    //Ajout des bactéries
}
bool PetriDish::addNutriment(Nutriment* n)
{
    if(contains(*n)) {
        nutriments.push_back(n);
        return true;
    }
    return false;
}
void PetriDish::update(sf::Time dt)
{
    for(auto& nutriment:nutriments) {
        nutriment->update(dt);
    }
    //Permet de supprimer la nourriture ayant une quantité nulle
    checkNutriments();

}
void PetriDish::checkNutriments()
{
    for(size_t i=0; i<nutriments.size(); ++i) {
        if(nutriments[i]->getRadius() == 0) {
            delete nutriments[i];
            nutriments.erase(nutriments.begin()+i);
        }
    }
}
void PetriDish::drawOn(sf::RenderTarget& targetWindow) const
{
    //Dessins sur la fenêtre
    targetWindow.draw(buildAnnulus(getPosition(),getRadius(),sf::Color::Black,5));
    afficherNutriments(targetWindow);

}
void PetriDish::afficherNutriments(sf::RenderTarget& targetWindow)const
{
    for( const auto& nutriment:nutriments) {

        nutriment->drawOn(targetWindow);
    }
    //checkNutriments();
}

void PetriDish::resetTemperature()
{
    temperature = getAppConfig()["petri dish"]["temperature"]["default"].toDouble();
}

void PetriDish::reset()
{
    //Retirer toutes les bactéries et les nutriments
    viderBacteries();
    viderNutriments();
    resetTemperature();
}
void PetriDish::viderBacteries()
{
    //On vide le vector de bacterie
    for(auto &bacterie:bacteries)  delete bacterie;
    bacteries.clear();
}
void PetriDish::viderNutriments()
{
    //On vide le vector de nutriment
    for(auto &nutriment : nutriments)  delete nutriment;
    nutriments.clear();
}

PetriDish::~PetriDish()
{
    viderBacteries();
    viderNutriments();
}



void PetriDish::setTemperature(double temp)
{
    temperature = temp;
}
