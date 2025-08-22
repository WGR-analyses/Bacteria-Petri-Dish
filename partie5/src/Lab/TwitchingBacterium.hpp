#pragma once

#include "Bacterium.hpp"
#include "Grapin.hpp"

class NutrimentA;
class NutrimentB;
class NutrimentPoison;


enum State {IDLE,WAIT_TO_DEPLOY,DEPLOY,ATTRACT,RETRACT,EAT};

/*!
 * @class TwitchingBacterium
 *
 * @brief La classe TwitchingBacterium modélise des bactéries avec un grapin
 *
 */
class TwitchingBacterium: public Bacterium
{
public:
    /*!
     * @brief Constructeur
     *
     * @param position du centre
     */
    TwitchingBacterium(const Vec2d& position);

    ~TwitchingBacterium() {}
    /*!
     * @brief Constructeur de copie
     *
     * @param La bactérie à copier
     */
    TwitchingBacterium(const TwitchingBacterium& );
    j::Value& getConfig() const;
    /*!
     * @return L'énergie de déplacement des TwitchingBacterium
     */
    Quantity getEnergie_deplacement() const ;
    /*!
     * @return L'énergie de déplacement des tentacules
     */
    Quantity getEnergie_tentacle() const ;
    /*!
     * @brief Fonction décrivant la force de subit la bactérie
     */
    Vec2d f(Vec2d position,Vec2d speed)const;


    void drawOn(sf::RenderTarget& target) const;
    /*!
     * @brief Permet de modifier la position du grappin
     *
     * @param nouvelle position
     */
    void moveGrip(const Vec2d& pos);


    //DOUBLE DISPATCH
    Quantity eatableQuantity(NutrimentA& nutriment);
    Quantity eatableQuantity(NutrimentB& nutriment);
    Quantity eatableQuantity(NutrimentPoison& nutriment );


    /*!
     * @brief Ajouter +1 à la valeur de l'index [s::TwitchinBacterium] de la map
     */
    void addCount(std::map<std::string,int> &)const;

    /*!
     * @brief Permet d'ajouter les propriétés de la longueurs ainsi que de la vitesses des tentacules à la map
     */
    void addPropNum(std::map<std::string,std::map<std::string,double>> & stats) const;
private:

    void initProperty();
    /*!
     * @brief Permet de récupérer la direction du grapin
     *
     * @return la direction du grapin
     */
    Vec2d getGrapinDir();
    /*!
     * @brief Permet de récupérer la longueur actuelle du tentacule
     *
     * @return longueur du tentacule
     */
    double getTentacleLength();
    void move(sf::Time dt);
    Bacterium* clone() const ; //Methode polymorphique utilisée pour le clonage
    Grapin grapin; ///Grapin de la bactérie
    State etat; ///Permet d'indiquer dans quel état se trouve la bactérie
};
