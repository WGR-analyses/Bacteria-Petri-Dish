#pragma once

#include "Bacterium.hpp"
#include "SimpleBacterium.hpp"
#include "TwitchingBacterium.hpp"


#include "Nutriment.hpp"
/*!
 * @class NutrimentB
 *
 * @brief Nutriment spécialisé
 *
 */
class NutrimentB:public Nutriment
{
public:
    /*!
     * @brief Constructeur
     *
     * @param quantité initiale
     * @param position du centre
     */
    NutrimentB(Quantity quantite,const Vec2d& position);
    //Destructeur
    virtual ~NutrimentB() {}

    j::Value const& getConfig() const;


    //Méthodes permettant  de dicter comment chaque bactérie consomme le nutrimentB
    Quantity eatenBy(SimpleBacterium& bact);
    Quantity eatenBy(TwitchingBacterium& bact);
    Quantity eatenBy(SwarmBacterium& bact);
    Quantity eatenBy(Bacterium& bact);
    Quantity eatenBy(PoisonBacterium& bact) ;

private:
};
