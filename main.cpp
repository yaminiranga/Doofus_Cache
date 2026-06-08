//
//  main.cpp
//  Core Plugin
//
//  Created by Yamini Ranga on 02/06/26.
//

#include "crow.h"
#include <vector>
#include <thread>
#include "src/DoofusCache.h"
#include "src/Janitor.h"

int main(){
    
    std::cout<<">>>>>>>>>>>>>>>  Welcome to Doofus Cache! >>>>>>>>>>>>>>>"<< std::endl;
    
    crow::SimpleApp app;
    DoofusCache cache;
    
        // 2. SPIN UP THE BACKGROUND JANITOR THREAD
        // We pass our cache by reference using std::ref so it operates on the live data
    std::thread janitor(runActiveJanitor, std::ref(cache));
        // Detach the thread so it runs cleanly in the background completely on its own
    janitor.detach();
    
    
    // GET Endpoint: curl http://localhost:18080/get/name
    CROW_ROUTE(app, "/get/<string>")
    ([&cache](std::string key){
        auto value = cache.get(key);
        if(!value){
            return crow::response(404, "Key not found, or expired!.\n");
        }
        return crow::response(200, *value + "\n");
    });
    
    //POST Endpoint: curl -X POST http://localhost:18080/set -d '{"key":"name","value":"Yamini"}'
    CROW_ROUTE(app, "/set").methods(crow::HTTPMethod::POST)
    ([&cache](const crow::request& req) {
        auto json_data = crow::json::load(req.body);
        if (!json_data || !json_data.has("key") || !json_data.has("value")) {
            return crow::response(400, "Invalid JSON\n");
        }
        
        // Read optional TTL field. If it's missing, default to 0 (lives forever until LRU evicts)
        int ttl_seconds = 0;
        if (json_data.has("ttl")) {
            ttl_seconds = static_cast<int>(json_data["ttl"].i());
        }
        
        std::string evictedKey = cache.set(json_data["key"].s(), json_data["value"].s(), ttl_seconds);
        crow::json::wvalue response_body;
        
        response_body["status"] = "Success";

        if (!evictedKey.empty()) {
            response_body["message"] = "Cache full. Eviction triggered.";
            response_body["evicted_key"] = evictedKey;
            return crow::response(200, response_body);
        }
        return crow::response(200, response_body);
    });
    
    app.port(18080).multithreaded().run();
    /*
    cache.set("name", "Yamini");
        
    auto value = cache.get("name");
    if( value ){
        std::cout << "Found key: " << *value << std::endl;
    }
    else
    {
        std::cout << "404: Key not found." << std::endl;
    }
    
    return 0;

    crow::SimpleApp app;
    
    std::unordered_map<std::string, std::string> cache;
    
        // 1. The GET Endpoint
    CROW_ROUTE(app, "/get/<string>")
    ([&cache](std::string key) {
        auto it = cache.find(key);
        if (it == cache.end()) {
            return crow::response(404, "Key not found");
        }
        return crow::response(200, it->second);
    });
    
    
    CROW_ROUTE(app, "/")([](){
        return "<h1>Hello World ! My C++ Web App is running!</h1>";
    });
    
    app.port(8080).multithreaded().run();
     */
}
