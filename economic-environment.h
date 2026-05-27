#ifndef ECONOMIC_ENVIRONMENT_H
#define ECONOMIC_ENVIRONMENT_H

struct economic_environment 
{
    double expected_return;
    double volatility;
    double wage_inflation;

    economic_environment(double exp_return = 0.075, double vol = 0.10, double wage_inf = 0.025) 
    {
        expected_return = exp_return;
        volatility = vol;
        wage_inflation = wage_inf;
    }
};

#endif