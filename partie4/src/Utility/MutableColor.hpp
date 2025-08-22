#pragma once

#include <array>
#include<SFML/Graphics.hpp>

#include "JSON/JSON.hpp"
#include "MutableNumber.hpp"
/*!
 * @class MutableColor
 *
 * @brief Modélise une couleur pouvant muter (évoluer)
 */
class MutableColor
{
public:
    //Constructeur
    /*!
     * @brief Constreucteur initialisant les valeurs à partir d'un fichier de configuration
     *
     * @param données du fichier de configuration
     */
    MutableColor(j::Value const& config);
    //Getter & setter
    /*!
     * @brief Getter permettant de récuperer la couleurs sous un format SFML
     */
    sf::Color getColor() const;

    //methodes
    /*!
     * @brief Permet de faire muter chaque composantes de la couleur
     */
    void mutate();


private:
    //Attributs
    std::array<MutableNumber,4> color; ///Composantes RGBA de la couleurs

};
