#pragma once

//#include "SwarmBacterium.hpp"
#include "Interface/Updatable.hpp"
#include <vector>
#include "Utility/Vec2d.hpp"
#include "Utility/MutableColor.hpp"
class SwarmBacterium; //Prédéclaration

/*!
 * @class Swarm
 *
 * @brief La classe permet de modéliser des groupes de swarmBacterium
 */
class Swarm:public Updatable
{
public:
    /*!
     *@brief Constructeur
     *
     * @param id du groupe
     */
    Swarm(const std::string& id);
    /*!
     *@brief Permet d'ajouter la swarmbacterium passée en argument de l'ensembles des bactéries du groupe
     *
     * @param pointeur sur la SwarmBacterium à ajouter
     */
    void addSwarmBacterium ( SwarmBacterium*);
    /*!
     * @brief Permet de retirer la swarmbacterium passée en argument de l'ensembles des bactéries du groupe
     *
     * @param pointeur sur la SwarmBacterium à retirer
     */
    void removeSwarmBacterium ( SwarmBacterium*);

    /*!
     * @brief Met à jour la bactérie leader
     */

    void update(sf::Time dt);
    /*!
     * @brief Permet de récuperer la position de la bacterie leader
     */
    Vec2d getPositionLeader()const;


    j::Value& getConfig() const;

    /*!
     * @brief Permet de récuperer la couleur à partir du fichier de config
     *
     * @return la couleur sous forme de mutabecolor
     */
    MutableColor getCouleur();
    /*!
     * @brief Verfie si la bactérie passée en argument est leader ou non
     */
    bool isLeader(const SwarmBacterium* b) const ;
    /*!
     * @return getter de l'id
     */
    std::string getId()const;
    /*!
     * @return Le coefficient de la force du fichier de configuration
     */
    double getCoeffForce()const;

    SwarmBacterium* selectLeader();


private:
    std::string id; ///Identifiant du swarm
    std::vector<SwarmBacterium*> swarmbacteriums; ///Ensembles des bactéries constituants le swarm
    SwarmBacterium* leader; ///Bactérie leader du swarm (se trouvant le plus proche d'une source de nourriture)



};
