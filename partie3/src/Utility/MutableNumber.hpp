#pragma once
#include "JSON/JSON.hpp"

class MutableNumber
{
public:
    //Constructeurs
    MutableNumber() = default;
    MutableNumber(double value,double prob,double standard_deviation,bool has_inf=false,bool has_sup = false,double inf=0,double sup =0);
    MutableNumber(j::Value const&);
    //Setter & getter
    double get() const;
    void setValue(double value);
    //Methodes
    void mutate();
    static MutableNumber probability(double initialValue, double mutationProbability, double sigma);
    static MutableNumber probability(j::Value const& config);
    static MutableNumber positive(double initialValue, double mutationProbability, double sigma, bool hasMax=false, double max=0.);
    static MutableNumber positive(j::Value const& config, bool hasMax=false, double max=0.);


private:
    //Attributs
    double value;
    double prob;
    double standard_deviation;
    bool has_inf;
    bool has_sup;
    double inf;
    double sup;





};
