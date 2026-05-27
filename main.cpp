#include "crow_all.h"
#undef ERROR

#include "user-scenario.h"
#include "economic-environment.h"
#include "regulatory-environment.h"
#include "fund-fees.h"
#include "calc-engine.h"
#include "projection-result.h"
#include "scenario-database.h"
#include "file-exporter.h"


int main()
{
    crow::App<crow::CORSHandler> app;
    auto &cors = app.get_middleware<crow::CORSHandler>();

    // The Ultimate Wildcard CORS: Allows absolutely everything from Netlify via Ngrok
    cors.global()
        .headers("*")
        .methods("POST"_method, "GET"_method, "OPTIONS"_method)
        .origin("*");

    // Persistent storage instance in RAM
    scenario_database server_database;
    file_exporter exporter;

    // --- ROUTE 1: SIMULATE, SAVE, & GENERATE GRAPH ARRAYS (CREATE) ---
    CROW_ROUTE(app, "/api/simulate").methods("POST"_method, "OPTIONS"_method)([&server_database, &exporter](const crow::request &req)
    {
           crow::response res;
    // These headers MUST be set for EVERY response, including OPTIONS
    res.add_header("Access-Control-Allow-Origin", "*"); 
    res.add_header("Access-Control-Allow-Methods", "POST, OPTIONS");
    res.add_header("Access-Control-Allow-Headers", "Content-Type, ngrok-skip-browser-warning");
        if (req.method == "OPTIONS"_method) return crow::response(204);

        auto body = crow::json::load(req.body);
        if (!body) return crow::response(400, "Invalid JSON");

        // 1. Create the scenario from the incoming web keys
        user_scenario active_user(
            body["name"].s(),    
            body["age"].i(),     
            body["target"].i(),  
            body["salary"].d(),  
            body["balance"].d(), 
            body["vol"].d(),     // Before-tax %
            body["after_tax"].d() // NEW: After-tax flat dollar amount
        );

        // 2. Save it to the Linked List!
        server_database.add(active_user);

        // 3. Auto-sync change to your hard-drive audit log CSV
        exporter.export_log(server_database, "server_audit_log.csv");

        // 4. Set up the actuarial structural environments
        economic_environment active_economy(0.075, 0.10, 0.025);
        fund_fees active_fees(78.0, 0.001, 0.006);
        
        // FIX: Added the active_rules declaration with the $120,000 cap!
        regulatory_environment active_rules(0.12, 30000.0, 120000.0, 0.15); 

        double client_goal = body["goal"].d();

        // 5. Fire the C++ Stochastic Engine (10,000 paths)
        calculation_engine my_engine;
        projection_result result = my_engine.run_monte_carlo(active_user, active_economy, active_rules, active_fees, client_goal);

        // 6. Build response packet for Chart.js timeline
        crow::json::wvalue json_response;
        for (int i = 0; i < result.ages.length(); i++)
        {
            json_response["ages"][i] = result.ages[i];
            json_response["p10"][i] = result.p10_balances[i];
            json_response["p50"][i] = result.p50_balances[i];
            json_response["p90"][i] = result.p90_balances[i];
        }
        json_response["probability"] = result.success_probability;

        return crow::response(json_response); 
    });

    // --- ROUTE 2: MANUAL BACKUP GATEWAY (READ/EXPORT) ---
    CROW_ROUTE(app, "/api/export").methods("GET"_method)([&server_database, &exporter]()
    {
        exporter.export_log(server_database, "server_audit_log.csv");
        
        std::cout << "[SERVER ALERT] Manual database dump compiled to server drive.\n";
        return crow::response(200, "Database successfully exported to server hard drive!"); 
    });

    // Run network engine
    std::cout << "Actuarial Engine Booting Up...\n";
    // bindaddr("0.0.0.0") tells the server to accept connections from the open internet
    app.bindaddr("0.0.0.0").port(8080).multithreaded().run();
}