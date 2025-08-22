#include "PetriDish.hpp"
#include <Application.hpp>
#include "math.h"


PetriDish::PetriDish(double rayon, Vec2d centre):CircularBody(centre,rayon)
{
    temperature = getAppConfig()["petri dish"]["temperature"]["default"].toDouble() ;
    resetPuissance();

}
double PetriDish::getTemperature()const
{
    return temperature;
}

bool PetriDish::addBacterium(Bacterium* b,bool new_born)
{
    //On vérifie si la bactérie est un clone
    if(!new_born) {
        if(contains(*b)) {
            bacteries.push_back(b);
            return true;
        }
    } else {
        clones.push_back(b);
        return true;
    }
    return false;
}


bool PetriDish::addNutriment(Nutriment* n)
{
    //Si le nutriment est contenant dans l'asiette, on l'ajoute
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
        if(nutriment->getRadius() == 0) nutriment = nullptr;

    }
    nutriments.erase(std::remove(nutriments.begin(), nutriments.end(), nullptr), nutriments.end());
    //On ajoute les clone crée lors de l'itération précédente et on vide la liste

    if(!clones.empty()) {
        append(clones,bacteries);
        //On vide clones
        viderClones();
    }

    for(auto& bacterie:bacteries) {
        bacterie->update(dt);
        if(bacterie->EstMorte()) bacterie=nullptr;
    }
    bacteries.erase(std::remove(bacteries.begin(), bacteries.end(), nullptr), bacteries.end());

    for(auto& s : swarms) s->update(dt);




}



void PetriDish::drawOn(sf::RenderTarget& targetWindow) const
{
    //Dessins sur la fenêtre
    targetWindow.draw(buildAnnulus(getPosition(),getRadius(),sf::Color::Black,5));
    afficherNutriments(targetWindow);
    afficherBacteries(targetWindow);

}
void PetriDish::afficherNutriments(sf::RenderTarget& targetWindow)const
{
    for( const auto& nutriment:nutriments) {

        nutriment->drawOn(targetWindow);
    }

}
void PetriDish::afficherBacteries(sf::RenderTarget& targetWindow) const
{
    for(const auto& bacterie:bacteries) bacterie->drawOn(targetWindow);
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
    resetPuissance();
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
    viderClones();
    viderSwarms();
}



void PetriDish::setTemperature(double temp)
{
    temperature = temp;
}


Nutriment* PetriDish::getNutrimentColliding(CircularBody const& body)
{
    for(auto nutriment : nutriments) {
        if(nutriment->isColliding(body)) return nutriment;
    }
    return nullptr;
}


double PetriDish::getPositionScore(const Vec2d& pos) const
{
    double score = 0;
    for(auto nutriment:nutriments) {
        score += nutriment->getRadius()/pow(distance(nutriment->getPosition(),pos),getAppEnv().getGradientExponent());
    }
    return score;
}
double PetriDish::getPuissance()const
{
    return puissance;
}
void PetriDish::setPuissance(double p)
{
    puissance = p;

    std::cout<<"la puissance est maintenant: "<<p<<std::endl;
}
void PetriDish::resetPuissance()
{
    puissance = (getAppConfig()["petri dish"]["gradient"]["exponent"]["min"].toDouble()+getAppConfig()["petri dish"]["gradient"]["exponent"]["max"].toDouble())/2.0;
}

void PetriDish::viderClones()
{
    for(auto &clone:clones) clone=nullptr;
    clones.erase(std::remove(clones.begin(), clones.end(), nullptr), clones.end());
    //clones.clear();
}
void PetriDish::addSwarm(Swarm* s)
{
    swarms.push_back(s);
}
void PetriDish::viderSwarms()
{
    for(auto &s:swarms) s=nullptr;
    swarms.erase(std::remove(swarms.begin(), swarms.end(), nullptr), swarms.end());
}


Swarm* PetriDish::getSwarmWithId(std::string id)
{
    for (auto& s:swarms) {
        if(s->getId() == id) return s;
    }
    return nullptr;
}
