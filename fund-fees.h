#ifndef FUND_FEES_H
#define FUND_FEES_H

#include "utilities.h" 

struct fund_fees 
{
    double fixed_admin_fee;      // E.g., $78 per year
    double percent_admin_fee;    // E.g., 0.10% of the balance
    double investment_fee;       // E.g., 0.60% of the balance

    // Default constructor uses typical Australian Industry Fund averages
    fund_fees(double fixed_admin = 78.0, double pct_admin = 0.001, double inv_fee = 0.006) 
    {
        // We use our max() shortcut from utilities.h to ensure fees can never be negative
        fixed_admin_fee = max(0.0, fixed_admin);
        percent_admin_fee = max(0.0, pct_admin);
        investment_fee = max(0.0, inv_fee);
    }
};

#endif