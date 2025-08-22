#include "SimpleBacterium.hpp"
#include "Application.hpp"
#include "Random/Random.hpp"

#include "Utility/MutableColor.hpp"
#include <cmath>
#include <JSON/JSON.hpp>



SimpleBacterium::SimpleBacterium(Vec2d position):
    Bacterium(uniform((getConfig()["energy"]["min"]).toDouble(),(getConfig()["energy"]["max"]).toDouble()),position,Vec2d::fromRandomAngle(),uniform(getConfig()["radius"]["min"].toDouble(),getConfig()["radius"]["max"].toDouble()),MutableColor(getConfig()["color"])),
    tempsBasculement(sf::Time::Zero)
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
    //Vec2d nouvelle_vitesse = get
    DiffEqResult nouveau = stepDiffEq(centre,getSpeedVector(),dt,*this);
    //On ne fait le déplacement que si le déplacement est suffisant
    if(sqrt((nouveau.position-centre).length())>0.0001) {
        //Baisse d'énergie due au déplacement
        consumeEnergy((nouveau.position-centre).length()*getEnergie_deplacement());
        //On modifie les variables
        setPosition(nouveau.position);
    }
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
    if(getConfig()["tumble"]["algo"].toString() == "best of N") best_of_N(N_DIRECTION);
    else if(getConfig()["tumble"]["algo"].toString() =="single random vector" ) single_random_vector();

    //On réinitialise le temps
    tempsBasculement = sf::Time::Zero;

}
void SimpleBacterium::best_of_N(int N)
{
    //On génère les N Direction
    //std::array<Vec2d,N> directions;
    double scoreMax = -1;
    Vec2d bestDir;
    for(int i(0); i<N; ++i) {
        Vec2d dir = Vec2d::fromRandomAngle();
        double score_act = getAppEnv().getPositionScore(centre+dir);
        if( score_act>scoreMax) {
            scoreMax = score_act;
            bestDir = dir;
        }
    }
    direction = bestDir;

}

void SimpleBacterium::single_random_vector()
{
    direction = Vec2d::fromRandomAngle();
}

SimpleBacterium::SimpleBacterium(const SimpleBacterium& b):Bacterium(b.energie,b.centre,b.direction,b.rayon,b.couleur),tempsBasculement(sf::Time::Zero)
{
    addProperty("speed",MutableNumber(getConfig()["speed"]["initial"].toDouble(),getConfig()["speed"]["rate"].toDouble(),getConfig()["speed"]["sigma"].toDouble(),true,false,0));
    addProperty("tumble better",MutableNumber(getConfig()["tumble"]["better"]["initial"].toDouble(),getConfig()["tumble"]["better"]["rate"].toDouble(),getConfig()["tumble"]["better"]["sigma"].toDouble(),true,false,0));
    addProperty("tumble worse",MutableNumber(getConfig()["tumble"]["worse"]["initial"].toDouble(),getConfig()["tumble"]["worse"]["rate"].toDouble(),getConfig()["tumble"]["worse"]["sigma"].toDouble(),true,false,0));
}
