#include "CircularBody.hpp"

//----------CONSTRUCTEUR----------
CircularBody::CircularBody(Vec2d centre,double rayon):centre(centre),rayon(rayon) {}
CircularBody::CircularBody(const CircularBody & c):centre(c.centre),rayon(c.rayon) {}
//----------GETTER ET SETTER----------
Vec2d const &CircularBody::getPosition()const
{
    ;
    return centre;
}
void CircularBody::setPosition(Vec2d v)
{
    centre = v;
}

double CircularBody::getRadius()const
{
    return rayon;
}
void CircularBody::setRadius(double r)
{
    rayon = r;
}


//----------METHODES----------
void CircularBody::move(const Vec2d& deplacement)
{
    centre+=deplacement;
}
bool CircularBody::contains(const CircularBody& other) const
{
    if(rayon>=other.rayon && distance(centre,other.centre)<=(rayon-other.rayon)) return true;
    return false;
}

bool CircularBody::isColliding(const CircularBody& other)const
{
    if (distance(centre,other.centre)<=rayon+other.rayon) return true;
    return false;
}
bool CircularBody::contains(const Vec2d& p)const
{
    if(distance(p,centre)<=rayon) return true;
    return false;
}
//----------SURCHARGES D'OPERATEURS----------
//INTERNE
CircularBody& CircularBody::operator=(const CircularBody& c)
{
    centre = c.centre;
    rayon = c.rayon;
    return *this;
}
//EXTERNE
bool operator>(CircularBody c1,const CircularBody& c2)
{
    return c1.contains(c2);
}

bool operator&(CircularBody c1,const CircularBody& c2)
{
    return c1.isColliding(c2);
}

bool operator>(CircularBody c1,const Vec2d& v)
{
    return c1.contains(v);
}

std::ostream& operator<<(std::ostream& out,const CircularBody& c1)
{
    out << "CircularBody: position = "<<c1.getPosition()<<" radius = "<<c1.getRadius();
    return out;
}
