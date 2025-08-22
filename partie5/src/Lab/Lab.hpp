#pragma once

#include "PetriDish.hpp"

#include "CircularBody.hpp"

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"
#include "NutrimentGenerator.hpp"
#include "Swarm.hpp"

#include "Obstacle.hpp"


/*!
 * @class Lab
 *
 * @brief Classe permettant de modéliser un laboratoire, correspond à un circular body qui est dessinble et updatable
 *
 */
class Lab:public Drawable, public Updatable
{
public:
    //----------CONSTRUCTEUR----------
    /*!
     * @brief Constructeur
     */
    Lab();

    ~Lab() {}
    //----------METHODES----------
    //Gestion graphique
    /*!
     * @brief Permet de mettre à jour le laboratoire (càd les différents éléments qu'il contient comme l'assiette de petri)
     *
     * @param temps depuis la dernière mise à jour
     */
    void update(sf::Time dt);
    /*!
     * @brief Permet de mettre de dessiner l'assiette de petri du laboratoire
     *
     * @param fenêtre sur laquelle il faut dessiner l'assiette
     */
    void drawOn(sf::RenderTarget& targetWindow) const;

    /*!
     * @brief Permet de reinitialiser les éléments du laboratoire
     */
    void reset();
    /*!
     * @brief Permet de savoir s'il l'objet en argument se trouve à l'intérieur de l'assiette
     *
     * @param CircularBody dont on souhaite savoir s'il se trouve dans l'assiette de petri
     *
     * @return true si l'argument se trouve à l'intérieur
     */
    bool contains(const CircularBody&  b);

    bool addNutriment(Nutriment*);

    //----------Gestion de la température----------
    /*!
     * @return la température de l'assiette
     */
    double getTemperature()const;
    /*!
     * @brief Permet de diminuer la tempature de l'assiette d'une quantité delta donnée dans les fichiers de configurations
     */
    void decreaseTemperature();
    /*!
     * @brief Permet d'augmenter la tempature de l'assiette d'une quantité delta donnée dans les fichiers de configurations
     */
    void increaseTemperature();
    //----------Gestion de la puissance/Gradient----------
    /*!
     * @return La puissance de l'assiette associée
     */
    double getGradientExponent()const;
    /*!
     * @brief Permet d'augmenter la puissance de l'assiette d'une quantité delta donnée dans les fichiers de configurations
     */
    void decreaseGradientExponent();
    /*!
     * @brief Permet de diminuer la puissance de l'assiette d'une quantité delta donnée dans les fichiers de configurations
     */
    void increaseGradientExponent();
    /*!
     * @param une position
     * @return Le score lié à une poisition
     */
    double getPositionScore(const Vec2d&) const;
    /*!
     * @brief Permet de réinitialiser la température et perception du gradient
     */
    void resetControls();

    bool addBacterium(Bacterium*,bool new_born = false);
    /*!
     * @brief Permet de savoir s'il l'objet en argument se est en collision avec l'assiette de petri
     *
     * @param CircularBody
     *
     * @return true si l'argument s'il y a collision
     */
    bool doesCollideWithDish(CircularBody const& body);
    /*!
     * @brief Permet d'obtenir un pointeur sur un nutriment en collision avec un circularBody
     *
     * @param CircularBody
     *
     * @return Un pointeur sur un nutriment s'il y a une collision et nullptr sinon
     */
    Nutriment* getNutrimentColliding(CircularBody const& body);
    /*!
     * @brief Ajoute un swarm à la boite de petri
     *
     * @param Pointeur sur swarm à ajouter
     */
    void addSwarm(Swarm*);

    /*!
     * @brief Permet de récupéreér le swarm ayant l'id passé en argument
     *
     * @param l'id du swarm à retrouver
     *
     * @return pointeur sur le swarm
     */

    Swarm* getSwarmWithId(std::string id);
    /*!
     * @brief Permet de récupérer les nouvelles données pour les statistiques
     *
     * @param Titre du graphe
     *
     * @return unordered_list avec le nouveau set de données
     */
    std::unordered_map<std::string, double> fetchData(const std::string &)const;
    bool doesCollideWithObstacle(CircularBody const& body);


    /*!
     * @brief Permet d'ajouter un obstacle à l'assiette du lab
     *
     * @param obstacle à ajouter
     *
     * @return true si l'obstacle a pu être ajouté
     */
    bool addObstacle(Obstacle*);

private:

    PetriDish boiteDePetri; ///Boite de petri du laboratoire
    NutrimentGenerator gen; ///Generateur de nutriment

};
