#pragma once

#include "Bacterium.hpp"


#include <Utility/Vec2d.hpp>
#include <Utility/DiffEqSolver.hpp>

class NutrimentA;
class NutrimentB;
class NutrimentPoison;



/*!
 * @class SimpleBacterium
 *
 * @brief Type de bactérie simple
 *
 */
class SimpleBacterium:public Bacterium,public DiffEqFunction
{
public:
    //----------Constructeurs----------
    /*!
     * @brief Contructeur
     *
     */
    SimpleBacterium(const Vec2d& position);

    /*!
     * @brief Contructeur par copie
     *
     */
    SimpleBacterium(const SimpleBacterium& );
    //----------Destructeur----------
    ~SimpleBacterium() {}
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
     * @brief Ajouter +1 à la valeur de l'index [s::SimpleBacterium] de la map
     */
    void addCount(std::map<std::string,int> &)const;
    /*!
     * @brief Permet d'ajouter les propriétés tumble_better et tumble_worse ainsi que la vitesse
     */
    void addPropNum(std::map<std::string,std::map<std::string,double>> &) const;
private:
    //----------METHODES PRIVEES----------
    /*!
     * @brief Permet de récupérer l'ensemble de point de la flagelle
     *
     * @return ensemble de points constituant la flagelle
     */
    sf::VertexArray pointsFlagelle(int N) const;

    /*!
     * @brief Permet de choisir l'algorithme de basculement
     */
    void basculement();

    /*!
     * @brief Algorithme de basculement ou l'on choisit au hasard une directions générées aléatoirement
     */
    void single_random_vector();
    /*!
     * @brief méthode de déplacement de la bactérie simple
     */
    void move(sf::Time dt);
    /*!
     * @brief création d'un clone
     */
    Bacterium* clone() const;
    /*!
     * @brief Indique s'il y a basculement ou non
     *
     * @return true si les conditions de basculement
     */
    bool doitBasculer() const;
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
    //----------ATTRIBUTS----------
    sf::Time tempsBasculement; ///temps depuis le dernier basculement
    double score; ///Score pour le déplacement (direction)
    //Temps Pour le dessins de la flagelle
    double t; ///Temps utile au dessin de la flagelle
    double rotation; ///Angle de direction

};
