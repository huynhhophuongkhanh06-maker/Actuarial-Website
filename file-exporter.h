#ifndef FILE_EXPORTER_H
#define FILE_EXPORTER_H

#include "utilities.h"         
#include "scenario-database.h" 

class file_exporter 
{
public:
    file_exporter() {}

    // Takes custom Linked List Database and writes it to a CSV
    void export_log(scenario_database& db, std::string filename) 
    {
        std::ofstream output_file(filename);

        if (!output_file.is_open()) 
        {
            std::cerr << "Error: Could not open file for writing!" << std::endl;
            return;
        }

        // 1. Write the CSV Headers
        output_file << "Scenario_ID,Client_Name,Start_Age,Retirement_Age,Starting_Salary,Starting_Balance,Voluntary_Rate\n";

        // 2. Traverse the Linked List
        for (int i = 0; i < db.size(); i++) 
        {
            user_scenario current = db.get(i);
            
            output_file << (i + 1) << ","
                        << current.scenario_name << ","
                        << current.current_age << ","
                        << current.target_age << ","
                        << current.current_salary << ","
                        << current.starting_balance << ","
                        << current.voluntary_contribution << "\n";
        }

        output_file.close();
        std::cout << "Successfully exported " << db.size() << " scenarios to " << filename << std::endl;
    }
};

#endif