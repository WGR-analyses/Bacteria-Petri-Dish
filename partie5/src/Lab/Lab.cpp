#include "Lab.hpp"
#include "Application.hpp"
#include "Utility/Vec2d.hpp"



Lab::Lab():boiteDePetri(getApp().getLabSize().x/2,getApp().getCentre())
{

}

void Lab::update(sf::Time dt)
{
    boiteDePetri.update(dt);
    gen.update(dt);
}
void Lab::drawOn(sf::RenderTarget& targetWindow) const
{
    boiteDePetri.drawOn(targetWindow);
}

void Lab::reset()
{
    boiteDePetri.reset();
    gen.reset();
}

bool Lab::contains(const CircularBody&  b)
{
    return boiteDePetri.contains(b);
}

bool Lab::addNutriment(Nutriment* n)
{
    return boiteDePetri.addNutriment(n);
}

double Lab::getTemperature()const
{
    return boiteDePetri.getTemperature();
}

void Lab::decreaseTemperature()
{
    double delta = getAppConfig()["petri dish"]["temperature"]["delta"].toDouble();
    boiteDePetri.setTemperature(getTemperature()-delta);
}
void Lab::increaseTemperature()
{
    double delta = getAppConfig()["petri dish"]["temperature"]["delta"].toDouble();
    boiteDePetri.setTemperature(getTemperature()+delta);
}

void Lab::resetControls()
{
    boiteDePetri.resetTemperature();
    boiteDePetri.resetPuissance();
}
bool Lab::addBacterium(Bacterium* b,bool new_born)
{

    return boiteDePetri.addBacterium(b,new_born);
}
bool Lab::doesCollideWithObstacle(CircularBody const& body)
{
    return (boiteDePetri.doesColideWithObstacle(body));
}

bool Lab::doesCollideWithDish(CircularBody const& body)
{
    /* if(contains(body)) return false;
     return true;*/

    return (!contains(body));
}

Nutriment* Lab::getNutrimentColliding(CircularBody const& body)
{
    return boiteDePetri.getNutrimentColliding(body);
}

double Lab::getPositionScore(const Vec2d& pos) const
{
    return boiteDePetri.getPositionScore(pos);
}
double Lab::getGradientExponent()const
{
    return boiteDePetri.getPuissance();
}
void Lab::decreaseGradientExponent()
{
    double delta(getAppConfig()["petri dish"]["gradient"]["exponent"]["delta"].toDouble());
    boiteDePetri.setPuissance(getGradientExponent()-delta);


}
void Lab::increaseGradientExponent()
{

    double delta(getAppConfig()["petri dish"]["gradient"]["exponent"]["delta"].toDouble());
    boiteDePetri.setPuissance(getGradientExponent()+delta);

}

void Lab::addSwarm(Swarm* s)
{
    boiteDePetri.addSwarm(s);
}


Swarm* Lab::getSwarmWithId(std::string id)
{
    return boiteDePetri.getSwarmWithId(id);
}


std::unordered_map<std::string, double> Lab::fetchData(const std::string & titre) const
{
    //On récupère les données en fonction du graphe passé en paramètre et on retourne les nouvelles doonées
    if(titre == s::GENERAL) {
        //On récupère le nombre de chaques types de bactéries
        auto bacts = boiteDePetri.getBacteriumInstances();
        return {{s::SIMPLE_BACTERIA,bacts[s::SIMPLE_BACTERIA]},{s::TWITCHING_BACTERIA,bacts[s::TWITCHING_BACTERIA]},{s::SWARM_BACTERIA,bacts[s::SWARM_BACTERIA]},{s::POISON_BACTERIA,bacts[s::POISON_BACTERIA]},{s::NUTRIMENT_SOURCES,boiteDePetri.getNutrimentInstances()},{s::DISH_TEMPERATURE,getTemperature()}};
    } else if(titre== s::NUTRIMENT_QUANTITY) {

        return {{s::NUTRIMENT_QUANTITY,boiteDePetri.getNutrimentQuantity()}};
    } else if(titre == s::SIMPLE_BACTERIA) {
        //On récupère les propriétés mutables
        std::map<std::string,std::map<std::string,double>> stats = boiteDePetri.getBacteriumMutablesStats();
        return {{s::BETTER,stats[s::SIMPLE_BACTERIA][s::BETTER]},{s::WORSE,stats[s::SIMPLE_BACTERIA][s::WORSE]}};

    } else if(titre == s::TWITCHING_BACTERIA) {
        //On récupère les propriétés mutables
        std::map<std::string,std::map<std::string,double>> stats = boiteDePetri.getBacteriumMutablesStats();
        return {{s::TENTACLE_LENGTH,stats[s::TWITCHING_BACTERIA][s::TENTACLE_LENGTH]},{s::TENTACLE_SPEED,stats[s::TWITCHING_BACTERIA][s::TENTACLE_SPEED]}};


    } else if(titre == s::BACTERIA) {
        std::map<std::string,std::map<std::string,double>> stats = boiteDePetri.getBacteriumMutablesStats();
        return {{s::SPEED,stats[s::BACTERIA]["speed"]}};
    }

    return {};
}

bool Lab::addObstacle(Obstacle* ob)
{
    return boiteDePetri.addObstacle(ob);
}
