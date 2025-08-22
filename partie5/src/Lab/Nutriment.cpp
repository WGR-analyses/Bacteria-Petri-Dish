#include "Nutriment.hpp"
#include <Application.hpp>
#include <string>
#include <iostream>


Nutriment::Nutriment(Quantity quantite,const Vec2d& position):quantite(quantite),CircularBody(position,quantite) {}
Quantity Nutriment::takeQuantity(Quantity q)
{
    Quantity restante = quantite-q;
    Quantity prelevee = q;
    if(restante<0) {

        prelevee = quantite;
        quantite = 0;
    } else quantite = restante;
    setRadius(calculerRayon());
    return prelevee;
}
void Nutriment::setQuantity(Quantity q)
{
    if (q<=0) quantite=0;
    else quantite = q;
    setRadius(calculerRayon());
}
void Nutriment::drawOn(sf::RenderTarget& target) const
{

    auto const& texture = getAppTexture(getConfig()["texture"].toString());
    auto nutrimentSprite = buildSprite(getPosition(),6,texture);
    nutrimentSprite.setScale(2*getRadius()/texture.getSize().x,2*getRadius()/texture.getSize().y);

    target.draw(nutrimentSprite);
    // Si le mode debug est activé, on affiche aussi le texte
    if(isDebugOn()) {
        //On affiche le texte au dessus de l'objet
        auto const text = buildText(std::to_string((int)quantite),Vec2d(getPosition().x,getPosition().y+getRadius()),getAppFont(),15,sf::Color::Black,0);
        target.draw(text);
    }
}

j::Value const& Nutriment::getConfig() const
{
    return getAppConfig()["nutriments"];
}

double Nutriment::calculerRayon()
{
    //relation linéaire entre rayon et quantité
    return quantite;
}

void Nutriment::update(sf::Time dt)
{

    double minTemp = (getConfig()["growth"]["min temperature"]).toDouble();
    double maxTemp =getConfig()["growth"]["max temperature"].toDouble();
    double maxSize = 2*(getConfig()["quantity"]["max"].toDouble());
    double temp = getAppEnv().getTemperature();
    if((minTemp<=temp&&temp<=maxTemp) && quantite<=maxSize && getAppEnv().contains(*this) ) {
        auto growth = getConfig()["growth"]["speed"].toDouble() * dt.asSeconds();
        setQuantity(quantite+growth);
    }
}
double Nutriment::getQuantity()const
{
    return quantite;
}
