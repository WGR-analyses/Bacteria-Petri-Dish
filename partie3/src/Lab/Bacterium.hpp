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

class Bacterium:public CircularBody, public Drawable, public Updatable
{
public:
    Bacterium(Quantity energie,Vec2d centre, Vec2d direction, double rayon,MutableColor couleur);
    // Bacterium(const Bacterium& b);
    bool EstMorte() const;
    void consommer(Nutriment*);
    double consumeEnergy(Quantity qt);

    //GETTER & SETTER
    Quantity getDivision_energie() const;
    sf::Time getMeal_delay() const;
    Quantity getEnergie_deplacement() const;


    //Methodes de dessin
    void drawOn(sf::RenderTarget& target) const;
    void update(sf::Time dt);

    void mutate();
    void divide();

    virtual j::Value& getConfig() const = 0;
    virtual ~Bacterium() {}

    void addProperty(const std::string&, MutableNumber);
    MutableNumber getProperty(const std::string&)const;
protected:
    //Permet de récupérer l'ensemble de points de la flagelles
    sf::VertexArray pointsFlagelle(int N) const;
    virtual void move(sf::Time dt) = 0;
    virtual Bacterium* clone() const =0;
    void reset_time();
    Quantity energie;
    Vec2d direction;
    MutableColor couleur;
    bool abstinence;
    std::map<std::string,MutableNumber> parametres;
    //Temps écoulé depuis la dernière consommation
    sf::Time temps;
    //Temps Pour le dessins de la flagelle
    double t;
    double rotation;



};
