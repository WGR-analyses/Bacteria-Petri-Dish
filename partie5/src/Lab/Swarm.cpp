#include "Swarm.hpp"
#include "Application.hpp"
#include "SwarmBacterium.hpp"

Swarm::Swarm(const std::string& id):id(id)
{}

void Swarm::addSwarmBacterium ( SwarmBacterium* b)
{
    if(swarmbacteriums.size()==0) leader = b;
    swarmbacteriums.push_back(b);
}
void Swarm::removeSwarmBacterium ( SwarmBacterium* b)
{
    //On recherche si la bactérie se trouve dans la liste:
    for(auto& bact:swarmbacteriums) {
        if(bact == b) {
            if(isLeader(b)) {

                leader =selectLeader();
                //Recherche nouveau leader:

            }
            bact = nullptr;
        }
    }
    swarmbacteriums.erase(std::remove(swarmbacteriums.begin(), swarmbacteriums.end(), nullptr), swarmbacteriums.end());
}


void Swarm::update(sf::Time dt)
{
    //On choisit comme bactérie maitre celle qui a le plus grand score

    leader = selectLeader();

}

SwarmBacterium* Swarm::selectLeader()
{
    //On choisit comme bactérie maitre celle qui a le plus grand score
    double score_max = -1;
    SwarmBacterium* max = nullptr;
    for (auto & b : swarmbacteriums) {
        if( getAppEnv().getPositionScore(b->getPosition())>score_max) {
            max = b;
            score_max = getAppEnv().getPositionScore(b->getPosition());
        }
    }
    return max;
}

Vec2d Swarm::getPositionLeader()const
{

    return leader->getPosition();
}
j::Value& Swarm::getConfig() const
{
    return getAppConfig()["swarms"];
}


MutableColor Swarm::getCouleur()
{
    return MutableColor(getConfig()[id]["color"]);

}

bool Swarm::isLeader(const SwarmBacterium* b) const
{

    return (leader==b);
}


std::string Swarm::getId()const
{
    return id;
}

double Swarm::getCoeffForce()const
{
    return getConfig()[id]["force factor"].toDouble();
}
