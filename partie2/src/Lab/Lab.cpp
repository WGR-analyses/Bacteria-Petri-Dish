#include "Lab.hpp"
#include "Application.hpp"
#include "Utility/Vec2d.hpp"



Lab::Lab():boiteDePetri(getApp().getLabSize().x/2,getApp().getCentre())
{

}

void Lab::update(sf::Time dt)
{
    boiteDePetri.update(dt);
}
void Lab::drawOn(sf::RenderTarget& targetWindow) const
{
    boiteDePetri.drawOn(targetWindow);
}

void Lab::reset()
{
    boiteDePetri.reset();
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

void Lab::resetTemperature()
{
    boiteDePetri.resetTemperature();
}
