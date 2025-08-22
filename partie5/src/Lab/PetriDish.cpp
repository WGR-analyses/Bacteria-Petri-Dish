#include "PetriDish.hpp"
#include <Application.hpp>
#include "math.h"


PetriDish::PetriDish(double rayon, const Vec2d& centre):CircularBody(centre,rayon)
{
    temperature = getAppConfig()["petri dish"]["temperature"]["default"].toDouble() ;
    resetPuissance();

}
double PetriDish::getTemperature()const
{
    return temperature;
}

bool PetriDish::addBacterium(Bacterium* b,bool new_born)
{
    //On vérifie si la bactérie est un clone
    if(!new_born) {
        if(contains(*b)) {
            bacteries.push_back(b);
            return true;
        }
    } else {
        clones.push_back(b);
        return true;
    }
    delete b;
    return false;
}


bool PetriDish::addNutriment(Nutriment* n)
{
    //Si le nutriment est contenant dans l'asiette, on l'ajoute
    if(contains(*n)) {
        nutriments.push_back(n);
        return true;
    }
    delete n;
    return false;
}

void PetriDish::update(sf::Time dt)
{
    for(auto& nutriment:nutriments) {
        nutriment->update(dt);

        if(nutriment->getRadius() == 0) {
            Nutriment* toDelete = nutriment;
            nutriment = nullptr;
            delete toDelete;
        }


    }
    nutriments.erase(std::remove(nutriments.begin(), nutriments.end(), nullptr), nutriments.end());
    //On ajoute les clone crée lors de l'itération précédente et on vide la liste

    if(!clones.empty()) {
        append(clones,bacteries);
        //On vide clones
        viderClones();
    }

    for(auto& bacterie:bacteries) {
        bacterie->update(dt);
        if(bacterie->estMorte()) {
            Bacterium* toDelete = bacterie;
            bacterie=nullptr;
            delete toDelete;

        }

    }
    bacteries.erase(std::remove(bacteries.begin(), bacteries.end(), nullptr), bacteries.end());

    for(auto& s : swarms) s->update(dt);


}



void PetriDish::drawOn(sf::RenderTarget& targetWindow) const
{
    //Dessins sur la fenêtre
    targetWindow.draw(buildAnnulus(getPosition(),getRadius(),sf::Color::Black,5));
    afficherNutriments(targetWindow);
    afficherBacteries(targetWindow);
    afficherObstacles(targetWindow);

}
void PetriDish::afficherNutriments(sf::RenderTarget& targetWindow)const
{
    for( const auto& nutriment:nutriments) {

        nutriment->drawOn(targetWindow);
    }

}
void PetriDish::afficherBacteries(sf::RenderTarget& targetWindow) const
{
    for(const auto& bacterie:bacteries) bacterie->drawOn(targetWindow);
}

void PetriDish::resetTemperature()
{
    temperature = getAppConfig()["petri dish"]["temperature"]["default"].toDouble();
}

void PetriDish::reset()
{
    //Retirer toutes les bactéries et les nutriments
    viderBacteries();
    viderNutriments();
    viderObstacles();
    resetTemperature();
    resetPuissance();

    supprimerClones();
}
void PetriDish::viderBacteries()
{
    //On vide le vector de bacterie
    for(auto &bacterie:bacteries)  delete bacterie;
    bacteries.clear();
}
void PetriDish::viderNutriments()
{
    //On vide le vector de nutriment
    for(auto &nutriment : nutriments)  delete nutriment;
    nutriments.clear();
}

PetriDish::~PetriDish()
{
    viderBacteries();
    viderNutriments();
    viderSwarms();
    viderObstacles();
    supprimerClones();
}



void PetriDish::setTemperature(double temp)
{
    temperature = temp;
}


Nutriment* PetriDish::getNutrimentColliding(CircularBody const& body)
{
    for(auto nutriment : nutriments) {
        if(nutriment->isColliding(body)) return nutriment;
    }
    return nullptr;
}


double PetriDish::getPositionScore(const Vec2d& pos) const
{
    double score = 0;
    for(auto nutriment:nutriments) {
        score += nutriment->getRadius()/pow(distance(nutriment->getPosition(),pos),getAppEnv().getGradientExponent());
    }
    return score;
}
double PetriDish::getPuissance()const
{
    return puissance;
}
void PetriDish::setPuissance(double p)
{
    puissance = p;

}
void PetriDish::resetPuissance()
{
    puissance = (getAppConfig()["petri dish"]["gradient"]["exponent"]["min"].toDouble()+getAppConfig()["petri dish"]["gradient"]["exponent"]["max"].toDouble())/2.0;
}

void PetriDish::viderClones()
{
    for(auto &clone:clones) clone=nullptr;
    clones.erase(std::remove(clones.begin(), clones.end(), nullptr), clones.end());
    //clones.clear();
    /*for(auto & clone:clones) delete clone;
    clones.clear();*/
}
void PetriDish::addSwarm(Swarm* s)
{
    swarms.push_back(s);
}
void PetriDish::viderSwarms()
{
    for(auto& s :swarms) delete s;
    swarms.clear();
}


Swarm* PetriDish::getSwarmWithId(std::string id)
{
    for (auto& s:swarms) {
        if(s->getId() == id) return s;
    }
    return nullptr;
}


std::map<std::string,int> PetriDish::getBacteriumInstances()const
{
    std::map<std::string,int> Bacts ;//= {{s::SIMPLE_BACTERIA,0},{s::TWITCHING_BACTERIA,0},{s::SWARM_BACTERIA,0}};
    //On boucle sur l'ensemble des bactéries
    for(const auto& bact:bacteries) {
        //On appel un méthode polymorphique qui va modifier / ajouter +1 le nombre de bactéries du type voulu
        bact->addCount(Bacts);
    }

    return Bacts;
}
size_t PetriDish::getNutrimentInstances()const
{
    return nutriments.size();
}
double PetriDish::getNutrimentQuantity()const
{
    Quantity qt = 0;
    for(const auto& nut:nutriments) qt += nut->getQuantity();
    return qt;
}
std::map<std::string,std::map<std::string,double>> PetriDish::getBacteriumMutablesStats()const
{
    //On récupère le nombre de chaques types de bactéries
    std::map<std::string,int> nbBact = getBacteriumInstances();
    //Map qui contient en index le type de paramètre et en valeur une map qui contient le libelle du paramètre mutable et sa valeur
    std::map<std::string,std::map<std::string,double>> stats;
    for(const auto& bact:bacteries) {
        bact->addPropNum(stats);
    }

    for(auto i = nbBact.begin(); i!=nbBact.end(); ++i) {
        //On récupère le nombre de bactéries correspondant
        double nb = i->second;

        for(auto j = stats[i->first].begin(); j!=stats[i->first].end(); ++j) {
            //On faut la moyenne (sauf pour la vitesse, car les stats de la vitesses se font pas forcément sur un seul type de bactérie)
            if(j->first != s::BACTERIA) j->second /=nb;
        }
    }
    //Ici on traite le cas de la vitesse  qui se trouve sous s::Bacterium, le sous index num représente le nombre de bactérie dont la vitesse est une paramètre mutable
    if( stats[s::BACTERIA]["num"] !=0)stats[s::BACTERIA]["speed"]/= stats[s::BACTERIA]["num"];

    return stats;
}


void PetriDish::viderObstacles()
{

    for(auto &ob:obstacles) delete ob;
    obstacles.clear();

}
bool PetriDish::doesColideWithObstacle(const CircularBody& body)
{
    for(const auto& obs:obstacles) {
        if(obs->isColliding(body)) return true;
    }
    return false;
}

bool PetriDish::addObstacle(Obstacle* ob)
{
    //on vérifie si l'obstacle qu'on essaye de dessiner est dans l'assiette :
    if(!contains(*ob)) {
        delete ob;
        return false;
    }
    obstacles.push_back(ob);
    return true;
}

void PetriDish::afficherObstacles(sf::RenderTarget& targetWindow) const
{

    for(const auto& ob:obstacles) ob->drawOn(targetWindow);
}
void PetriDish::supprimerClones()
{
    for(auto & clone:clones) delete clone;
    clones.clear();
}
