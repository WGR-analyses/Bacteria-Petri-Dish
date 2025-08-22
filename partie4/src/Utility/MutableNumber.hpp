#pragma once
#include "JSON/JSON.hpp"


/*!
 * @class MutableNumber
 *
 * @brief Modélise un nombre qui peut muter/évoluer
 */
class MutableNumber
{
public:
    //Constructeurs
    MutableNumber() = default;
    /*!
     * @brief Constructeur permettant d'initialiser tous les attributs
     *
     * @param la valeur du nombre
     * @param Probabilité de mutation
     * @param écart type
     * @param booléen indiquant si la valeur à une borne inférieure
     * @param booléen indiquant si la valeur à une borne supérieure
     * @param borne inférieure
     * @param borne supérieure
     */
    MutableNumber(double value,double prob,double standard_deviation,bool has_inf=false,bool has_sup = false,double inf=0,double sup =0);
    /*!
     * @brief Constructeur permettant d'initialiser les attributs à partir d'un fichier de configuration
     *
     * @param entrée d'un fichier de configuration
     */
    MutableNumber(j::Value const&);


    //Setter & getter
    /*!
     * @brief getter permettant de récupérer la valeur du nombre
     */
    double get() const;
    /*!
     * @brief Permet d'attribuer une valeur au nombre
     *
     * @param la valeur du nombre
     */
    void setValue(double value);
    //Methodes
    /*!
     * @brief Permet de muter aléatoirement le nombre
     */
    void mutate();


    /*!
     * @brief Crée et retourne  un MutableNumber ayant des valeurs plafonnées entre 0 et 1
     */
    static MutableNumber probability(double initialValue, double mutationProbability, double sigma);
    /*!
     *  @brief Crée et retourne  un MutableNumber ayant des valeurs plafonnées entre 0 et 1 à partir d'un fichier de configuration
     */
    static MutableNumber probability(j::Value const& config);
    /*!
     *  @brief Crée et retourne  un MutableNumber  ayant des valeurs minimale plafonnée à zéro
     */
    static MutableNumber positive(double initialValue, double mutationProbability, double sigma, bool hasMax=false, double max=0.);
    /*!
     *  @brief Crée et retourne  un MutableNumber  ayant des valeurs minimale plafonnée à zéro à partir d'un fichier de configuration
     */
    static MutableNumber positive(j::Value const& config, bool hasMax=false, double max=0.);


private:
    //Attributs
    double value; ///La valeur du MutableNumber
    double prob; ///Probabilité de mutation
    double standard_deviation; ///écart type
    bool has_inf; ///Indique si la valeur à une borne inférieure
    bool has_sup; ///Indique si la valeur à une borne supérieure
    double inf; ///Borne inférieure
    double sup; ///Borne supérieure





};
