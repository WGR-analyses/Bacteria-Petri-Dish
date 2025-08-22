#pragma once

#include "./Interface/Drawable.hpp"
#include "./Interface/Updatable.hpp"
#include "CircularBody.hpp"
#include "./Utility/MutableColor.hpp"
#include "./Utility/MutableNumber.hpp"
#include "./Utility/Vec2d.hpp"
#include "./Utility/Types.hpp"


#include "SFML/Graphics.hpp"

//#include "Nutriment.hpp"

#include <vector>

class Nutriment; //pré déclaration
class NutrimentA;
class NutrimentB;
class NutrimentPoison;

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
    Bacterium(Quantity energie,const Vec2d& centre,const Vec2d& direction, double rayon,const MutableColor& couleur);
    // Bacterium(const Bacterium& b);

    //----------METHODES----------
    /*!
     * @brief Permet de savoir si la bactérie est morte
     *
     * @return true si la bactérie a un niveau d'énergie plus petit ou égal à 0
     */
    bool estMorte() const;
    /*!
     * @brief Methode de consommation du nitriment faisant appel à eat(Nutriment)
     */
    void consommer(Nutriment*);
    /*!
     * @brief Permet de retrancher de l'énergie à une bactérie
     *
     * @param Quantitée à retirer
     *
     * @return la quantité qui a effectivement pu être prévelée
     */
    double consumeEnergy(Quantity qt);

    //----------GETTER & SETTER----------
    /*!
     * @return Energie de division d'une bactéries tirée du fichier de configuration
     */
    Quantity getDivision_energie() const;
    /*!
     * @return Permet de récuprer le délai entre chaque consommation de nourriture (issu du fichier de configuration)
     */
    sf::Time getMeal_delay() const;
    /*!
     * @return Permet de récuprer l'énergie que coûte le déplacement (issu du fichier de configuration)
     */
    Quantity getEnergie_deplacement() const;
    /*!
     * @return Energie maximale consommable (issu du fichier de configuration)
     */
    Quantity getMaxEatableQuantity()const;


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
    /*!
     * @brief Permet d'ajouter à la map passée en argument une bactérie du bon type (sert à compter le nombre total de bactéries), c'est une méthode virtuelle pure
     */
    virtual void addCount(std::map<std::string,int> &) const = 0;
    /*!
     * @brief Cette méthode permet d'ajouter une propriété mutable à la liste passée en argument, est utilise pour obtenir les nouvelles données pour les statistiques
     */
    virtual void addPropNum(std::map<std::string,std::map<std::string,double>> &) const;

    virtual j::Value& getConfig() const = 0;
    //----------Destructeur----------
    //destructeur virtual : permet la destruction polymorphique
    virtual ~Bacterium() {}

    /*!
     * @brief Permet d'ajouter une propriété à la liste des propriétés mutables
     *
     */
    void addProperty(const std::string&,MutableNumber );

    /*!
     * @brief Permet de récupérer une propriété
     *
     * @param libelle de la propriété à récupérer
     *
     * @return propriété voulue
     */
    MutableNumber getProperty(const std::string&)const;
    //Méthodes polymorphiques permettant au bactéries de consommer les nutriment de manière plus spécifiques
    virtual Quantity eatableQuantity(NutrimentA& nutriment) = 0;
    virtual Quantity eatableQuantity(NutrimentB& nutriment) = 0;
    virtual Quantity eatableQuantity(NutrimentPoison& nutriment ) = 0;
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
    /*!
     * @brief Permet à la bactérie de manger des nutriments de manière spécifique (polymorphisme)
     */
    void eat(Nutriment& n);
    //----------ATTRIBUTS----------
    Quantity energie; ///niveau d'énergie de la bactérie ( correspond à sa barre de vie)
    Vec2d direction; ///Vecteur unitaire de la direction dans laquelle se déplace la bactérie
    MutableColor couleur; ///Couleur de la bactérie (qui est mutable)
    bool abstinence; ///Indique si les bactéries sont dans un étant d'abstiance (ou elles ne mangent pas)
    std::map<std::string,MutableNumber> parametres; ///Ensembles de paramètres mutables comme par exemple la vitesse

    sf::Time temps; ///Temps écoulé depuis la dernière consommation

};
