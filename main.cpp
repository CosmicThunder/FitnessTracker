#include "crow.h"
#include "Database.h"
#include "Models.h"
#include <mongocxx/instance.hpp>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace chrono;
using namespace crow;

string getTodayDate() {
    auto now = system_clock::now();
    auto in_time_t = system_clock::to_time_t(now);
    tm bt;
    localtime_r(&in_time_t, &bt);
    stringstream ss;
    ss << put_time(&bt, "%Y-%m-%d");
    return ss.str();
}

int main() {
    mongocxx::instance inst{};
    Database db("mongodb://localhost:27017", "fitness_tracker");

    SimpleApp app;
    
    mustache::set_global_base("/Users/kashishagrawal/FitnessTracker/templates/");

    CROW_ROUTE(app, "/assets/<path>")([](const crow::request&, crow::response& res, string path){
        res.set_static_file_info("/Users/kashishagrawal/FitnessTracker/static/" + path);
        res.end();
    });

    CROW_ROUTE(app, "/login")([](){ return mustache::load("login.html").render(); });
    CROW_ROUTE(app, "/signup")([](){ return mustache::load("signup.html").render(); });
    CROW_ROUTE(app, "/")([](){ return mustache::load("index.html").render(); });
    CROW_ROUTE(app, "/add-food")([](){ return mustache::load("add-food.html").render(); });
    CROW_ROUTE(app, "/add-workout")([](){ return mustache::load("add-workout.html").render(); });
    CROW_ROUTE(app, "/food-database")([](){ return mustache::load("food-database.html").render(); });

    // API: Signup
    CROW_ROUTE(app, "/api/signup").methods("POST"_method)([&db](const request& req){
        auto body = json::load(req.body);
        if (!body) return response(400, "{\"error\": \"Invalid JSON\"}");
        string userId = db.createUser(body["name"].s(), static_cast<int>(body["age"].i()), static_cast<int>(body["weight"].i()), static_cast<int>(body["height"].i()), body["goal"].s());
        if (!userId.empty()) { json::wvalue res; res["success"] = true; res["userId"] = userId; return response(200, res); }
        return response(500, "{\"success\": false}");
    });

    // API: Login
    CROW_ROUTE(app, "/api/login").methods("POST"_method)([&db](const request& req){
        auto body = json::load(req.body);
        if (!body) return response(400, "{\"error\": \"Invalid JSON\"}");
        string userId = body["userId"].s();
        if (db.userExists(userId)) { json::wvalue res; res["success"] = true; res["userId"] = userId; return response(200, res); }
        return response(401, "{\"success\": false}");
    });

    // API: Search food database - FIXED
    CROW_ROUTE(app, "/api/food/search")([&db](const request& req){
        string query = req.url_params.get("q") ? req.url_params.get("q") : "";
        auto results = db.searchFoods(query);
        
        string json = "{\"foods\":[";
        for (size_t i = 0; i < results.size(); ++i) {
            if (i > 0) json += ",";
            json += "{";
            json += "\"name\":\"" + results[i].name + "\",";
            json += "\"category\":\"" + results[i].category + "\",";
            json += "\"calories\":" + to_string(results[i].calories) + ",";
            json += "\"protein\":" + to_string(results[i].protein) + ",";
            json += "\"carbs\":" + to_string(results[i].carbs) + ",";
            json += "\"fat\":" + to_string(results[i].fat) + ",";
            json += "\"servingSize\":\"" + results[i].servingSize + "\",";
            json += "\"recipe\":\"" + results[i].recipe + "\"";
            json += "}";
        }
        json += "]}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Get all foods - FIXED
    CROW_ROUTE(app, "/api/food/all")([&db](){
        auto results = db.getAllFoods();
        
        string json = "{\"foods\":[";
        for (size_t i = 0; i < results.size(); ++i) {
            if (i > 0) json += ",";
            json += "{";
            json += "\"name\":\"" + results[i].name + "\",";
            json += "\"category\":\"" + results[i].category + "\",";
            json += "\"calories\":" + to_string(results[i].calories) + ",";
            json += "\"protein\":" + to_string(results[i].protein) + ",";
            json += "\"carbs\":" + to_string(results[i].carbs) + ",";
            json += "\"fat\":" + to_string(results[i].fat) + ",";
            json += "\"servingSize\":\"" + results[i].servingSize + "\",";
            json += "\"recipe\":\"" + results[i].recipe + "\"";
            json += "}";
        }
        json += "]}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Get food by name - FIXED
    CROW_ROUTE(app, "/api/food/get")([&db](const request& req){
        string name = req.url_params.get("name") ? req.url_params.get("name") : "";
        if (name.empty()) return response(400, "{\"error\": \"Missing food name\"}");
        
        auto food = db.getFoodByName(name);
        string json = "{";
        json += "\"name\":\"" + food.name + "\",";
        json += "\"calories\":" + to_string(food.calories) + ",";
        json += "\"protein\":" + to_string(food.protein) + ",";
        json += "\"carbs\":" + to_string(food.carbs) + ",";
        json += "\"fat\":" + to_string(food.fat) + ",";
        json += "\"servingSize\":\"" + food.servingSize + "\",";
        json += "\"recipe\":\"" + food.recipe + "\"";
        json += "}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Add food
    CROW_ROUTE(app, "/api/add-food").methods("POST"_method)([&db](const request& req){
        auto body = json::load(req.body);
        if (!body) return response(400, "{\"error\": \"Invalid JSON\"}");
        FoodEntry food{body["name"].s(), "", static_cast<int>(body["calories"].i()), static_cast<int>(body["protein"].i()), static_cast<int>(body["carbs"].i()), static_cast<int>(body["fat"].i()), getTodayDate()};
        if (db.addFoodEntry(body["userId"].s(), food)) return response(200, "{\"success\": true}");
        return response(500, "{\"success\": false}");
    });

    CROW_ROUTE(app, "/api/workout/init")([&db](){
    db.initializeWorkoutDatabase();
    return response(200, "{\"success\": true, \"message\": \"Workout database initialized\"}");
    });

    // API: Search workout database
    CROW_ROUTE(app, "/api/workout/search")([&db](const request& req){
        string query = req.url_params.get("q") ? req.url_params.get("q") : "";
        auto results = db.searchWorkouts(query);
        
        string json = "{\"workouts\":[";
        for (size_t i = 0; i < results.size(); ++i) {
            if (i > 0) json += ",";
            json += "{";
            json += "\"name\":\"" + results[i].name + "\",";
            json += "\"category\":\"" + results[i].category + "\",";
            json += "\"caloriesPerMinute\":" + to_string(results[i].caloriesPerMinute) + ",";
            json += "\"intensity\":\"" + results[i].intensity + "\",";
            json += "\"description\":\"" + results[i].description + "\",";
            json += "\"instructions\":\"" + results[i].instructions + "\"";
            json += "}";
        }
        json += "]}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Get all workouts
    CROW_ROUTE(app, "/api/workout/all")([&db](){
        auto results = db.getAllWorkouts();
        
        string json = "{\"workouts\":[";
        for (size_t i = 0; i < results.size(); ++i) {
            if (i > 0) json += ",";
            json += "{";
            json += "\"name\":\"" + results[i].name + "\",";
            json += "\"category\":\"" + results[i].category + "\",";
            json += "\"caloriesPerMinute\":" + to_string(results[i].caloriesPerMinute) + ",";
            json += "\"intensity\":\"" + results[i].intensity + "\",";
            json += "\"description\":\"" + results[i].description + "\",";
            json += "\"instructions\":\"" + results[i].instructions + "\"";
            json += "}";
        }
        json += "]}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Get workout by name
    CROW_ROUTE(app, "/api/workout/get")([&db](const request& req){
        string name = req.url_params.get("name") ? req.url_params.get("name") : "";
        if (name.empty()) return response(400, "{\"error\": \"Missing workout name\"}");
        
        auto workout = db.getWorkoutByName(name);
        string json = "{";
        json += "\"name\":\"" + workout.name + "\",";
        json += "\"caloriesPerMinute\":" + to_string(workout.caloriesPerMinute) + ",";
        json += "\"intensity\":\"" + workout.intensity + "\",";
        json += "\"description\":\"" + workout.description + "\",";
        json += "\"instructions\":\"" + workout.instructions + "\"";
        json += "}";
        
        response res(200, json);
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // Workout Database Page
    CROW_ROUTE(app, "/workout-database")([](){
        return mustache::load("workout-database.html").render();
    });

    // API: Add workout
    CROW_ROUTE(app, "/api/add-workout").methods("POST"_method)([&db](const request& req){
        auto body = json::load(req.body);
        if (!body) return response(400, "{\"error\": \"Invalid JSON\"}");
        WorkoutEntry workout{body["exercise"].s(), "", static_cast<int>(body["duration"].i()), static_cast<int>(body["calories_burned"].i()), getTodayDate()};
        if (db.addWorkoutEntry(body["userId"].s(), workout)) return response(200, "{\"success\": true}");
        return response(500, "{\"success\": false}");
    });

    // API: Get summary
    CROW_ROUTE(app, "/api/summary")([&db](const request& req){
        string userId = req.url_params.get("userId") ? req.url_params.get("userId") : "";
        if (userId.empty()) return response(400, "{\"error\": \"Missing userId\"}");
        auto summary = db.getTodaySummary(userId, getTodayDate());
        response res(200, summary.toJson());
        res.set_header("Content-Type", "application/json");
        return res;
    });

    // API: Get progress data for charts
    CROW_ROUTE(app, "/api/progress")([&db](const request& req){
        string userId = req.url_params.get("userId") ? req.url_params.get("userId") : "";
        if (userId.empty()) return response(400, "{\"error\": \"Missing userId\"}");
        
        auto progress = db.getProgressSummary(userId);
        return response(200, progress);
    });

    app.port(18080).multithreaded().run();
    return 0;
}
