include "SimpleBacterium.hpp"
#include "Application.hpp"
#include "Random/Random.hpp"

#include "Utility/MutableColor.hpp"
#include <cmath>
#include <JSON/JSON.hpp>

#include "NutrimentA.hpp"
#include "NutrimentB.hpp"
#include "NutrimentPoison.hpp"

//On initialise également les autres valeurs à l'aide du fichier de configuration
SimpleBacterium::SimpleBacterium(const Vec2d& position):
    Bacterium(uniform((getConfig()["energy"]["min"]).toDouble(),(getConfig()["energy"]["max"]).toDouble()),position,Vec2d::fromRandomAngle(),uniform(getConfig()["radius"]["min"].toDouble(),getConfig()["radius"]["max"].toDouble()),MutableColor(getConfig()["color"])),
    tempsBasculement(sf::Time::Zero),t(uniform(0.0,M_PI)),rotation(direction.angle())
{
    initProperty();

}


SimpleBacterium::SimpleBacterium(const SimpleBacterium& b):Bacterium(b.energie,b.centre,b.direction,b.rayon,b.couleur),tempsBasculement(sf::Time::Zero),t(uniform(0.0,M_PI)), rotation(direction.angle())
{
    initProperty();


}
void SimpleBacterium::initProperty()
{
    addProperty("speed",MutableNumber(getConfig()["speed"]["initial"].toDouble(),getConfig()["speed"]["rate"].toDouble(),getConfig()["speed"]["sigma"].toDouble(),true,false,0));
    addProperty("tumble better",MutableNumber(getConfig()["tumble"]["better"]["initial"].toDouble(),getConfig()["tumble"]["better"]["rate"].toDouble(),getConfig()["tumble"]["better"]["sigma"].toDouble(),true,false,0));
    addProperty("tumble worse",MutableNumber(getConfig()["tumble"]["worse"]["initial"].toDouble(),getConfig()["tumble"]["worse"]["rate"].toDouble(),getConfig()["tumble"]["worse"]["sigma"].toDouble(),true,false,0));
}

Vec2d SimpleBacterium::f(Vec2d position,Vec2d speed)const
{
    return Vec2d(0,0);
}

Vec2d SimpleBacterium::getSpeedVector() const
{
    return direction*getProperty("speed").get();
}
j::Value& SimpleBacterium::getConfig()const
{
    return getAppConfig()["simple bacterium"];
}
sf::VertexArray SimpleBacterium::pointsFlagelle(int N) const
{
    sf::VertexArray set_of_points = sf::VertexArray(sf::LinesStrip);
    set_of_points.append({{static_cast<float>(0.0),static_cast<float>(0.0)},couleur.getColor()});
    for(int i(0); i<N; ++i) {
        set_of_points.append({{static_cast<float>(-i*rayon/10.0),static_cast<float>( rayon*sin(t)*sin(2*i/10.0))}, couleur.getColor()});
    }
    return set_of_points;

}

void SimpleBacterium::drawOn(sf::RenderTarget& target) const
{
    Bacterium::drawOn(target);
    //Flagelle

    //On récupère l'ensemble de points de la flagelle
    sf::VertexArray points = pointsFlagelle(30);

    //Calcul de la translation
    auto transform = sf::Transform();
    transform.translate(centre);

    //On applique la rotation qui est automatiquement mise à jour dans update
    transform.rotate(rotation/DEG_TO_RAD);

    //On dessine le point en lui appliquant les transformations nécessaires
    target.draw(points,transform);
}

void SimpleBacterium::move(sf::Time dt)
{
    //Basculement
    tempsBasculement+=dt;
    if(doitBasculer()) {
        basculement();
    }

    //On stocke le score actuel (qui devient l'ancien score)
    score = getAppEnv().getPositionScore(centre);

    //Calcul de la nouvelle position et de la nouvelle vitesse

    DiffEqResult nouveau = stepDiffEq(centre,getSpeedVector(),dt,*this);
    //On ne fait le déplacement que si le déplacement est suffisant
    if(sqrt((nouveau.position-centre).length())>0.0001) {
        //Baisse d'énergie due au déplacement
        consumeEnergy((nouveau.position-centre).length()*getEnergie_deplacement());
        //On modifie les variables
        setPosition(nouveau.position);
    }
    //Calculs relatifs à la flagelle

    t += 3*(dt.asSeconds());

    //Calcul de la rotation de la flagelle
    auto const angleDiff = angleDelta(direction.angle(), rotation);
    auto dalpha = PI * dt.asSeconds();
    dalpha = std::min(dalpha, std::abs(angleDiff));
    dalpha = std::copysign(dalpha, angleDiff);
    rotation += dalpha;
}

Bacterium* SimpleBacterium::clone() const
{
    return new SimpleBacterium(*this);

}
bool SimpleBacterium::doitBasculer() const
{
    double lambda = getProperty("tumble worse").get();
    if(getAppEnv().getPositionScore(centre)>=score) lambda = getProperty("tumble better").get();

    double proba = 1-exp(-tempsBasculement.asSeconds()/lambda);
    if(bernoulli(proba)==1 )return true;
    return false;
}
void SimpleBacterium::basculement()
{
    if(getConfig()["tumble"]["algo"].toString() == "best of N") direction = best_of_N();
    else if(getConfig()["tumble"]["algo"].toString() =="single random vector" ) single_random_vector();

    //On réinitialise le temps
    tempsBasculement = sf::Time::Zero;

}


void SimpleBacterium::single_random_vector()
{
    direction = Vec2d::fromRandomAngle();
}

Quantity SimpleBacterium::eatableQuantity(NutrimentA& nutriment)
{
    return nutriment.eatenBy(*this);
}
Quantity SimpleBacterium::eatableQuantity(NutrimentB& nutriment)
{
    return nutriment.eatenBy(*this);
}


void SimpleBacterium::addCount(std::map<std::string,int> & bact)const
{
    ++bact[s::SIMPLE_BACTERIA];
}
void SimpleBacterium::addPropNum(std::map<std::string,std::map<std::string,double>> & stats) const
{
    stats[s::SIMPLE_BACTERIA][s::BETTER]+=getProperty("tumble better").get();
    stats[s::SIMPLE_BACTERIA][s::WORSE]+=getProperty("tumble worse").get();

    stats[s::BACTERIA]["speed"]+=getProperty("speed").get();
    //Incrément le compteur des bactéries qui ont la vitesses comme paramètre mutable
    stats[s::BACTERIA]["num"]++;
}

Quantity SimpleBacterium::eatableQuantity(NutrimentPoison& nutriment )
{
    return nutriment.eatenBy(*this);
}
