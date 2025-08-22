#include "NutrimentGenerator.hpp"
#include "Application.hpp"
#include "Random/Random.hpp"
#include "NutrimentA.hpp"
#include "NutrimentB.hpp"

NutrimentGenerator::NutrimentGenerator():temps(sf::Time::Zero) {}
void NutrimentGenerator::reset()
{
    temps = sf::Time::Zero;
}
void NutrimentGenerator::update(sf::Time dt)
{
    temps+=dt;
    if(temps > sf::seconds(getAppConfig()["generator"]["nutriment"]["delay"].toDouble())) {

        temps = sf::Time::Zero;
        //Variables utiles pour la création des nutriments
        Vec2d taille_environnement = getApp().getLabSize();
        double x = normal(taille_environnement.x/2,taille_environnement.x/4 * taille_environnement.x/4);
        double y = normal(taille_environnement.y/2,taille_environnement.y/4 * taille_environnement.y/4);
        Quantity q ;

        double proba = bernoulli(getAppConfig()["generator"]["nutriment"]["prob"].toDouble());
        if(proba == 1) {
            q = uniform(getAppConfig()["nutriments"]["A"]["quantity"]);
            //Generer nutriment A
            getAppEnv().addNutriment(new NutrimentA(q,Vec2d(x,y)));
        } else {
            q = uniform(getAppConfig()["nutriments"]["B"]["quantity"]);
            //Generer nutriment B
            getAppEnv().addNutriment(new NutrimentB(q,Vec2d(x,y)));
        }

    }
}
