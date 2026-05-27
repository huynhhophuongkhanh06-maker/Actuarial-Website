#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"
#include "user-scenario.h"
#include "economic-environment.h"
#include "projection-result.h"
#include "calc-engine.h"
#include "regulatory-environment.h"
#include "fund-fees.h"
#include "file-exporter.h"

using Catch::Approx;

TEST_CASE("User Scenario - Create new scenario with default values")
{
    // 1. Setup
    user_scenario scenario;

    // 2. Verify all fields match the default constructor
    REQUIRE(scenario.scenario_name == "Default");
    REQUIRE(scenario.current_age == 0);
    REQUIRE(scenario.target_age == 0);
    REQUIRE(scenario.current_salary == Approx(0.0));
    REQUIRE(scenario.starting_balance == Approx(0.0));
    REQUIRE(scenario.voluntary_contribution == Approx(0.0));
}

TEST_CASE("User Scenario - Provide custom values for new scenario")
{
    // 1. Setup with custom inputs
    user_scenario scenario("Aggressive Growth", 30, 65, 95000.0, 20000.0, 0.10);

    // 2. Verify all fields correctly absorbed the passed parameters
    REQUIRE(scenario.scenario_name == "Aggressive Growth");
    REQUIRE(scenario.current_age == 30);
    REQUIRE(scenario.target_age == 65);
    
    // Use Approx() for all doubles to prevent floating-point rounding errors
    REQUIRE(scenario.current_salary == Approx(95000.0));
    REQUIRE(scenario.starting_balance == Approx(20000.0));
    REQUIRE(scenario.voluntary_contribution == Approx(0.10));
}

TEST_CASE("User Scenario - Can handle zero and edge-case numbers")
{
    // 1. Setup with edge-case inputs (e.g., $0 salary, high contribution)
    user_scenario scenario("Unemployed", 50, 60, 0.0, 150000.0, 1.0);

    // 2. Verify
    REQUIRE(scenario.scenario_name == "Unemployed");
    REQUIRE(scenario.current_age == 50);
    REQUIRE(scenario.target_age == 60);
    REQUIRE(scenario.current_salary == Approx(0.0));
    REQUIRE(scenario.starting_balance == Approx(150000.0));
    REQUIRE(scenario.voluntary_contribution == Approx(1.0));
}

TEST_CASE("Economic Environment - Create with default market assumptions")
{
    // 1. Setup (This should automatically use 7.5% return, 10% volatility, 2.5% inflation)
    economic_environment env;

    // 2. Verify defaults
    REQUIRE(env.expected_return == Approx(0.075));
    REQUIRE(env.volatility == Approx(0.10));
    REQUIRE(env.wage_inflation == Approx(0.025));
}

TEST_CASE("Economic Environment - Provide custom market assumptions")
{
    // 1. Setup with a highly volatile, high-return market scenario
    economic_environment env(0.12, 0.20, 0.04);

    // 2. Verify the struct absorbed the custom parameters correctly
    REQUIRE(env.expected_return == Approx(0.12));
    REQUIRE(env.volatility == Approx(0.20));
    REQUIRE(env.wage_inflation == Approx(0.04));
}

TEST_CASE("Economic Environment - Can handle zero growth scenarios")
{
    // 1. Setup with a completely stagnant market (0% everything)
    economic_environment env(0.0, 0.0, 0.0);

    // 2. Verify zeros are held correctly without floating point errors
    REQUIRE(env.expected_return == Approx(0.0));
    REQUIRE(env.volatility == Approx(0.0));
    REQUIRE(env.wage_inflation == Approx(0.0));
}

TEST_CASE("Projection Result - Can store and retrieve timeline data")
{
    // 1. Setup an empty result container
    projection_result result;

    // 2. Verify it starts totally empty using .length()
    REQUIRE(result.ages.length() == 0);
    REQUIRE(result.p50_balances.length() == 0);

    // 3. Add two years of dummy simulation data
    // Format: add_year_data(Age, P10, P50, P90)
    result.add_year_data(20, 1000.0, 1050.0, 1100.0);
    result.add_year_data(21, 1020.0, 1150.0, 1250.0);

    // 4. Verify the container grew to a size of 2
    REQUIRE(result.ages.length() == 2);
    REQUIRE(result.p50_balances.length() == 2);

    // 5. Verify the math held precisely in the arrays using standard [ ] indexing
    // Year 1 (Index 0)
    REQUIRE(result.ages[0] == 20);
    REQUIRE(result.p50_balances[0] == Approx(1050.0));
    
    // Year 2 (Index 1)
    REQUIRE(result.ages[1] == 21);
    REQUIRE(result.p90_balances[1] == Approx(1250.0));
}

TEST_CASE("Engine - Accurately applies dynamic tax rules")
{
    calculation_engine engine;
    regulatory_environment current_law; // Uses default 12% SG, $30k cap, 15% tax
    
    // Now we pass 3 arguments!
    double normal_net = engine.calculate_net_contribution(100000.0, 0.0, current_law);
    REQUIRE(normal_net == Approx(10200.0));

    // Now we pass 3 arguments!
    double capped_net = engine.calculate_net_contribution(200000.0, 0.10, current_law);
    REQUIRE(capped_net == Approx(25500.0));
}

TEST_CASE("Engine - Runs full projection with fees and taxes")
{
    calculation_engine engine;
    
    // Instantiate our four core entities
    user_scenario user("Test", 60, 65, 100000.0, 500000.0, 0.0);
    economic_environment env(0.075, 0.10, 0.025); 
    regulatory_environment tax_rules;
    fund_fees fees(78.0, 0.001, 0.006); // Standard Industry Fund Fees

    // Run the engine with all 4 entities!
    projection_result final_data = engine.run_projection(user, env, tax_rules, fees);

    // Verify timeline length
    REQUIRE(final_data.ages.length() == 6);
    
    // Verify starting balances
    REQUIRE(final_data.p50_balances[0] == Approx(500000.0));

    // Verify balances grew, but are slightly lower than before due to fees
    REQUIRE(final_data.p50_balances[5] > 500000.0);
    REQUIRE(final_data.p90_balances[5] > final_data.p10_balances[5]);
}


TEST_CASE("Regulatory Environment - Initializes with statutory defaults")
{
    // 1. Setup with defaults
    regulatory_environment reg;

    // 2. Verify current Australian tax laws are applied
    REQUIRE(reg.super_guarantee_rate == Approx(0.12));
    REQUIRE(reg.concessional_cap == Approx(30000.0));
    REQUIRE(reg.contributions_tax_rate == Approx(0.15));
}

TEST_CASE("Fund Fees - Handles custom values and blocks negative fees")
{
    // 1. Setup a premium retail fund with high fees
    fund_fees premium_fund(120.0, 0.005, 0.012);
    
    REQUIRE(premium_fund.fixed_admin_fee == Approx(120.0));
    REQUIRE(premium_fund.percent_admin_fee == Approx(0.005));
    REQUIRE(premium_fund.investment_fee == Approx(0.012));

    // 2. Setup a bugged scenario where someone enters negative fees
    fund_fees bugged_fund(-50.0, -0.05, -0.01);

    // 3. Verify the max(0.0, value) logic clamped them to zero
    REQUIRE(bugged_fund.fixed_admin_fee == Approx(0.0));
    REQUIRE(bugged_fund.percent_admin_fee == Approx(0.0));
    REQUIRE(bugged_fund.investment_fee == Approx(0.0));
}
TEST_CASE("File Exporter - Can write projection data to a CSV file")
{
    // 1. Create a dummy result with 3 years of data
    projection_result dummy_data;
    dummy_data.add_year_data(60, 100000.0, 105000.0, 110000.0);
    dummy_data.add_year_data(61, 102000.0, 115000.0, 125000.0);
    dummy_data.add_year_data(62, 104000.0, 128000.0, 140000.0);

    // 2. Instantiate the exporter
    file_exporter exporter;

    // 3. Attempt to save the file
    // We will call it "test_output.csv"
    bool success = exporter.export_to_csv(dummy_data, "test_output.csv");

    // 4. Verify the function returned true (meaning the file stream worked)
    REQUIRE(success == true);
}