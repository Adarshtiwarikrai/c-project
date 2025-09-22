#include "crow.h"
#include <pqxx/pqxx>  
#include <iostream>
std::vector<std::string> items;
int main()
{
   crow::SimpleApp app;
   pqxx::connection C("postgresql://neondb_owner:Bvk0KX3IxLlT@ep-young-violet-a5yinpzw-pooler.us-east-2.aws.neon.tech/neondb?sslmode=require&channel_binding=require");

    try {
        if (C.is_open()) {
            std::cout << "Connected to " << C.dbname() << std::endl;
        } else {
            std::cerr << "Can't open database" << std::endl;
            return 1;
        }
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    
    CROW_ROUTE(app, "/items")
    .methods("GET"_method)([](const crow::request& req) {
        crow::json::wvalue json_response;
        json_response["items"] = items;
        return json_response;
    });

    CROW_ROUTE(app, "/items")
    .methods("POST"_method)([](const crow::request& req) {
        auto json_body = crow::json::load(req.body);
        std::cout<<"this is the json "<<json_body;
        crow::json::wvalue x;
        if (!json_body) {
            return x;
        }

        std::string item = json_body["item"].s();
        items.push_back(item);
        
        x["items"]=items;
        return x;
    });

    app.port(18080).multithreaded().run();
}
