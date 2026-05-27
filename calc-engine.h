#ifndef CALCULATION_ENGINE_H
#define CALCULATION_ENGINE_H

#include "utilities.h"
#include "user-scenario.h"
#include "economic-environment.h"
#include "regulatory-environment.h"
#include "fund-fees.h"
#include "projection-result.h"

class calculation_engine
{
public:
    // The engine takes in the 4 data entities and returns 1 structure entity
    projection_result run_monte_carlo(user_scenario user, economic_environment econ, regulatory_environment reg, fund_fees fees, double retirement_goal)
    {
        projection_result result;
        int num_simulations = 10000;

        // 1. Setup the Stochastic Random Generator
        std::random_device rd;
        std::mt19937 generator(42);
        std::normal_distribution<double> distribution(econ.expected_return, econ.volatility);

        // 2. Create an array of 10,000 identical starting balances
        std::vector<double> active_balances(num_simulations, user.starting_balance);
        double current_salary = user.current_salary;

        // 3. The Timeline Loop: Move forward year by year
        for (int age = user.current_age; age <= user.target_age; age++)
        {
            // Record the year in our custom generic_array
            result.ages.add(age);

            // --- 1. CONCESSIONAL (BEFORE-TAX) BUCKET ---
            double sg_contrib = current_salary * reg.super_guarantee_rate;
            double salary_sacrifice = current_salary * user.voluntary_contribution;
            double total_concessional = sg_contrib + salary_sacrifice;

            // Enforce the $30,000 Cap
            if (total_concessional > reg.concessional_cap)
            {
                total_concessional = reg.concessional_cap;
            }
            // Apply the 15% Contributions Tax
            double net_concessional = total_concessional * (1.0 - reg.contributions_tax_rate);

            // --- 2. NON-CONCESSIONAL (AFTER-TAX) BUCKET ---
            double non_concessional = user.after_tax_contribution;

            // Enforce the $120,000 Cap
            if (non_concessional > reg.non_concessional_cap)
            {
                non_concessional = reg.non_concessional_cap;
            }
            // Note: NO 15% tax is applied here, because it's already after-tax money!

            // --- 3. TOTAL NET CONTRIBUTION ---
            double net_total_contribution = net_concessional + non_concessional;

            // 4. The Monte Carlo Loop
            std::vector<double> this_year_sorted(num_simulations);
            for (int i = 0; i < num_simulations; i++)
            {
                double random_return = distribution(generator);

                // Add the combined net contributions to the balance
                active_balances[i] = (active_balances[i] * (1.0 + random_return)) + net_total_contribution;

                // Deduct Fund Fees (Entity 9 integration)
                double admin_fee = fees.fixed_admin_fee + (active_balances[i] * fees.percent_admin_fee);
                double inv_fee = active_balances[i] * fees.investment_fee;
                active_balances[i] = active_balances[i] - admin_fee - inv_fee;

                // Copy to our sorting array
                this_year_sorted[i] = active_balances[i];
            }

            // 5. Sort the 10,000 results for THIS specific age
            std::sort(this_year_sorted.begin(), this_year_sorted.end());

            // 6. Extract the percentiles and store them in your custom generic_arrays
            result.p10_balances.add(this_year_sorted[num_simulations * 0.10]);
            result.p50_balances.add(this_year_sorted[num_simulations * 0.50]);
            result.p90_balances.add(this_year_sorted[num_simulations * 0.90]);

            // Grow salary for the next year's loop
            current_salary *= (1.0 + econ.wage_inflation);
            // --- NEW: Probability Counter ---
            // If this is the year the user retires, count how many of the 10,000 futures hit the goal!
            if (age == user.target_age)
            {
                int success_count = 0;
                for (int i = 0; i < num_simulations; i++)
                {
                    if (this_year_sorted[i] >= retirement_goal)
                    {
                        success_count++;
                    }
                }
                // Calculate the percentage and save it to the result object
                result.success_probability = ((double)success_count / num_simulations) * 100.0;
            }
        }
        // Return the fully populated timeline structure to the Main Window GUI
        return result;
    }
};
#endif