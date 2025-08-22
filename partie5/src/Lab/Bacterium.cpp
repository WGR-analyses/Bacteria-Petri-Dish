#include "Bacterium.hpp"
#include "Application.hpp"
#include "Utility/Utility.hpp"
#include "Random/Random.hpp"

#include "Nutriment.hpp"
#include "NutrimentA.hpp"
#include "NutrimentB.hpp"

#include "NutrimentPoison.hpp"


Bacterium::Bacterium(Quantity energie,const Vec2d& centre,const Vec2d& direction, double rayon,const MutableColor& couleur):CircularBody(centre, rayon),energie(energie),direction(direction),couleur(couleur),
    abstinence(false),temps(sf::Time::Zero)
{

}

bool Bacterium::estMorte()const
{

    return (energie<=0);
}

Quantity Bacterium::getDivision_energie()const
{
    return getConfig()["energy"]["division"].toDouble();
}
sf::Time Bacterium::getMeal_delay() const
{

    return sf::seconds(getConfig()["meal"]["delay"].toDouble());
}

Quantity Bacterium::getEnergie_deplacement() const
{
    return getConfig()["energy"]["consumption factor"].toDouble();
}



void Bacterium::drawOn(sf::RenderTarget& target) const
{
    //Dessin du cercle
    auto const circle = buildCircle(centre, rayon, couleur.getColor());
    target.draw(circle);



    // Si le mode debug est activé, on affiche aussi la quantité d'ànergie
    if(isDebugOn()) {
        auto const text = buildText(std::to_string((int)energie),Vec2d(centre.x,centre.y+rayon),getAppFont(),15,sf::Color::Black,0);
        target.draw(text);
    }
}
void Bacterium::reset_time()
{
    temps = sf::Time::Zero;
}

//La bacterie consomme de la nourriture (Si elle n'est pas en état d'abstinence)
void Bacterium::consommer(Nutriment* n)
{
    if(abstinence == false && temps>=getMeal_delay()) {
        eat(*n);
        reset_time();
    }

}

void Bacterium::update(sf::Time dt)
{
    temps += dt;



    if(getAppEnv().doesCollideWithDish(*this) || getAppEnv().doesCollideWithObstacle(*this)) {
        direction = -direction;
        // std::cout<<"Prob"<<std::endl;
    }

    move(dt);

    if(getAppEnv().getNutrimentColliding(*this)!=nullptr ) {

        consommer(getAppEnv().getNutrimentColliding(*this));

    }

    //Division
    divide();

}

double Bacterium::consumeEnergy(Quantity qt)
{
    Quantity restante = energie-qt;
    Quantity prelevee = qt;
    if(restante<0) {
        prelevee = energie;
        energie = 0;
    } else energie = restante;

    return prelevee;
}
void Bacterium::addProperty(const std::string& s, MutableNumber mn)
{
    //On teste s'il y a déjà la propriété
    if(parametres.find(s) != parametres.end()) throw std::invalid_argument("Le paramètre:"+s+" se trouve déjà dans la collection");
    parametres[s] = mn;
}
MutableNumber Bacterium::getProperty(const std::string& s)const
{
    auto paire = parametres.find(s);
    if(paire == parametres.end()) throw std::out_of_range("La clé :"+s+" n'existe pas dans la liste de paramètres");
    return paire->second;
}
void Bacterium::mutate()
{
    for (std::map<std::string, MutableNumber>::iterator it = parametres.begin(); it != parametres.end(); ++it) {
        it->second.mutate();
    }
    couleur.mutate();
}
void Bacterium::divide()
{
    if(energie>=getDivision_energie()) {

        //Division
        Bacterium* newbact = clone();
        newbact->consumeEnergy(newbact->energie/2);
        consumeEnergy(energie/2);
        newbact->mutate();
        direction=-direction;

        //Ajout de la nouvelle bactérie
        getAppEnv().addBacterium(newbact,true);

    }
}


Vec2d Bacterium::best_of_N() const
{
    //On génère les N Direction
    double scoreMax = -1;
    Vec2d bestDir;
    for(int i(0); i<N_DIRECTION; ++i) {
        Vec2d dir = Vec2d::fromRandomAngle();
        double score_act = getAppEnv().getPositionScore(centre+dir);
        if( score_act>scoreMax) {
            scoreMax = score_act;
            bestDir = dir;
        }
    }
    return bestDir;

}

void Bacterium::eat(Nutriment& n)
{
    Quantity eaten(n.eatenBy(*this));

    energie+=eaten;
}

Quantity Bacterium::getMaxEatableQuantity()const
{
    return getConfig()["meal"]["max"].toDouble();
}
void Bacterium::addPropNum(std::map<std::string,std::map<std::string,double>> & stats) const
{
    //stats[s::BACTERIA][s::SPEED]+=getProperty("speed").get();

}
