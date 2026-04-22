#pragma once
#include <mongocxx/client.hpp>
#include <mongocxx/pool.hpp>
#include <mongocxx/instance.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/oid.hpp>
#include "Models.h"
#include <string>
#include <vector>
#include <memory>
#include <iostream>

using namespace std;
using namespace bsoncxx::builder::stream;

struct ProgressData {
    string date;
    int calories = 0;
    int protein = 0;
    int carbs = 0;
    int fat = 0;
    int caloriesBurned = 0;
    int netCalories = 0;
    int duration = 0;
};

struct WorkoutProgress {
    string date;
    int duration = 0;
    int caloriesBurned = 0;
    int workoutCount = 0;
};

class Database {
private:
    mongocxx::pool pool;
    string db_name;
    mongocxx::collection getCollection(const string& collection_name);

public:
    Database(const string& uri_string, const string& database_name);
    
    // User operations
    string createUser(const string& name, int age, int weight, int height, const string& goal);
    User getUser(const string& userId);
    bool userExists(const string& userId);
    
    // Food database operations
    void initializeFoodDatabase();
    vector<FoodDatabaseItem> searchFoods(const string& query);
    vector<FoodDatabaseItem> getAllFoods();
    FoodDatabaseItem getFoodByName(const string& name);

    // Workout database operations
    void initializeWorkoutDatabase();
    vector<WorkoutDatabaseItem> searchWorkouts(const string& query);
    vector<WorkoutDatabaseItem> getAllWorkouts();
    WorkoutDatabaseItem getWorkoutByName(const string& name);
    
    // Food operations
    bool addFoodEntry(const string& userId, const FoodEntry& food);
    
    // Workout operations
    bool addWorkoutEntry(const string& userId, const WorkoutEntry& workout);
    
    // Summary
    DailySummary getTodaySummary(const string& userId, const string& date);

    // Progress tracking methods
    vector<ProgressData> getDailyProgress(const string& userId, int days);
    vector<ProgressData> getWeeklyProgress(const string& userId, int weeks);
    vector<ProgressData> getMonthlyProgress(const string& userId, int months);
    vector<WorkoutProgress> getWorkoutProgress(const string& userId, int days);
    crow::json::wvalue getProgressSummary(const string& userId);
};