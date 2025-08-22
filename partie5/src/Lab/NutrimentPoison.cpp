#include "NutrimentPoison.hpp"
#include "Application.hpp"

NutrimentPoison::NutrimentPoison(Quantity quantite,const Vec2d& position):Nutriment(quantite,position) {}


j::Value const& NutrimentPoison::getConfig() const
{
    return getAppConfig()["nutriments"]["Poison"];
}

Quantity NutrimentPoison::eatenBy(SimpleBacterium& bacterium)
{

    Quantity rest = quantite-bacterium.getMaxEatableQuantity();
    Quantity qte = bacterium.getMaxEatableQuantity();
    if(rest<0) {
        qte = quantite;
    }
    double factor2 = getConfig()["poison factor"].toDouble();


    Quantity retiree = -(takeQuantity(factor2*qte));

    return retiree;
}



Quantity NutrimentPoison::eatenBy(TwitchingBacterium& bact)
{
    //Calcule de la quantité mangeable
    Quantity rest = quantite-bact.getMaxEatableQuantity();
    Quantity qte = bact.getMaxEatableQuantity();
    if(rest<0) {
        qte = quantite;
    }
    double factor2 = getConfig()["poison factor"].toDouble();

    //On retire la quantitée mangée et on retourne la quantité que doit assimiler la bactérie
    Quantity retiree = -(takeQuantity(factor2*qte));

    return retiree;
}

Quantity NutrimentPoison::eatenBy(SwarmBacterium& bact)
{
    //Calcul de la quantité mangeable
    Quantity rest = quantite-bact.getMaxEatableQuantity();
    Quantity qte = bact.getMaxEatableQuantity();
    if(rest<0) {
        qte = quantite;
    }
    //On retire la quantitée mangée et on retourne la quantité que doit assimiler la bactérie
    double factor2 = getConfig()["poison factor"].toDouble();


    Quantity retiree = -(takeQuantity(factor2*qte));

    return retiree;
}

Quantity NutrimentPoison::eatenBy(Bacterium& bact)
{

    return bact.eatableQuantity(*this);

}

Quantity NutrimentPoison::eatenBy(PoisonBacterium& bact)
{
    //Les bactéries poison peuvent consommer le poison mais avec un facteur resistance
    double factor = getConfig()["resistance factor"].toDouble();
    return takeQuantity(bact.getMaxEatableQuantity() / factor);

}

