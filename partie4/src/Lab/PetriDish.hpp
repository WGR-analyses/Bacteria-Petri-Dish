#pragma once

#include <vector>
#include <SFML/Graphics.hpp>
#include<Utility/Vec2d.hpp>
#include <Utility/Utility.hpp>

#include "Bacterium.hpp"
#include "Nutriment.hpp"
#include "CircularBody.hpp"
#include "Swarm.hpp"

#include "Interface/Drawable.hpp"
#include "Interface/Updatable.hpp"



/*!
 * @class PetriDish
 *
 * @brief Classe permettant de modéliser une assiette de petri, correspond à un circular body
 *
 */
class PetriDish:public CircularBody, public Drawable, public Updatable
{
public:
    //----------CONSTRUCTEURS----------
    PetriDish(double rayon, Vec2d centre);
    PetriDish(const PetriDish& ) = delete;

    //On ne souhaite pas l'affectation ni la copie de la classe
    PetriDish& operator=(const PetriDish& c) = delete;
    //----------DESTRUCTEUR----------
    ~PetriDish();
    //----------METHODES----------
    /*!
     * @brief Permet d'ajouter une bactérie à l'assiette de petri
     *
     * @param Bacterium: la bactérie à ajouter
     * @param bool : permet de spécifier si la bactérie est un clone ou non
     */
    bool addBacterium(Bacterium*,bool new_born = false);
    /*!
     * @brief Permet d'ajouter un nutriment à l'assiette de petri
     *
     * @param Nutriment: le nutriment à ajouter
     */
    bool addNutriment(Nutriment*);
    /*!
     * @brief Permet de faire évoluer l'assiette de petri (nutriments, bactéries, etc)
     *
     * @param un accroissement de temps depuis la dernière mise à jour
     */
    void update(sf::Time dt);
    /*!
     * @brief Permet de dessiner sur la fenêtre passée en argument l'assiette de petri (et les éléments qui la peuple)
     *
     * @param La fenêtre actuelle
     */
    void drawOn(sf::RenderTarget& targetWindow) const;
    /*!
     * @brief Permet de supprimer toutes les bactéries et tous les nutriment de l'assiette
     */
    void reset();


    /*!
     * @brief Permet d'obtenir un pointeur sur un nutriment en collision avec un circularBody
     *
     * @param CircularBody
     *
     * @return Un pointeur sur un nutriment s'il y a une collision et nullptr sinon
     */
    Nutriment* getNutrimentColliding(CircularBody const& body);

    //Controles de la température
    /*!
     * @brief Permet de récupérer la température de l'assiette
     */
    double getTemperature()const;
    /*!
     * @brief Permet de mettre à jour la température
     *
     * @param La nouvelle température
     */
    void setTemperature(double temp);
    /*!
     * @brief Permet de réinitialiser la température à sa valeur initiale (qui se trouve dans le fichier de configuration)
     */
    void resetTemperature();

    //Controles de la puissance/GradExp
    /*!
     * @brief Permet de récuper la puissance de l'assiette
     */
    double getPuissance()const;
    /*!
     * @brief Permet de modifier la puissance de l'assiette
     */
    void setPuissance(double p);
    /*!
     * @brief Permet de réinitialiser la puissance à sa valeur initiale (qui se trouve dans le fichier de configuration)
     */
    void resetPuissance();
    /*!
     * @param une position
     * @return Le score lié à une poisition
     */
    double getPositionScore(const Vec2d&) const;
    /*!
     * @brief Permet d'ajouter un swarm à l'ensemble des Swarn
     * @param Pointeur sur un swarm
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




private:
    //----------METHODES PRIVEES----------
    /*!
     * @brief Permet de vider les bactéries de l'assiette de petri
     *
     */
    void viderBacteries();
    /*!
     * @brief Permet de vider la nourriture de l'assiette de petri
     */
    void viderNutriments();

    /*!
     * @brief Permet d'afficher tous les nutriment de l'assiette
     *
     * @param La fenêtre actuelle
     */
    void afficherNutriments(sf::RenderTarget& targetindow) const;
    /*!
     * @brief Permet d'afficher toutes les bactéries de l'assiette
     *
     * @param La fenêtre actuelle
     */
    void afficherBacteries(sf::RenderTarget& targetWindow) const;
    void viderClones();
    void viderSwarms();
    //----------ATTRIBUTS----------
    std::vector<Bacterium *> bacteries; ///Ensemble des bactéries de l'assiette
    std::vector<Nutriment *> nutriments; ///Ensemble des nutriments de l'assiette
    double temperature; ///Température de l'assiette
    double puissance; ///Puissance de l'assiette
    std::vector<Bacterium*> clones; ///Permet de stocker les clones
    std::vector<Swarm*> swarms;


};
