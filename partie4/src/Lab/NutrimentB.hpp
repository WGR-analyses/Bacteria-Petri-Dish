#pragma once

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
    NutrimentB(Quantity quantite,Vec2d position);
    j::Value const& getConfig() const;
private:
};
