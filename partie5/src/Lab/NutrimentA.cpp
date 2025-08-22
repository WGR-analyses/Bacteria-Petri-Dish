#include "NutrimentA.hpp"
#include "Application.hpp"

NutrimentA::NutrimentA(Quantity quantite,const Vec2d& position):Nutriment(quantite,position)
{
}


j::Value const& NutrimentA::getConfig() const
{
    return getAppConfig()["nutriments"]["A"];
}
Quantity NutrimentA::eatenBy(Bacterium& bact)
{
    return takeQuantity(bact.eatableQuantity(*this));

}

Quantity NutrimentA::eatenBy(SimpleBacterium& bacterium)
{
    return takeQuantity(bacterium.getMaxEatableQuantity());
}


Quantity NutrimentA::eatenBy(TwitchingBacterium& bact)
{
    return takeQuantity(bact.getMaxEatableQuantity());

}

Quantity NutrimentA::eatenBy(SwarmBacterium& bact)
{
    return takeQuantity(bact.getMaxEatableQuantity());
}

Quantity NutrimentA::eatenBy(PoisonBacterium& bact)
{
    return takeQuantity(bact.getMaxEatableQuantity());
}
