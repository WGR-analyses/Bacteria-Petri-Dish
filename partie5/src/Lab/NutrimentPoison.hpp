#pragma once



#include "Nutriment.hpp"



#include "Bacterium.hpp"
#include "SimpleBacterium.hpp"
#include "TwitchingBacterium.hpp"
#include "SwarmBacterium.hpp"


/*!
 * @class NutrimentPoison
 *
 * @brief représente du poison
 *
 */
class NutrimentPoison:public Nutriment
{
public:
    /*!
     * @brief Constructeur
     *
     * @param quantité initiale
     * @param position du centre
     */
    NutrimentPoison(Quantity quantite,const Vec2d& position);

    virtual ~NutrimentPoison() {}
    //Méthodes permettant  de dicter comment chaque bactérie consomme le nutrimentPoison
    Quantity eatenBy(Bacterium& bact);
    Quantity eatenBy(SimpleBacterium& bact);
    Quantity eatenBy(TwitchingBacterium& bact);
    Quantity eatenBy(SwarmBacterium& bact);
    Quantity eatenBy(PoisonBacterium& bact) ;

    j::Value const& getConfig() const ;
private:



};
