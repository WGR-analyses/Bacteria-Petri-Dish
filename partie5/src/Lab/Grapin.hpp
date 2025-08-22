#pragma once

#include "Lab/CircularBody.hpp"
#include "Utility/Vec2d.hpp"

/*!
 * @class Grapin
 *
 * @brief La classe permet de modéliser des grapins qui sont des corps circulaires
 *
 */
class Grapin:public CircularBody
{
public:
    /*!
     * @brief Constructeur
     *
     * @param Vec2d centre : position du centre
     * @param double rayon : rayon
     */
    Grapin(const Vec2d& centre,double rayon);
private:

};
