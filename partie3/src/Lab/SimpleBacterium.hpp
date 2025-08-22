#pragma once

#include "Bacterium.hpp"

#include <Utility/Vec2d.hpp>
#include <Utility/DiffEqSolver.hpp>



class SimpleBacterium:public Bacterium,public DiffEqFunction
{
public:
    SimpleBacterium(Vec2d position);
    SimpleBacterium(const SimpleBacterium& );
    ~SimpleBacterium() {}
    j::Value& getConfig() const;
    Vec2d f(Vec2d position,Vec2d speed)const;

protected:

    void basculement();
    void best_of_N(int N);
    void single_random_vector();
    void move(sf::Time dt);
    Bacterium* clone() const;
    bool doitBasculer() const;
    Vec2d getSpeedVector() const;
    sf::Time tempsBasculement;
    double score;
    int const N_DIRECTION = 20;

};
