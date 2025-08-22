#pragma once

#include "CircularBody.hpp"

#include<SFML/Graphics.hpp>
#include <Utility/Types.hpp>
#include <Utility/Vec2d.hpp>

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"

#include "Bacterium.hpp"
#include "SimpleBacterium.hpp"
#include "TwitchingBacterium.hpp"
#include "SwarmBacterium.hpp"
#include "PoisonBacterium.hpp"


/*!
 * @class Nutriment
 *
 * @brief La classe permet de modéliser des nutriments qui sont des corps circulaire drawable et updatable
 *
 */
class Nutriment:public CircularBody, public Drawable, public Updatable
{
public:

    /*!
     * @brief Constructeur
     *
     * @param quantité initiale
     * @param position du centre
     */
    Nutriment(Quantity quantite,const Vec2d& position);

    virtual ~Nutriment() {}


    /*!
     * @brief Permet de prélever une certaine quantité de nutriment
     *
     * @param quantité à prélever
     */
    Quantity takeQuantity(Quantity);
    /*!
     * @brief Permet de mettre à jour/modifier la quantité
     *
     * @param nouvelle quantité
     */
    void setQuantity(Quantity);
    /*!
     * @brief Permet de dessiner sur la fenêtre passée en argument l'assiette le nutriment
     *
     * @param La fenêtre actuelle
     */
    void drawOn(sf::RenderTarget& target) const;
    /*!
     * @brief Permet d'obtenir les données des nutriments de manière simplifiée
     *
     */
    virtual j::Value const& getConfig() const = 0;
    /*!
     * @brief Permet de mettre à jour le nutrunebt
     *
     * @param le temps écoulé depuis la dernière mise à jour
     */
    void update(sf::Time dt) ;

    //DOUBLE DISPATCH - Spécification de comment chaque bactérie mange chaque nutriment
    virtual Quantity eatenBy(SimpleBacterium& bact) = 0;
    virtual Quantity eatenBy(TwitchingBacterium& bact) = 0;
    virtual Quantity eatenBy(SwarmBacterium& bact) = 0;
    virtual Quantity eatenBy(PoisonBacterium& bact) = 0;
    virtual Quantity eatenBy(Bacterium& bact) = 0;



    double getQuantity()const;



protected:
    Quantity quantite; ///représente une quantité de nutriment encore disponible
    /*!
     * @brief Cette méthode permet de calculer le rayon en fonctions de la quantité
     */
    double calculerRayon();

};
