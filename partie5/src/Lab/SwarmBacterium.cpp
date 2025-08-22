#include "SwarmBacterium.hpp"
#include "Application.hpp"
#include <Random/Random.hpp>

#include "NutrimentA.hpp"
#include "NutrimentB.hpp"

#include "NutrimentPoison.hpp"

SwarmBacterium::SwarmBacterium(const Vec2d& position,Swarm* s): Bacterium(uniform((getConfig()["energy"]["min"]).toDouble(),(getConfig()["energy"]["max"]).toDouble()),position,Vec2d::fromRandomAngle(),uniform(getConfig()["radius"]["min"].toDouble(),getConfig()["radius"]["max"].toDouble()),MutableColor(getConfig()["color"]))
    ,swarm(s)
{
    swarm->addSwarmBacterium(this);

}
SwarmBacterium::SwarmBacterium(const SwarmBacterium& sb):Bacterium(sb.energie,sb.centre,sb.direction,sb.rayon,sb.couleur),swarm(sb.swarm)
{
    swarm->addSwarmBacterium(this);
}


Vec2d SwarmBacterium::f(Vec2d position,Vec2d speed)const
{

    return swarm->getCoeffForce()*(swarm->getPositionLeader()-getPosition());

}

SwarmBacterium* SwarmBacterium::clone() const
{
    return new SwarmBacterium(*this);
}

j::Value& SwarmBacterium::getConfig() const
{
    return getAppConfig()["swarm bacterium"];
}

void SwarmBacterium::drawOn(sf::RenderTarget& target) const
{
    Bacterium::drawOn(target);

    if(isDebugOn()) {
        //Dessin d'un cercle autour de la bactérie leader
        if(swarm->isLeader(this)) {
            target.draw(buildAnnulus(getPosition(),getRadius()+5,sf::Color::Red,3));
        }

    }
}


void SwarmBacterium::move(sf::Time dt)
{
    //Calcul de la nouvelle position et de la nouvelle vitesse


    DiffEqResult nouveau = stepDiffEq(centre,getSpeedVector(),dt,*this);

    //Si jamais la bactérie touche un obstacle, il n'y a plus de force
    if(getAppEnv().doesCollideWithObstacle( CircularBody(nouveau.position,rayon))&&!swarm->isLeader(this)) nouveau.position = centre+dt.asSeconds()*getSpeedVector();


    //On ne fait le déplacement que si le déplacement est suffisant
    if(sqrt((nouveau.position-centre).length())>0.0001) {
        //Baisse d'énergie due au déplacement
        consumeEnergy((nouveau.position-centre).length()*getEnergie_deplacement());
        //On modifie la position
        setPosition(nouveau.position);

    }
    //Choix de la direction
    if(swarm->isLeader(this)) {
        //Sélectionner la bonne direction
        direction = best_of_N();
    }

}
Vec2d SwarmBacterium::getSpeedVector() const
{
    return direction*getConfig()["speed"]["initial"].toDouble();
}

Quantity SwarmBacterium::eatableQuantity(NutrimentA& nutriment)
{
    return nutriment.eatenBy(*this);
}
Quantity SwarmBacterium::eatableQuantity(NutrimentB& nutriment)
{
    return nutriment.eatenBy(*this);
}


void SwarmBacterium::addCount(std::map<std::string,int> & bact)const
{
    ++bact[s::SWARM_BACTERIA];
}

Quantity SwarmBacterium::eatableQuantity(NutrimentPoison& nutriment )
{
    return nutriment.eatenBy(*this);
}
