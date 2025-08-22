#include "PoisonBacterium.hpp"
#include "Application.hpp"
#include "Random/Random.hpp"

#include "Utility/MutableColor.hpp"
#include <cmath>
#include <JSON/JSON.hpp>

#include "NutrimentA.hpp"
#include "NutrimentB.hpp"
#include "NutrimentPoison.hpp"

//On initialise également les autres valeurs à l'aide du fichier de configuration
PoisonBacterium::PoisonBacterium(const Vec2d& position):
    Bacterium(uniform((getConfig()["energy"]["min"]).toDouble(),(getConfig()["energy"]["max"]).toDouble()),position,Vec2d::fromRandomAngle(),uniform(getConfig()["radius"]["min"].toDouble(),getConfig()["radius"]["max"].toDouble()),MutableColor(getConfig()["color"]))
{
    initProperty();

}


PoisonBacterium::PoisonBacterium(const PoisonBacterium& b):Bacterium(b.energie,b.centre,b.direction,b.rayon,b.couleur)
{
    initProperty();
}
void PoisonBacterium::initProperty()
{
}

Vec2d PoisonBacterium::f(Vec2d position,Vec2d speed)const
{
    return Vec2d(0,0);
}

Vec2d PoisonBacterium::getSpeedVector() const
{
    return direction*getConfig()["speed"]["initial"].toDouble();
}
j::Value& PoisonBacterium::getConfig()const
{
    return getAppConfig()["poison bacterium"];
}


void PoisonBacterium::drawOn(sf::RenderTarget& target) const
{
    Bacterium::drawOn(target);

}

void PoisonBacterium::move(sf::Time dt)
{


    DiffEqResult nouveau = stepDiffEq(centre,getSpeedVector(),dt,*this);
    //On ne fait le déplacement que si le déplacement est suffisant
    if(sqrt((nouveau.position-centre).length())>0.0001) {
        //Baisse d'énergie due au déplacement
        consumeEnergy((nouveau.position-centre).length()*getEnergie_deplacement());
        //On modifie les variables
        setPosition(nouveau.position);
    }

//Changement de la direction
    direction = best_of_N();
    //Si la bactérie possède assez d'énergie elle lâche du poison
    if(energie> getConfig()["poison"]["release energy"].toDouble()) {
        //generation de la quantité de poison
        double poisonQuantity(uniform(getConfig()["poison"]["min energy"].toDouble(),getConfig()["poison"]["max energy"].toDouble()));

        //On place le nutriment si possible (se trouve au bon endroit et on prèlève de l'énergie le facteur *1.5 permet à la bactérie de projete


        if(getAppEnv().addNutriment(new NutrimentPoison(poisonQuantity,centre-(rayon+poisonQuantity)*1.5*direction)))   consumeEnergy(poisonQuantity);
    }

}

Bacterium* PoisonBacterium::clone() const
{
    return new PoisonBacterium(*this);

}


Quantity PoisonBacterium::eatableQuantity(NutrimentA& nutriment)
{
    return nutriment.eatenBy(*this);
}
Quantity PoisonBacterium::eatableQuantity(NutrimentB& nutriment)
{
    return nutriment.eatenBy(*this);
}


void PoisonBacterium::addCount(std::map<std::string,int> & bact)const
{
    ++bact[s::POISON_BACTERIA];
}


Quantity PoisonBacterium::eatableQuantity(NutrimentPoison& nutriment )
{
    return nutriment.eatenBy(*this);
}
