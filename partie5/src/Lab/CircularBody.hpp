#pragma once
#include<Utility/Vec2d.hpp>
#include <iostream>

/*!
 * @class CircularBody
 *
 * @brief La classe permet de modéliser des corps circulaires ayant une position et un rayon
 *
 */
class CircularBody
{
public:
    //----------CONSTRUCTEURS----------
    /*!
     * @brief Constructeur
     *
     * @param Vec2d centre : position du centre
     * @param double rayon : rayon
     */
    CircularBody(const Vec2d& centre,double rayon);
    /*!
     * @brief Constructor par copie
     *
     * @param CircularBody c à copier
     */
    CircularBody(const CircularBody & c);
    //----------DESTRUCTEUR----------
    virtual ~CircularBody() {}

    //----------GETTER ET SETTER----------
    /*!
     * @brief Getter de la position (du centre)
     *
     * @return Vec2d du centre
     */
    Vec2d const &getPosition()const;
    /*!
     * @brief setter de la position
     */
    void setPosition(const Vec2d& v);
    /*!
     * @brief Getter du rayon
     *
     * @return double rayon de l'objet
     */
    double getRadius() const;
    /*!
     * @brief Setter du rayon
     */
    void setRadius(double r);
    //----------SURCHARGES D'OPERATEURS (Interne)----------
    CircularBody& operator=(const CircularBody& c);

    //----------METHODES----------
    /*!
     * @brief ajoutant à la position de l'instance courante un Vec2d passé en argument
     *
     * @param le vecteur de déplacement
     */
    void move(const Vec2d& deplacement);
    /*!
     * @brief Permet de savoir si l'objet actuel contient un objet passé en argument
     *
     * @param le CircularBody dont on souhaite savoir s'il se trouve à l'intérieur
     *
     * @return true si l'argument est à l'intérieur
     */
    bool contains(const CircularBody& other)const;
    /*!
     * @brief Permet de savoir si l'objet actuel contient un objet passé en argument
     *
     * @param le CircularBody dont on souhaite savoir s'il se trouve en collision avec l'objet courrant
     *
     * @return true s'il y a collision avec l'argument
     */
    bool isColliding(const CircularBody& other)const;
    /*!
     * @brief Permet de savoir si le point passé en argument est à l'intérieur de l'instance courrante
     *
     * @param Le point dont on souhaite savoir s'il se trouve à l'intérieur
     *
     * @return true si l'argument est à l'intérieur
     */
    bool contains(const Vec2d&)const;

protected:
    //----------ATTRIBUTS----------
    Vec2d centre; ///Représente la position du centre du circular body
    double rayon; ///Rayon du circular body


};
//----------SURCHARGES D'OPERATEURS (Externe)----------
bool operator>(CircularBody c1,const CircularBody& c2);
bool operator&(CircularBody c1,const CircularBody& c2);
bool operator>(CircularBody c1,const Vec2d& v);
std::ostream& operator<<(std::ostream& out,const CircularBody& c1);
