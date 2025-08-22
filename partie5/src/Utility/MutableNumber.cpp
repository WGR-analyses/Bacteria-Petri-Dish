#include "MutableNumber.hpp"
#include <Random/Random.hpp>

//Constructeurs
MutableNumber::MutableNumber(double value,double prob,double standard_deviation,bool has_inf,bool has_sup,double inf,double sup):
    value(value),prob(prob),standard_deviation(standard_deviation),has_inf(has_inf),has_sup(has_sup),inf(inf),sup(sup)
{
    setValue(value);
}


MutableNumber::MutableNumber(j::Value const& config):value(config["initial"].toDouble()),prob(config["rate"].toDouble()),standard_deviation(config["sigma"].toDouble()),has_inf(config["clamp min"].toBool()),
    has_sup(config["clamp max"].toBool()),inf(config["min"].toDouble()),sup(config["max"].toDouble())
{
    setValue(config["initial"].toDouble());
}


//Getter & Setter
double MutableNumber::get() const
{
    return value;
}
void MutableNumber::setValue(double value)
{
    this->value = value;
    if(has_inf && value<inf) this->value=inf ;
    if(has_sup && value>sup)this->value=sup;

}

//Methodes
void MutableNumber::mutate()
{
    if(bernoulli(prob) == 1) {
        //On utilise setValue car les test relatifs au bornes y sont déjà effectués
        setValue(value+normal(0,standard_deviation));
    }
}


//Methodes de classe ( Statiques)

MutableNumber MutableNumber::probability(double initialValue, double mutationProbability, double sigma)
{
    return MutableNumber(initialValue,mutationProbability,sigma,true,true,0,1);
}
MutableNumber MutableNumber::probability(j::Value const& config)
{
    return MutableNumber(config["inital"].toDouble(),config["rate"].toDouble(),config["sigma"].toDouble(),true,true,0,1);
}
MutableNumber MutableNumber::positive(double initialValue, double mutationProbability, double sigma, bool hasMax, double max)
{
    return MutableNumber(initialValue,mutationProbability,sigma,true,hasMax,0,max);
}
MutableNumber MutableNumber::positive(j::Value const& config, bool hasMax, double max)
{
    return MutableNumber(config["inital"].toDouble(),config["rate"].toDouble(),config["sigma"].toDouble(),true,hasMax,0,max);
}
