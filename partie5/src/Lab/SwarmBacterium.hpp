#pragma once

#include "Bacterium.hpp"
#include <Utility/DiffEqSolver.hpp>
#include "Swarm.hpp"

class NutrimentA;
class NutrimentB;
class NutrimentPoison;


/*!
 * @class SwarmBacterium
 *
 * @brief La classe permet de modéliser des Bactéries fonctionnant en groupe
 */
class SwarmBacterium:public Bacterium, public DiffEqFunction
{

public:
    /*!
     * @brief Constructeur
     *
     * @param La position du centre
     * @param le groupe auquel apartient la bactérie
     */
    SwarmBacterium(const Vec2d& position,Swarm* s);
    /*!
     * @brief Constructeur de copie
     *
     * @param la bactérie à copier
     */
    SwarmBacterium(const SwarmBacterium& );

    /*!
     * @brief Destructeur
     */
    ~SwarmBacterium()
    {
        swarm->removeSwarmBacterium(this);

    }
    /*!
     * @brief Methode modélisant la force que subit la bactérie
     *
     * @param Le vecteur position
     * @param le vecteur vitesse
     */
    Vec2d f( Vec2d position,Vec2d speed)const;
    /*!
     * @brief Permet de dessiner sur la fenêtre passée en argument la swarmBact
     *
     * @param La fenêtre actuelle
     */
    void drawOn(sf::RenderTarget& target) const;

    j::Value& getConfig() const;
    //DOUBLE DISPATCH
    Quantity eatableQuantity(NutrimentA& nutriment);
    Quantity eatableQuantity(NutrimentB& nutriment);
    Quantity eatableQuantity(NutrimentPoison& nutriment );

    /*!
     * @brief Ajouter +1 à la valeur de l'index [s::SwarmBacterium] de la map
     */
    void addCount(std::map<std::string,int> &)const;

private:

    /*!
     * @brief Permet de récupérer le victeur de vitesse
     */
    Vec2d getSpeedVector() const;

    void move(sf::Time dt) ;
    /*!
     * @brief création d'un clone
     */
    SwarmBacterium* clone() const ;
    Swarm* swarm; ///Swarm de la bactérie


};
