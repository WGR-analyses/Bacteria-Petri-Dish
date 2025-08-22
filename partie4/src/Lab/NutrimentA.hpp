#pragma once

#include "Nutriment.hpp"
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
    NutrimentA(Quantity quantite,Vec2d position);

    j::Value const& getConfig() const ;
private:

};
