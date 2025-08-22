#pragma once

#include "Bacterium.hpp"


#include <Utility/Vec2d.hpp>
#include <Utility/DiffEqSolver.hpp>

class NutrimentA;
class NutrimentB;
class NutrimentPoison;



/*!
 * @class PoisonBacterium
 *
 * @brief Type de bactérie avec poison
 *
 */
class PoisonBacterium:public Bacterium,public DiffEqFunction
{
public:
    //----------Constructeurs----------
    /*!
     * @brief Contructeur
     *
     */
    PoisonBacterium(const Vec2d& position);

    /*!
     * @brief Contructeur par copie
     *
     */
    PoisonBacterium(const PoisonBacterium& );
    //----------Destructeur----------
    ~PoisonBacterium() {}
    //----------METHODES PUBLIQUES----------
    j::Value& getConfig() const;

    /*!
     * @brief Fonction décrivant la force de subit la bactérie
     */
    Vec2d f(Vec2d position,Vec2d speed)const;

    /*!
     * @brief Dessin de la bactérie simple de la flagelle
     */
    void drawOn(sf::RenderTarget& target) const;

    Quantity eatableQuantity(NutrimentA& nutriment);
    Quantity eatableQuantity(NutrimentB& nutriment);
    Quantity eatableQuantity(NutrimentPoison& nutriment );

    /*!
     * @brief Ajouter +1 à la valeur de l'index [s::PoisonBacterium] de la map
     */
    void addCount(std::map<std::string,int> &)const;

    //void addPropNum(std::map<std::string,std::map<std::string,double>> &) const;
private:
    //----------METHODES PRIVEES----------

    /*!
     * @brief méthode de déplacement de la bactérie simple
     */
    void move(sf::Time dt);
    /*!
     * @brief création d'un clone
     */
    Bacterium* clone() const;

    /*!
     * @brief Permet de calculer le vecteur de vitesse
     *
     * @return direction * norme de la vitesse
     */
    Vec2d getSpeedVector() const;
    /*!
     * @brief Permet d'initialiser les propriété de la bactérie simple en fonctions du fichier de configuration
     */
    void initProperty();


};
