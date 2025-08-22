#include "NutrimentA.hpp"
#include "Application.hpp"

NutrimentA::NutrimentA(Quantity quantite,Vec2d position):Nutriment(quantite,position)
{
}


j::Value const& NutrimentA::getConfig() const
{
    return getAppConfig()["nutriments"]["A"];
}
