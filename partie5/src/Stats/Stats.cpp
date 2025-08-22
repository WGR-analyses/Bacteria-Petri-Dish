#include "Stats/Stats.hpp"
#include "Application.hpp"



void Stats::drawOn(sf::RenderTarget& target) const
{
    //auto v =  graphes.find(actif);
    //graphes.find(actif)->graphe.get()->drawOn(target);
    //const int v = actif;
    //graphes.find(v).second().graphe.get()->drawOn(target);

    //for(auto i = graphes.begin();i!=graphes.end();++i) std::cout<<i->first<<std::endl;
    //t
    graphes.at(actif).graphe.get()->drawOn(target);



}
void Stats::update(sf::Time dt)
{
    if( temps > sf::seconds(getAppConfig()["stats"]["refresh rate"].toDouble())) {
        for(std::map<int,elem>::iterator i=graphes.begin(); i!=graphes.end(); ++i) {

            //Calculer la nouvelle donnée à insérer
            auto new_data = getAppEnv().fetchData(i->second.libelle);
            //Insertion des données dans la série
            i->second.graphe.get()->updateData(temps,new_data);
        }
        temps = sf::Time::Zero;

    }
    temps += dt;

}
void Stats::setActive(int id)
{
    //Si l'id est dans la liste on modifie la clés
    if(id<graphes.size() && id>=0) actif= id;
    //if(findById(id)!=graphes.end()) actif = id;


}
std::string Stats::getCurrentTitle() const
{
    return graphes.at(actif).libelle;

}
void Stats::next()
{
    actif = (actif+1)%graphes.size();

}
void Stats::previous()
{
    actif--;
    if(actif<0)actif = graphes.size()-1;

}

void Stats::reset()
{
    //for(auto& graphe:graphes) graphe.graphe.get()->reset();
    // for (auto &gr:graphes) gr.second().graphe.get()->reset();

    //for(std::map<int,elem>::iterator i = graphes.begin();i!=graphes.end();++i) graphes[*i].graphe.reset();
    for(auto i=graphes.begin(); i!=graphes.end(); ++i) i->second.graphe.get()->reset();

}
void Stats::addGraph(int id,std::string titre,std::vector<std::string> titres,double min,double max,Vec2d size )
{

    graphes[id].graphe.reset(new Graph(titres,size,min,max));
    graphes[id].libelle = titre;
    //graphes[id].graphe ( new Graph(titres,size,min,max));
    setActive(id);
}

