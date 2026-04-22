#pragma once
#include "crow.h"
#include <string>
#include <vector>
#include <sstream>

using namespace std;
using namespace crow::json;

struct User {
    string id;
    string name;
    int age;
    int weight;
    int height;
    string goal;
    string memberSince;
    
    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"id\":\"" << id << "\"";
        ss << ",\"name\":\"" << name << "\"";
        ss << ",\"age\":" << age;
        ss << ",\"weight\":" << weight;
        ss << ",\"height\":" << height;
        ss << ",\"goal\":\"" << goal << "\"";
        ss << ",\"memberSince\":\"" << memberSince << "\"";
        ss << "}";
        return ss.str();
    }
};

struct FoodDatabaseItem {
    string name;
    string category;
    int calories;
    int protein;
    int carbs;
    int fat;
    string servingSize;
    string recipe;
    
    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"name\":\"" << name << "\"";
        ss << ",\"category\":\"" << category << "\"";
        ss << ",\"calories\":" << calories;
        ss << ",\"protein\":" << protein;
        ss << ",\"carbs\":" << carbs;
        ss << ",\"fat\":" << fat;
        ss << ",\"servingSize\":\"" << servingSize << "\"";
        ss << ",\"recipe\":\"" << recipe << "\"";
        ss << "}";
        return ss.str();
    }
};

struct FoodEntry {
    string name;
    string userId;
    int calories, protein, carbs, fat;
    string date;

    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"name\":\"" << name << "\"";
        ss << ",\"calories\":" << calories;
        ss << ",\"protein\":" << protein;
        ss << ",\"carbs\":" << carbs;
        ss << ",\"fat\":" << fat;
        ss << ",\"date\":\"" << date << "\"";
        ss << "}";
        return ss.str();
    }
};

struct WorkoutDatabaseItem {
    string name;
    string category;
    int caloriesPerMinute;
    string intensity;
    string description;
    string instructions;
    
    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"name\":\"" << name << "\"";
        ss << ",\"category\":\"" << category << "\"";
        ss << ",\"caloriesPerMinute\":" << caloriesPerMinute;
        ss << ",\"intensity\":\"" << intensity << "\"";
        ss << ",\"description\":\"" << description << "\"";
        ss << ",\"instructions\":\"" << instructions << "\"";
        ss << "}";
        return ss.str();
    }
};

struct WorkoutEntry {
    string exercise;
    string userId;
    int duration, caloriesBurned;
    string date;

    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"exercise\":\"" << exercise << "\"";
        ss << ",\"duration\":" << duration;
        ss << ",\"calories_burned\":" << caloriesBurned;
        ss << ",\"date\":\"" << date << "\"";
        ss << "}";
        return ss.str();
    }
};

struct DailySummary {
    vector<FoodEntry> foods;
    vector<WorkoutEntry> workouts;
    int totalCalories = 0, totalProtein = 0, totalCarbs = 0, totalFat = 0;
    int totalCaloriesBurned = 0, netCalories = 0;
    User user;

    string toJson() const {
        stringstream ss;
        ss << "{";
        ss << "\"foods\":[";
        for (size_t i = 0; i < foods.size(); ++i) {
            if (i > 0) ss << ",";
            ss << foods[i].toJson();
        }
        ss << "],\"workouts\":[";
        for (size_t i = 0; i < workouts.size(); ++i) {
            if (i > 0) ss << ",";
            ss << workouts[i].toJson();
        }
        ss << "],\"total_calories\":" << totalCalories;
        ss << ",\"total_protein\":" << totalProtein;
        ss << ",\"total_carbs\":" << totalCarbs;
        ss << ",\"total_fat\":" << totalFat;
        ss << ",\"total_calories_burned\":" << totalCaloriesBurned;
        ss << ",\"net_calories\":" << netCalories;
        ss << ",\"user\":" << user.toJson();
        ss << "}";
        return ss.str();
    }
};