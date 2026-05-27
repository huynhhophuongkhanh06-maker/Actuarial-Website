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
    // 1. Enable Crow's built-in CORS middleware
    crow::App<crow::CORSHandler> app;
    auto &cors = app.get_middleware<crow::CORSHandler>();

    // 2. Set the global CORS rules once (Clean and professional)
    cors.global()
        .headers("*")
        .methods("POST"_method, "GET"_method, "OPTIONS"_method)
        .origin("*");

    scenario_database server_database;
    file_exporter exporter;

    // --- ROUTE 1: SIMULATE (CREATE) ---
    CROW_ROUTE(app, "/api/simulate").methods("POST"_method, "OPTIONS"_method)([&server_database, &exporter](const crow::request &req)
    {
        auto body = crow::json::load(req.body);
        if (!body) return crow::response(400, "Invalid JSON");

        user_scenario active_user(
            body["name"].s(),    
            body["age"].i(),     
            body["target"].i(),  
            body["salary"].d(),  
            body["balance"].d(), 
            body["vol"].d(),     
            body["after_tax"].d() 
        );

        server_database.add(active_user);
        exporter.export_log(server_database, "server_audit_log.csv");

        economic_environment active_economy(0.075, 0.10, 0.025);
        fund_fees active_fees(78.0, 0.001, 0.006);
        regulatory_environment active_rules(0.12, 30000.0, 120000.0, 0.15); 

        double client_goal = body["goal"].d();

        calculation_engine my_engine;
        projection_result result = my_engine.run_monte_carlo(active_user, active_economy, active_rules, active_fees, client_goal);

        crow::json::wvalue json_response;
        for (int i = 0; i < result.ages.length(); i++)
        {
            json_response["ages"][i] = result.ages[i];
            json_response["p10"][i] = result.p10_balances[i];
            json_response["p50"][i] = result.p50_balances[i];
            json_response["p90"][i] = result.p90_balances[i];
        }
        json_response["probability"] = result.success_probability;

        // 3. Return the JSON directly. The middleware automatically attaches the CORS headers!
        return crow::response(json_response); 
    });

    // --- ROUTE 2: EXPORT (READ) ---
    CROW_ROUTE(app, "/api/export").methods("GET"_method)([&server_database, &exporter]()
    {
        exporter.export_log(server_database, "server_audit_log.csv");
        std::cout << "[SERVER ALERT] Manual database dump compiled to server drive.\n";
        return crow::response(200, "Database successfully exported to server hard drive!"); 
    });

    std::cout << "Actuarial Engine Booting Up on Cloud Port 8080...\n";
    // 4. Bind to 0.0.0.0 for Render deployment
    app.bindaddr("0.0.0.0").port(8080).multithreaded().run();
}