#pragma once

#include "./Interface/Drawable.hpp"
#include "./Interface/Updatable.hpp"
#include "CircularBody.hpp"
#include "./Utility/MutableColor.hpp"
#include "./Utility/MutableNumber.hpp"
#include "./Utility/Vec2d.hpp"
#include "./Utility/Types.hpp"


#include "SFML/Graphics.hpp"

#include "Nutriment.hpp"

#include <vector>


/*!
 * @class Bacterium
 *
 * @brief La classe permet de modéliser des bactéries (qui sont des corps circulaire updatable et drawable)
 *
 */
class Bacterium:public CircularBody, public Drawable, public Updatable
{
public:
    //----------Constructeur----------
    /*!
     * @brief Constructeur
     *
     * @param quantité d'énergie initiale
     * @param position du centre
     * @param direction initale de déplacement
     * @param rayon inital de la bactérie
     * @param couleur initale
     */
    Bacterium(Quantity energie,Vec2d centre, Vec2d direction, double rayon,MutableColor couleur);
    // Bacterium(const Bacterium& b);

    //----------METHODES----------
    /*!
     * @brief Permet de savoir si la bactérie est morte
     *
     * @return true si la bactérie a un niveau d'énergie plus petit ou égal à 0
     */
    bool EstMorte() const;

    void consommer(Nutriment*);
    double consumeEnergy(Quantity qt);

    //----------GETTER & SETTER----------
    Quantity getDivision_energie() const;
    sf::Time getMeal_delay() const;
    Quantity getEnergie_deplacement() const;


    //Methodes de dessin
    /*!
     * @brief Permet de dessiner sur la fenêtre passée en argument la bactérie
     *
     * @param La fenêtre actuelle
     */
    void drawOn(sf::RenderTarget& target) const;
    /*!
     * @brief Permet à la bactérie d'évoluer
     *
     * @param le temps écoule depuis le dernier appel a update
     */
    void update(sf::Time dt);
    /*!
     * @brief Permet à la bactérie de muter (ses paramètres mutables)
     */
    void mutate();

    void divide();

    virtual j::Value& getConfig() const = 0;
    //----------Destructeur----------
    //destructeur virtual : permet la destruction polymorphique
    virtual ~Bacterium() {}

    void addProperty(const std::string&, MutableNumber);
    MutableNumber getProperty(const std::string&)const;
protected:
    //----------METHODES PROTEGEE----------
    /*!
     * @brief Permet de sélectionner la meilleure direction (celle ayant le score le plus élevé parmis N directions)
     */
    Vec2d best_of_N()const; ///Choisis la meilleure direction parmis les les N

    /*!
     * @brief Permet à la swarm de se déplacer
     *
     * @param temps écoulé depuis la dernière mise à jour
     */
    int const N_DIRECTION = 20; ///Donne le nombre de directions pour l'algorithme best_of_N

    /*!
     * @brief Permet à la bactérie de se déplacer, méthode virtuelle pure
     *
     * @param temps écoulé depuis la dernière mise à jour
     */
    virtual void move(sf::Time dt) = 0;
    /*!
     * @brief Methode de clonage
     *
     * @note Cette méthode est virtuelle pure dans le but de la rendre polymorphique
     */
    virtual Bacterium* clone() const =0;

    /*!
     * @brief reinitialise le temps depuis la dernière consommation de nourriture
     */
    void reset_time();
    //----------ATTRIBUTS----------
    Quantity energie; ///niveau d'énergie de la bactérie ( correspond à sa barre de vie)
    Vec2d direction; ///Vecteur unitaire de la direction dans laquelle se déplace la bactérie
    MutableColor couleur; ///Couleur de la bactérie (qui est mutable)
    bool abstinence; ///Indique si les bactéries sont dans un étant d'abstiance (ou elles ne mangent pas)
    std::map<std::string,MutableNumber> parametres; ///Ensembles de paramètres mutables comme par exemple la vitesse

    sf::Time temps; ///Temps écoulé depuis la dernière consommation




};
