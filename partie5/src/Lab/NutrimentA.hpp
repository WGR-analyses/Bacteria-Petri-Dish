#pragma once



#include "Nutriment.hpp"



#include "Bacterium.hpp"
#include "SimpleBacterium.hpp"
#include "TwitchingBacterium.hpp"
#include "SwarmBacterium.hpp"


/*!
 * @class NutrimentA
 *
 * @brief Nutriment spécialisé
 *
 */
class NutrimentA:public Nutriment
{
public:
    /*!
     * @brief Constructeur
     *
     * @param quantité initiale
     * @param position du centre
     */
    NutrimentA(Quantity quantite,const Vec2d& position);

    virtual ~NutrimentA() {}
    //Méthodes permettant  de dicter comment chaque bactérie consomme le nutrimentB
    Quantity eatenBy(Bacterium& bact);
    Quantity eatenBy(SimpleBacterium& bact);
    Quantity eatenBy(TwitchingBacterium& bact);
    Quantity eatenBy(SwarmBacterium& bact);
    Quantity eatenBy(PoisonBacterium& bact) ;


    j::Value const& getConfig() const ;
private:

};
