#include "NutrimentB.hpp"
#include "Application.hpp"

NutrimentB::NutrimentB(Quantity quantite,Vec2d position):Nutriment(quantite,position) {}


j::Value const& NutrimentB::getConfig() const
{
    return getAppConfig()["nutriments"]["B"];
}
