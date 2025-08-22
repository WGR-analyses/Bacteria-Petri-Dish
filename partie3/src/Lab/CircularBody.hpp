#pragma once
#include<Utility/Vec2d.hpp>
#include <iostream>


class CircularBody
{
public:
    //----------CONSTRUCTEUR----------
    CircularBody(Vec2d centre,double rayon);
    CircularBody(const CircularBody & c);
    //----------GETTER ET SETTER----------
    Vec2d const &getPosition()const;
    void setPosition(Vec2d v);

    double getRadius() const;
    void setRadius(double r);
    //----------SURCHARGES D'OPERATEURS (Interne)----------
    CircularBody& operator=(const CircularBody& c);

    //----------METHODES----------
    void move(const Vec2d& deplacement);
    bool contains(const CircularBody& other)const;

    bool isColliding(const CircularBody& other)const;
    bool contains(const Vec2d&)const;




protected: //TODO : prot/priv
    //----------ATTRIBUTS----------
    Vec2d centre;
    double rayon;


};
//----------SURCHARGES D'OPERATEURS (Externe)----------
bool operator>(CircularBody c1,const CircularBody& c2);
bool operator&(CircularBody c1,const CircularBody& c2);
bool operator>(CircularBody c1,const Vec2d& v);
std::ostream& operator<<(std::ostream& out,const CircularBody& c1);
