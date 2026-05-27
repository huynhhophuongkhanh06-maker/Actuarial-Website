#ifndef REGULATORY_ENVIRONMENT_H
#define REGULATORY_ENVIRONMENT_H

struct regulatory_environment
{
    double super_guarantee_rate;
    double concessional_cap;
    double non_concessional_cap;
    double contributions_tax_rate;

    // The inline constructor defaults to current statutory rules
    regulatory_environment(double sg_rate = 0.12, double cap = 30000.0, double nc_cap = 120000.0, double tax_rate = 0.15)
    {
        super_guarantee_rate = sg_rate;
        concessional_cap = cap;
        non_concessional_cap = nc_cap;
        contributions_tax_rate = tax_rate;
    }
};

#endif
