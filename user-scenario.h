#ifndef USER_SCENARIO_H
#define USER_SCENARIO_H

#include "utilities.h"


struct user_scenario 
{
    string scenario_name;
    int current_age;
    int target_age;
    double current_salary;
    double starting_balance;
    double voluntary_contribution;
    double after_tax_contribution;

    // 1. Default constructor 
    user_scenario() 
    {
        scenario_name = "Default";
        current_age = 0;
        target_age = 0;
        current_salary = 0.0;
        starting_balance = 0.0;
        voluntary_contribution = 0.0;
        after_tax_contribution = 0.0;
    }

    // 2. Parameter constructor 
    user_scenario(string name, int c_age, int t_age, double salary, double balance, double contribution, double after_tax) 
    {
        scenario_name = name;
        current_age = max(15, min(c_age, 99));
        target_age = max(current_age, min(t_age, 65));
        current_salary = max(0.0, salary);
        starting_balance = max(0.0, balance);
        voluntary_contribution = max(0.0, min(contribution, 1.0));
        after_tax_contribution = after_tax;
    }
};
#endif