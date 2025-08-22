#include "TwitchingBacterium.hpp"

#include "Application.hpp"
#include "Random/Random.hpp"

#include "NutrimentA.hpp"
#include "NutrimentB.hpp"
#include "NutrimentPoison.hpp"

TwitchingBacterium::TwitchingBacterium(const Vec2d& position):Bacterium(uniform((getConfig()["energy"]["min"]).toDouble(),(getConfig()["energy"]["max"]).toDouble()),position,Vec2d::fromRandomAngle(),uniform(getConfig()["radius"]["min"].toDouble(),getConfig()["radius"]["max"].toDouble()),MutableColor(getConfig()["color"]))
    ,grapin(centre,rayon/4),etat(IDLE)
{
    initProperty();
}
TwitchingBacterium::TwitchingBacterium(const TwitchingBacterium& b):Bacterium(b.energie,b.centre,b.direction,b.rayon,b.couleur), grapin(centre,rayon/4),etat(IDLE)
{

    initProperty();
}

void TwitchingBacterium::initProperty()
{
    addProperty("speed",MutableNumber(getConfig()["tentacle"]["speed"]["initial"].toDouble(),getConfig()["tentacle"]["speed"]["rate"].toDouble(),getConfig()["tentacle"]["speed"]["sigma"].toDouble(),true,false,0));
    addProperty("tentacle",MutableNumber(getConfig()["tentacle"]["length"]["initial"].toDouble(),getConfig()["tentacle"]["length"]["rate"].toDouble(),getConfig()["tentacle"]["length"]["sigma"].toDouble(),true,false,0));

}

j::Value& TwitchingBacterium::getConfig() const
{
    return getAppConfig()["twitching bacterium"];
}
Quantity TwitchingBacterium::getEnergie_deplacement() const
{
    return getConfig() ["energy"]["consumption factor"]["move"].toDouble();
}
Quantity TwitchingBacterium::getEnergie_tentacle()const
{
    return getConfig() ["energy"]["consumption factor"]["tentacle"].toDouble();
}

void TwitchingBacterium::move(sf::Time dt)
{
    switch (etat) {
    case IDLE:
        etat = WAIT_TO_DEPLOY; //Passage à l'état suivant
        break;
    case WAIT_TO_DEPLOY:
        direction = best_of_N(); //Choix de la meilleure direction
        etat = DEPLOY;
        break;
    case DEPLOY:

        //Le grapin ne doit pas sortir de l'assiette et ne doit pas non plus être plus long que la longueur max:
        if(!(getAppEnv().doesCollideWithDish(grapin) ||getTentacleLength()>getProperty("tentacle").get() || getAppEnv().doesCollideWithObstacle(grapin))) {
            moveGrip(direction*getProperty("speed").get()*dt.asSeconds()); //On bouge le grapin
            consumeEnergy(getEnergie_tentacle()*getProperty("speed").get()*dt.asSeconds());//Faire perde l'énergie à la bactérie
            //Tester s'il y a collision avec un source de nutriments et chosir l'etat
            if(getAppEnv().getNutrimentColliding(grapin) != nullptr) etat = ATTRACT;

        } else etat = RETRACT;
        break;
    case ATTRACT://Tester si la source de nutriment du grapin est toujours la
        if(getAppEnv().getNutrimentColliding(grapin) != nullptr) {
            //Teste si la bactérie est en contact :
            if(getAppEnv().getNutrimentColliding(*this)!=nullptr) etat = EAT;
            else {
                CircularBody::move(getGrapinDir()*getProperty("speed").get()*getConfig()["speed factor"].toDouble()*dt.asSeconds()); //La bactérie se déplace
                consumeEnergy(getEnergie_deplacement());//La bactérie perd de l'énergie en raison du déplacement
            }

        } else etat = RETRACT; // Le grapin ne touche plus la bactérie

        break;
    case RETRACT:
        if(distance(grapin.getPosition(),getPosition())<=getRadius()) etat = IDLE;
        else {
            moveGrip((-getGrapinDir())*getProperty("speed").get()*dt.asSeconds());
            consumeEnergy(getEnergie_tentacle()*getProperty("speed").get()*dt.asSeconds());//Faire perde l'énergie à la bactérie
        }
        break;
    case EAT:
        if(getAppEnv().getNutrimentColliding(*this)==nullptr) etat = IDLE;
        break;
    }

}
Bacterium* TwitchingBacterium::clone() const
{
    return new TwitchingBacterium(*this);
}
void TwitchingBacterium::drawOn(sf::RenderTarget& target) const
{
    Bacterium::drawOn(target);
    //Dessin du tentacule
    auto line = buildLine(centre, grapin.getPosition(), couleur.getColor(), 1);
    target.draw(line);
}
void TwitchingBacterium::moveGrip(const Vec2d& pos)
{
    grapin.move(pos);
}



Vec2d TwitchingBacterium::getGrapinDir()
{
    return (grapin.getPosition()-getPosition()).normalised();
}


double TwitchingBacterium::getTentacleLength()
{
    return abs(distance(getPosition(),grapin.getPosition())-getRadius());
}


Quantity TwitchingBacterium::eatableQuantity(NutrimentA& nutriment)
{
    return nutriment.eatenBy(*this);
}
Quantity TwitchingBacterium::eatableQuantity(NutrimentB& nutriment)
{
    return nutriment.eatenBy(*this);
}
void TwitchingBacterium::addCount(std::map<std::string,int> & bact)const
{
    ++bact[s::TWITCHING_BACTERIA];
}

void TwitchingBacterium::addPropNum(std::map<std::string,std::map<std::string,double>> & stats) const
{
    stats[s::TWITCHING_BACTERIA][s::TENTACLE_LENGTH]+=getProperty("tentacle").get();
    stats[s::TWITCHING_BACTERIA][s::TENTACLE_SPEED]+=getProperty("speed").get();
}

Quantity TwitchingBacterium::eatableQuantity(NutrimentPoison& nutriment )
{
    return nutriment.eatenBy(*this);
}
