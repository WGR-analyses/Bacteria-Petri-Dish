#pragma once
#include <memory>
#include "Graph.hpp"
#include <vector>
#include <map>

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"

//Structure contenent la le libelle ainsi que le graphe
struct elem {
    std::string libelle;
    std::unique_ptr<Graph> graphe;

};

class Stats:public Drawable, public Updatable
{

public:
    /**
     *  @brief  Constructeur (Permetant d'initialiser le temps de mise à jour du graphe)
     */
    Stats():temps(sf::Time::Zero) {}
    void drawOn(sf::RenderTarget& target) const ;
    void update(sf::Time dt) ;
    /**
     *  @brief  Permet de mettre le graphe id actif
     */
    void setActive(int id);
    /**
     *  @return  Titre du graphe actuel
     */
    std::string getCurrentTitle() const;
    /**
     *  @brief  Permet de passer au graphes suivant (reviens à 0 si on est au dernier graphe)
     */
    void next();
    /**
     *  @brief  Permet de passer au graphe précédent
     */
    void previous();
    /**
     *  @brief  Permet de réinitialiser les graphes
     */
    void reset();
    /**
     * @brief  Permet d'ajouter une graphe
     *
     * @param id     id du graphe
     * @param titre  libelle du graphe
     * @param titres titres des différentes courbes du graphes
     * @param min    valeur minimale
     * @param max    valeur maximale
     * @param size   taille sur l'ecran
     */
    void addGraph(int id,std::string titre,std::vector<std::string> titres,double min,double max,Vec2d size );
private:

    std::map<int,elem> graphes; ///Ensembles des graphes
    int actif; ///Permet de stocker l'index du graphe actuel
    sf::Time temps; ///Compteur mesurant le temps écoulé depuis la dernière mise à jour des graphes

};
