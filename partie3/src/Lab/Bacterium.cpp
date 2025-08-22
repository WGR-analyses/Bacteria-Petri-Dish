#include "Bacterium.hpp"
#include "Application.hpp"
#include "Utility/Utility.hpp"
#include "Random/Random.hpp"


Bacterium::Bacterium(Quantity energie,Vec2d centre, Vec2d direction, double rayon,MutableColor couleur):CircularBody(centre, rayon),energie(energie),direction(direction),couleur(couleur),temps(sf::Time::Zero),
    abstinence(false),t(uniform(0.0,M_PI))
{

}

bool Bacterium::EstMorte()const
{
    if (energie <=0) return true;
    return false;
}

Quantity Bacterium::getDivision_energie()const
{
    return getConfig()["energy"]["division"].toDouble();
}
sf::Time Bacterium::getMeal_delay() const
{

    return sf::seconds(getConfig()["meal"]["delay"].toDouble());
}

Quantity Bacterium::getEnergie_deplacement() const
{
    return getConfig()["energy"]["consumption factor"].toDouble();
}

sf::VertexArray Bacterium::pointsFlagelle(int N) const
{
    sf::VertexArray set_of_points = sf::VertexArray(sf::LinesStrip);
    set_of_points.append({{static_cast<float>(0.0),static_cast<float>(0.0)},couleur.getColor()});
    for(int i(0); i<N; ++i) {
        set_of_points.append({{static_cast<float>(-i*rayon/10.0),static_cast<float>( rayon*sin(t)*sin(2*i/10.0))}, couleur.getColor()});
    }
    return set_of_points;

}

void Bacterium::drawOn(sf::RenderTarget& target) const  //void drawOn(sf::RenderTarget& target);
{
    //Dessin du cercle
    auto const circle = buildCircle(centre, rayon, couleur.getColor());
    target.draw(circle);

    //On récupère l'ensemble de points de la flagelle
    sf::VertexArray points = pointsFlagelle(30);

    //Calcul de la translation
    auto transform = sf::Transform();
    transform.translate(centre);

    //On applique la rotation qui est automatiquement mise à jour dans update
    transform.rotate(rotation/DEG_TO_RAD);

    //On dessine le point en lui appliquant les transformations nécessaires
    target.draw(points,transform);

    // Si le mode debug est activé, on affiche aussi le texte
    if(isDebugOn()) {
        auto const text = buildText(std::to_string(energie),Vec2d(centre.x,centre.y+rayon),getAppFont(),15,sf::Color::Black,0);
        target.draw(text);
    }
}
void Bacterium::reset_time()
{
    temps = sf::Time::Zero;
}

//La bacterie consomme de la nourriture (Si elle n'est pas en état d'abstinence)
void Bacterium::consommer(Nutriment* n)
{
    if(abstinence == false && temps>=getMeal_delay()) {
        //  std::cout<<"Hello"<<std::endl;
        Quantity prelevee =  n->takeQuantity(getConfig()["meal"]["max"].toDouble());
        energie+=prelevee;
        reset_time();
    }

}

void Bacterium::update(sf::Time dt)
{
    temps += dt;

    t += 3*(dt.asSeconds());

    //Calcul de la rotation de la flagelle
    auto const angleDiff = angleDelta(direction.angle(), rotation);
    auto dalpha = PI * dt.asSeconds();
    dalpha = std::min(dalpha, std::abs(angleDiff));
    dalpha = std::copysign(dalpha, angleDiff);
    rotation += dalpha;

    move(dt);
    if(getAppEnv().doesCollideWithDish(*this)) {
        direction = -direction;
    }


    if(getAppEnv().getNutrimentColliding(*this)!=nullptr ) {

        consommer(getAppEnv().getNutrimentColliding(*this));

    }

    //Division
    divide();

}

double Bacterium::consumeEnergy(Quantity qt)
{
    Quantity restante = energie-qt;
    Quantity prelevee = qt;
    if(restante<0) {
        prelevee = energie;
        energie = 0;
    } else energie = restante;

    return prelevee;
}
void Bacterium::addProperty(const std::string& s, MutableNumber mn)
{
    //On teste s'il y a déjà la propriété
    if(parametres.find(s) != parametres.end()) throw std::invalid_argument("Le paramètre:"+s+" se trouve déjà dans la collection");
    parametres[s] = mn;
}
MutableNumber Bacterium::getProperty(const std::string& s)const
{
    auto paire = parametres.find(s);
    if(paire == parametres.end()) throw std::out_of_range("La clé :"+s+" n'existe pas dans la liste de paramètres");
    return paire->second;
}
void Bacterium::mutate()
{
    for (std::map<std::string, MutableNumber>::iterator it = parametres.begin(); it != parametres.end(); ++it) {
        it->second.mutate();
    }
    couleur.mutate();
}
void Bacterium::divide()
{
    if(energie>=getDivision_energie()) {
        std::cout<<"Nouvelle bactérie"<<std::endl;
        //Division
        Bacterium* newbact = clone();
        newbact->consumeEnergy(newbact->energie/2);
        consumeEnergy(energie/2);
        newbact->mutate();
        direction=-direction;

        //Ajout de la nouvelle bactérie
        getAppEnv().addBacterium(newbact,true);

    }
}
