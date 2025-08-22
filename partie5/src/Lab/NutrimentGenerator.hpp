#pragma once

#include<SFML/Graphics.hpp>
#include "Interface/Updatable.hpp"

/*!
 * @class NutrimentGenerator
 *
 * @brief La classe permet de modéliser des nutriments qui sont des corps circulaire drawable et updatable
 */
class NutrimentGenerator: public Updatable
{
public:
    /*!
     * @brief Constructor
     */
    NutrimentGenerator();
    /*!
     * @brief Permet de générer des nutriments
     *
     * @param temps écoulé depuis la dernière mise à jour
     */
    void update(sf::Time dt);
    /*!
     * @brief Permet permet de remettre le compteur (temps) à zéro
     */
    void reset();



private:
    sf::Time temps; ///Compteur mesurant le temps écoulé depuis la dernière génération de nutriment

};
