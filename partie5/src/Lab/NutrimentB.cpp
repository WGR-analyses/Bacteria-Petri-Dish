#include "NutrimentB.hpp"
#include "Application.hpp"

NutrimentB::NutrimentB(Quantity quantite,const Vec2d& position):Nutriment(quantite,position) {}


j::Value const& NutrimentB::getConfig() const
{
    return getAppConfig()["nutriments"]["B"];
}

Quantity NutrimentB::eatenBy(SimpleBacterium& bacterium)
{
    //Facteur de resistance à la consommation
    double factor = getConfig()["resistance factor"].toDouble();
    return takeQuantity(bacterium.getMaxEatableQuantity() / factor);
}




Quantity NutrimentB::eatenBy(TwitchingBacterium& bact)
{
    Quantity rest = quantite-bact.getMaxEatableQuantity();
    Quantity qte = bact.getMaxEatableQuantity();
    if(rest<0) {
        qte = quantite;
    }
    double factor1 = getConfig()["nutritive factor"].toDouble();
    return takeQuantity(factor1*qte);
}

Quantity NutrimentB::eatenBy(SwarmBacterium& bact)
{
    //On commence par rechercher la quantité mangable totale
    Quantity rest = quantite-bact.getMaxEatableQuantity();
    Quantity qte = bact.getMaxEatableQuantity();
    if(rest<0) {
        qte = quantite;
    }

    //Facteur de poison
    double factor2 = getConfig()["poison factor"].toDouble();

    //On retire la quantité mangée à la vie et on mange le nutriment
    Quantity retiree = -(takeQuantity(factor2*qte));

    return retiree;
}

Quantity NutrimentB::eatenBy(Bacterium& bact)
{

    return bact.eatableQuantity(*this);
}
Quantity NutrimentB::eatenBy(PoisonBacterium& bact)
{

    return takeQuantity(bact.getMaxEatableQuantity() );
}
