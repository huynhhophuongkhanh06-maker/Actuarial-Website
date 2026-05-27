#ifndef PROJECTION_RESULT_H
#define PROJECTION_RESULT_H

#include "generic-array.h"

struct projection_result
{
    // Using your custom dynamic_array class
    dynamic_array<int> ages;
    dynamic_array<double> p10_balances;
    dynamic_array<double> p50_balances;
    dynamic_array<double> p90_balances;
    double success_probability;

    projection_result()
    {
        // Your dynamic_array automatically initializes with a capacity of 10
        // because of your default constructor `dynamic_array(int initial_capacity = 10)`
    }

    // A helper function to easily add a year of data to all timelines at once
    void add_year_data(int age, double p10, double p50, double p90)
    {
        // Your array uses the .add() method perfectly
        ages.add(age);
        p10_balances.add(p10);
        p50_balances.add(p50);
        p90_balances.add(p90);
    }
};

#endif