#pragma once

#include "Nutriment.hpp"

class NutrimentA:public Nutriment
{
public:

    NutrimentA(Quantity quantite,Vec2d position);
    j::Value const& getConfig() const ;
private:

};
