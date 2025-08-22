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

void Lab::addNutriment(Nutriment* n)
{
    boiteDePetri.addNutriment(n);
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
void Lab::addBacterium(Bacterium* b,bool new_born)
{
    boiteDePetri.addBacterium(b,new_born);
}


bool Lab::doesCollideWithDish(CircularBody const& body)
{
    if(contains(body)) return false;
    return true;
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
