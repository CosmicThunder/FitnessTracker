#include "Database.h"
#include <sstream>
#include <iomanip>

using namespace std;
using namespace crow::json;

Database::Database(const string& uri_string, const string& database_name) 
    : pool(mongocxx::uri(uri_string)), db_name(database_name) {
    initializeFoodDatabase();
    initializeWorkoutDatabase();
}

mongocxx::collection Database::getCollection(const string& collection_name) {
    auto client = pool.acquire();
    return (*client)[db_name][collection_name];
}

void Database::initializeFoodDatabase() {
    try {
        auto collection = getCollection("food_database");
        if (collection.count_documents({}) > 0) return;
        
        vector<FoodDatabaseItem> foods = {
            {"Oatmeal with Berries", "Breakfast", 220, 6, 38, 5, "1 bowl", "Cook oats with milk, top with berries"},
            {"Scrambled Eggs", "Breakfast", 200, 14, 2, 15, "2 eggs", "Whisk eggs, cook in pan with butter"},
            {"Greek Yogurt Parfait", "Breakfast", 180, 15, 20, 4, "1 cup", "Layer yogurt with granola and fruit"},
            {"Avocado Toast", "Breakfast", 250, 6, 25, 16, "1 slice", "Mash avocado on toast, add salt and pepper"},
            {"Protein Pancakes", "Breakfast", 350, 20, 35, 12, "3 pancakes", "Mix protein powder with pancake batter"},
            {"Banana Smoothie", "Breakfast", 210, 8, 40, 3, "1 glass", "Blend banana, milk, yogurt, and honey"},
            {"French Toast", "Breakfast", 290, 10, 35, 12, "2 slices", "Dip bread in egg mixture, fry until golden"},
            {"Breakfast Burrito", "Breakfast", 450, 22, 40, 24, "1 burrito", "Eggs, beans, cheese wrapped in tortilla"},
            {"Chia Pudding", "Breakfast", 180, 6, 20, 9, "1 jar", "Soak chia seeds in milk overnight"},
            {"Bagel with Cream Cheese", "Breakfast", 320, 10, 50, 10, "1 bagel", "Toast bagel, spread cream cheese"},
            {"Grilled Chicken Salad", "Lunch", 350, 35, 12, 18, "1 bowl", "Grill chicken, serve over mixed greens"},
            {"Quinoa Bowl", "Lunch", 420, 15, 55, 16, "1 bowl", "Quinoa with roasted vegetables and tahini"},
            {"Turkey Sandwich", "Lunch", 380, 25, 40, 14, "1 sandwich", "Turkey, lettuce, tomato on whole wheat"},
            {"Caesar Salad", "Lunch", 320, 12, 15, 24, "1 bowl", "Romaine, croutons, parmesan, Caesar dressing"},
            {"Vegetable Soup", "Lunch", 180, 6, 30, 4, "1 bowl", "Mixed vegetables in savory broth"},
            {"Tuna Salad Wrap", "Lunch", 350, 22, 30, 18, "1 wrap", "Tuna salad wrapped in tortilla"},
            {"Falafel Pita", "Lunch", 420, 14, 60, 15, "1 pita", "Falafel balls with hummus and vegetables"},
            {"Chicken Burrito Bowl", "Lunch", 550, 35, 55, 22, "1 bowl", "Rice, beans, chicken, guacamole, salsa"},
            {"Caprese Sandwich", "Lunch", 400, 16, 45, 20, "1 sandwich", "Mozzarella, tomato, basil on ciabatta"},
            {"Lentil Soup", "Lunch", 220, 14, 35, 4, "1 bowl", "Hearty lentil soup with vegetables"},
            {"Grilled Salmon", "Dinner", 400, 40, 0, 25, "1 fillet", "Season salmon, grill until flaky"},
            {"Chicken Stir Fry", "Dinner", 380, 32, 25, 18, "1 plate", "Stir fry chicken with vegetables"},
            {"Spaghetti Bolognese", "Dinner", 520, 25, 65, 18, "1 plate", "Pasta with meat sauce"},
            {"Beef Steak", "Dinner", 480, 45, 0, 32, "8 oz", "Grill steak to desired doneness"},
            {"Vegetable Curry", "Dinner", 350, 10, 45, 16, "1 bowl", "Mixed vegetables in curry sauce"},
            {"Baked Cod", "Dinner", 250, 35, 0, 10, "1 fillet", "Bake cod with lemon and herbs"},
            {"Chicken Parmesan", "Dinner", 550, 38, 45, 26, "1 piece", "Breaded chicken with marinara and cheese"},
            {"Shrimp Scampi", "Dinner", 380, 28, 40, 15, "1 plate", "Shrimp in garlic butter sauce with pasta"},
            {"Vegetable Lasagna", "Dinner", 420, 20, 50, 18, "1 piece", "Layered pasta with vegetables and cheese"},
            {"Pork Chops", "Dinner", 400, 40, 0, 26, "1 chop", "Grilled pork chops with herbs"},
            {"Apple with Peanut Butter", "Snacks", 200, 6, 25, 12, "1 apple", "Slice apple, dip in peanut butter"},
            {"Protein Bar", "Snacks", 220, 20, 25, 8, "1 bar", "Ready-to-eat protein bar"},
            {"Trail Mix", "Snacks", 180, 5, 18, 12, "1/4 cup", "Nuts, seeds, dried fruit mix"},
            {"Hummus and Carrots", "Snacks", 150, 4, 15, 10, "1 serving", "Dip carrot sticks in hummus"},
            {"Hard Boiled Eggs", "Snacks", 140, 12, 1, 10, "2 eggs", "Boil eggs for 10 minutes"},
            {"Cottage Cheese", "Snacks", 120, 14, 5, 5, "1/2 cup", "Serve plain or with fruit"},
            {"Almonds", "Snacks", 170, 6, 6, 15, "1 oz", "Raw or roasted almonds"},
            {"Rice Cakes", "Snacks", 70, 1, 15, 1, "2 cakes", "Top with avocado or nut butter"},
            {"Dark Chocolate", "Snacks", 160, 2, 14, 11, "1 oz", "70% dark chocolate square"},
            {"Edamame", "Snacks", 120, 11, 10, 5, "1/2 cup", "Steamed soybeans with salt"},
            {"Green Smoothie", "Beverages", 150, 5, 30, 2, "1 glass", "Spinach, banana, apple juice"},
            {"Protein Shake", "Beverages", 180, 25, 10, 3, "1 shake", "Protein powder with milk or water"},
            {"Matcha Latte", "Beverages", 120, 4, 18, 4, "1 cup", "Matcha powder with steamed milk"},
            {"Fresh Orange Juice", "Beverages", 110, 2, 26, 0, "1 glass", "Freshly squeezed oranges"},
            {"Almond Milk", "Beverages", 60, 1, 8, 3, "1 cup", "Unsweetened almond milk"},
            {"Fruit Salad", "Desserts", 120, 2, 30, 1, "1 bowl", "Mixed fresh fruits"},
            {"Yogurt with Honey", "Desserts", 160, 8, 25, 4, "1 cup", "Greek yogurt drizzled with honey"},
            {"Baked Apple", "Desserts", 140, 1, 35, 1, "1 apple", "Bake apple with cinnamon"},
            {"Frozen Yogurt", "Desserts", 180, 6, 30, 5, "1 scoop", "Frozen yogurt with toppings"},
            {"Chia Pudding", "Desserts", 170, 5, 22, 8, "1 jar", "Chia seeds soaked in coconut milk"}
        };
        
        for (const auto& food : foods) {
            document doc;
            doc << "name" << food.name
                << "category" << food.category
                << "calories" << food.calories
                << "protein" << food.protein
                << "carbs" << food.carbs
                << "fat" << food.fat
                << "servingSize" << food.servingSize
                << "recipe" << food.recipe;
            collection.insert_one(doc.view());
        }
        
        cout << "Food database initialized with " << foods.size() << " items." << endl;
    } catch (const exception& e) {
        cerr << "Error initializing food database: " << e.what() << endl;
    }
}

vector<FoodDatabaseItem> Database::searchFoods(const string& query) {
    vector<FoodDatabaseItem> results;
    try {
        auto collection = getCollection("food_database");
        document filter;
        filter << "name" << open_document << "$regex" << query << "$options" << "i" << close_document;
        auto cursor = collection.find(filter.view());
        for (auto&& doc : cursor) {
            FoodDatabaseItem food;
            food.name = string(doc["name"].get_string().value.data());
            food.category = string(doc["category"].get_string().value.data());
            food.calories = doc["calories"].get_int32().value;
            food.protein = doc["protein"].get_int32().value;
            food.carbs = doc["carbs"].get_int32().value;
            food.fat = doc["fat"].get_int32().value;
            food.servingSize = string(doc["servingSize"].get_string().value.data());
            food.recipe = string(doc["recipe"].get_string().value.data());
            results.push_back(food);
        }
    } catch (const exception& e) {
        cerr << "Error searching foods: " << e.what() << endl;
    }
    return results;
}

vector<FoodDatabaseItem> Database::getAllFoods() {
    return searchFoods("");
}

FoodDatabaseItem Database::getFoodByName(const string& name) {
    FoodDatabaseItem food;
    try {
        auto collection = getCollection("food_database");
        document filter;
        filter << "name" << name;
        auto result = collection.find_one(filter.view());
        if (result) {
            auto view = result->view();
            food.name = string(view["name"].get_string().value.data());
            food.category = string(view["category"].get_string().value.data());
            food.calories = view["calories"].get_int32().value;
            food.protein = view["protein"].get_int32().value;
            food.carbs = view["carbs"].get_int32().value;
            food.fat = view["fat"].get_int32().value;
            food.servingSize = string(view["servingSize"].get_string().value.data());
            food.recipe = string(view["recipe"].get_string().value.data());
        }
    } catch (const exception& e) {
        cerr << "Error getting food: " << e.what() << endl;
    }
    return food;
}

bool Database::addFoodEntry(const string& userId, const FoodEntry& food) {
    try {
        auto collection = getCollection("food_log");
        document doc;
        doc << "userId" << userId
            << "name" << food.name
            << "calories" << food.calories
            << "protein" << food.protein
            << "carbs" << food.carbs
            << "fat" << food.fat
            << "date" << food.date
            << "timestamp" << bsoncxx::types::b_date(chrono::system_clock::now());
        collection.insert_one(doc.view());
        return true;
    } catch (const exception& e) {
        cerr << "Error adding food: " << e.what() << endl;
        return false;
    }
}

void Database::initializeWorkoutDatabase() {
    try {
        auto collection = getCollection("workout_database");
        if (collection.count_documents({}) > 0) return;
        
        vector<WorkoutDatabaseItem> workouts = {
            {"Running (6 mph)", "Cardio", 10, "High", "Moderate pace running", "Maintain steady pace, land midfoot, keep arms relaxed"},
            {"Running (8 mph)", "Cardio", 13, "High", "Fast running", "Sprint intervals or sustained fast pace"},
            {"Jogging", "Cardio", 7, "Moderate", "Light running", "Slow, comfortable pace, can hold conversation"},
            {"Walking (3 mph)", "Cardio", 4, "Low", "Brisk walking", "Keep brisk pace, swing arms naturally"},
            {"Cycling (moderate)", "Cardio", 8, "Moderate", "Biking at 12-14 mph", "Maintain steady cadence, keep resistance moderate"},
            {"Cycling (vigorous)", "Cardio", 12, "High", "Biking at 16-19 mph", "Higher resistance, faster pace"},
            {"Swimming (moderate)", "Cardio", 8, "Moderate", "Freestyle laps", "Steady pace, breathe every 2-3 strokes"},
            {"Swimming (vigorous)", "Cardio", 11, "High", "Fast freestyle or butterfly", "Maintain high intensity"},
            {"Jump Rope", "Cardio", 12, "High", "Skipping rope", "Keep jumps low, use wrists to turn rope"},
            {"Rowing (moderate)", "Cardio", 7, "Moderate", "Indoor rowing machine", "Drive with legs, then pull with arms"},
            {"Stair Climbing", "Cardio", 9, "High", "Climbing stairs", "Use handrail for balance, step fully onto each stair"},
            {"Elliptical", "Cardio", 8, "Moderate", "Elliptical machine", "Keep posture upright, engage core"},
            {"HIIT", "Cardio", 14, "Very High", "High Intensity Interval Training", "30 sec sprint, 30 sec rest, repeat"},
            {"Dancing", "Cardio", 6, "Moderate", "Social or aerobic dancing", "Keep moving continuously"},
            {"Hiking", "Cardio", 7, "Moderate", "Trail walking with elevation", "Use trekking poles for steep sections"},
            {"Weightlifting", "Strength", 6, "Moderate", "General weight training", "Focus on form, rest 60-90 sec between sets"},
            {"Push-ups", "Strength", 7, "Moderate", "Bodyweight chest exercise", "Keep body straight, lower chest to ground"},
            {"Pull-ups", "Strength", 8, "High", "Upper body pulling exercise", "Pull chin above bar, control descent"},
            {"Bench Press", "Strength", 6, "Moderate", "Barbell chest press", "Arch back slightly, lower bar to chest"},
            {"Deadlift", "Strength", 8, "High", "Barbell hip hinge movement", "Keep back straight, drive through heels"},
            {"Squats", "Strength", 7, "Moderate", "Lower body compound exercise", "Keep chest up, go below parallel"},
            {"Lunges", "Strength", 6, "Moderate", "Single-leg lower body", "Step forward, both knees at 90 degrees"},
            {"Bicep Curls", "Strength", 4, "Low", "Arm isolation exercise", "Keep elbows fixed, control weight"},
            {"Tricep Extensions", "Strength", 4, "Low", "Arm isolation exercise", "Extend arms fully, keep upper arms still"},
            {"Shoulder Press", "Strength", 6, "Moderate", "Overhead pressing", "Press directly overhead, don't arch back"},
            {"Plank", "Strength", 3, "Low", "Core stabilization", "Hold body straight, engage abs and glutes"},
            {"Crunches", "Strength", 4, "Low", "Abdominal exercise", "Lift shoulders off ground, don't pull neck"},
            {"Leg Press", "Strength", 6, "Moderate", "Machine lower body", "Don't lock knees, control weight"},
            {"Basketball", "Sports", 8, "High", "Full court game", "Keep moving, communicate with teammates"},
            {"Tennis (singles)", "Sports", 8, "High", "Competitive tennis", "Stay on toes, split-step before shots"},
            {"Soccer", "Sports", 9, "High", "Full field game", "Jog between sprints, communicate"},
            {"Volleyball", "Sports", 5, "Moderate", "Beach or court", "Stay low in ready position"},
            {"Badminton", "Sports", 6, "Moderate", "Recreational or competitive", "Use wrist for quick shots"},
            {"Table Tennis", "Sports", 4, "Low", "Ping pong", "Stay light on feet, watch opponent's paddle"},
            {"Yoga (Hatha)", "Flexibility", 3, "Low", "Gentle stretching and poses", "Breathe deeply, hold poses 30-60 sec"},
            {"Yoga (Vinyasa)", "Flexibility", 5, "Moderate", "Flowing yoga sequences", "Link breath with movement"},
            {"Pilates", "Flexibility", 4, "Low", "Core-focused mat work", "Engage core throughout movements"},
            {"Stretching", "Flexibility", 2, "Very Low", "Static stretching", "Hold each stretch 20-30 sec, don't bounce"},
            {"CrossFit", "HIIT", 12, "Very High", "Functional fitness", "Scale weight as needed, focus on form"},
            {"Boxing", "HIIT", 10, "High", "Heavy bag or sparring", "Keep hands up, rotate hips on punches"},
            {"Kickboxing", "HIIT", 10, "High", "Cardio kickboxing", "Full extension on kicks, keep core tight"},
            {"Burpees", "HIIT", 12, "Very High", "Full body conditioning", "Smooth transition between movements"},
            {"Mountain Climbers", "HIIT", 9, "High", "Core and cardio", "Keep hips down, drive knees forward"},
            {"Kettlebell Swings", "HIIT", 10, "High", "Posterior chain power", "Hinge at hips, drive through glutes"}
        };
        
        for (const auto& workout : workouts) {
            document doc;
            doc << "name" << workout.name
                << "category" << workout.category
                << "caloriesPerMinute" << workout.caloriesPerMinute
                << "intensity" << workout.intensity
                << "description" << workout.description
                << "instructions" << workout.instructions;
            collection.insert_one(doc.view());
        }
        
        cout << "Workout database initialized with " << workouts.size() << " exercises." << endl;
    } catch (const exception& e) {
        cerr << "Error initializing workout database: " << e.what() << endl;
    }
}

vector<WorkoutDatabaseItem> Database::searchWorkouts(const string& query) {
    vector<WorkoutDatabaseItem> results;
    try {
        auto collection = getCollection("workout_database");
        document filter;
        filter << "name" << open_document << "$regex" << query << "$options" << "i" << close_document;
        auto cursor = collection.find(filter.view());
        for (auto&& doc : cursor) {
            WorkoutDatabaseItem workout;
            workout.name = string(doc["name"].get_string().value.data());
            workout.category = string(doc["category"].get_string().value.data());
            workout.caloriesPerMinute = doc["caloriesPerMinute"].get_int32().value;
            workout.intensity = string(doc["intensity"].get_string().value.data());
            workout.description = string(doc["description"].get_string().value.data());
            workout.instructions = string(doc["instructions"].get_string().value.data());
            results.push_back(workout);
        }
    } catch (const exception& e) {
        cerr << "Error searching workouts: " << e.what() << endl;
    }
    return results;
}

vector<WorkoutDatabaseItem> Database::getAllWorkouts() {
    return searchWorkouts("");
}

WorkoutDatabaseItem Database::getWorkoutByName(const string& name) {
    WorkoutDatabaseItem workout;
    try {
        auto collection = getCollection("workout_database");
        document filter;
        filter << "name" << name;
        auto result = collection.find_one(filter.view());
        if (result) {
            auto view = result->view();
            workout.name = string(view["name"].get_string().value.data());
            workout.category = string(view["category"].get_string().value.data());
            workout.caloriesPerMinute = view["caloriesPerMinute"].get_int32().value;
            workout.intensity = string(view["intensity"].get_string().value.data());
            workout.description = string(view["description"].get_string().value.data());
            workout.instructions = string(view["instructions"].get_string().value.data());
        }
    } catch (const exception& e) {
        cerr << "Error getting workout: " << e.what() << endl;
    }
    return workout;
}

bool Database::addWorkoutEntry(const string& userId, const WorkoutEntry& workout) {
    try {
        auto collection = getCollection("workout_log");
        document doc;
        doc << "userId" << userId
            << "exercise" << workout.exercise
            << "duration" << workout.duration
            << "calories_burned" << workout.caloriesBurned
            << "date" << workout.date
            << "timestamp" << bsoncxx::types::b_date(chrono::system_clock::now());
        collection.insert_one(doc.view());
        return true;
    } catch (const exception& e) {
        cerr << "Error adding workout: " << e.what() << endl;
        return false;
    }
}

DailySummary Database::getTodaySummary(const string& userId, const string& date) {
    DailySummary summary;
    summary.user = getUser(userId);
    
    try {
        auto food_collection = getCollection("food_log");
        document food_filter;
        food_filter << "userId" << userId << "date" << date;
        auto food_cursor = food_collection.find(food_filter.view());

        for (auto&& doc : food_cursor) {
            FoodEntry food;
            food.name = string(doc["name"].get_string().value.data());
            food.calories = doc["calories"].get_int32().value;
            food.protein = doc["protein"].get_int32().value;
            food.carbs = doc["carbs"].get_int32().value;
            food.fat = doc["fat"].get_int32().value;
            food.date = date;
            summary.foods.push_back(food);
            summary.totalCalories += food.calories;
            summary.totalProtein += food.protein;
            summary.totalCarbs += food.carbs;
            summary.totalFat += food.fat;
        }

        auto workout_collection = getCollection("workout_log");
        auto workout_cursor = workout_collection.find(food_filter.view());

        for (auto&& doc : workout_cursor) {
            WorkoutEntry workout;
            workout.exercise = string(doc["exercise"].get_string().value.data());
            workout.duration = doc["duration"].get_int32().value;
            workout.caloriesBurned = doc["calories_burned"].get_int32().value;
            workout.date = date;
            summary.workouts.push_back(workout);
            summary.totalCaloriesBurned += workout.caloriesBurned;
        }
        summary.netCalories = summary.totalCalories - summary.totalCaloriesBurned;
    } catch (const exception& e) {
        cerr << "Error getting summary: " << e.what() << endl;
    }
    return summary;
}

string Database::createUser(const string& name, int age, int weight, int height, const string& goal) {
    try {
        auto collection = getCollection("users");
        bsoncxx::oid userId = bsoncxx::oid();
        auto now = chrono::system_clock::now();
        auto in_time_t = chrono::system_clock::to_time_t(now);
        stringstream ss;
        ss << put_time(localtime(&in_time_t), "%m/%d/%Y");
        
        document doc;
        doc << "_id" << userId << "name" << name << "age" << age << "weight" << weight << "height" << height << "goal" << goal << "memberSince" << ss.str() << "createdAt" << bsoncxx::types::b_date(now);
        collection.insert_one(doc.view());
        return userId.to_string();
    } catch (const exception& e) {
        cerr << "Error creating user: " << e.what() << endl;
        return "";
    }
}

bool Database::userExists(const string& userId) {
    try {
        auto collection = getCollection("users");
        document filter;
        filter << "_id" << bsoncxx::oid(userId);
        auto result = collection.find_one(filter.view());
        return result.has_value();
    } catch (...) {
        return false;
    }
}

User Database::getUser(const string& userId) {
    User user;
    try {
        auto collection = getCollection("users");
        document filter;
        filter << "_id" << bsoncxx::oid(userId);
        auto result = collection.find_one(filter.view());
        if (result) {
            auto view = result->view();
            user.id = userId;
            user.name = string(view["name"].get_string().value.data());
            user.age = view["age"].get_int32().value;
            user.weight = view["weight"].get_int32().value;
            user.height = view["height"].get_int32().value;
            user.goal = string(view["goal"].get_string().value.data());
            user.memberSince = string(view["memberSince"].get_string().value.data());
        }
    } catch (const exception& e) {
        cerr << "Error getting user: " << e.what() << endl;
    }
    return user;
}

vector<ProgressData> Database::getDailyProgress(const string& userId, int days) {
    vector<ProgressData> progress;
    try {
        auto food_collection = getCollection("food_log");
        auto workout_collection = getCollection("workout_log");
        for (int i = days - 1; i >= 0; --i) {
            auto now = chrono::system_clock::now();
            auto date = now - chrono::hours(24 * i);
            auto in_time_t = chrono::system_clock::to_time_t(date);
            stringstream ss;
            ss << put_time(localtime(&in_time_t), "%Y-%m-%d");
            string dateStr = ss.str();
            ProgressData day;
            day.date = dateStr.substr(5);
            day.calories = 0; day.protein = 0; day.carbs = 0; day.fat = 0; day.caloriesBurned = 0;
            document food_filter;
            food_filter << "userId" << userId << "date" << dateStr;
            auto food_cursor = food_collection.find(food_filter.view());
            for (auto&& doc : food_cursor) {
                day.calories += doc["calories"].get_int32().value;
                day.protein += doc["protein"].get_int32().value;
                day.carbs += doc["carbs"].get_int32().value;
                day.fat += doc["fat"].get_int32().value;
            }
            document workout_filter;
            workout_filter << "userId" << userId << "date" << dateStr;
            auto workout_cursor = workout_collection.find(workout_filter.view());
            for (auto&& doc : workout_cursor) {
                day.caloriesBurned += doc["calories_burned"].get_int32().value;
            }
            day.netCalories = day.calories - day.caloriesBurned;
            progress.push_back(day);
        }
    } catch (const exception& e) {
        cerr << "Error getting daily progress: " << e.what() << endl;
    }
    return progress;
}

vector<ProgressData> Database::getWeeklyProgress(const string& userId, int weeks) {
    vector<ProgressData> progress;
    try {
        auto food_collection = getCollection("food_log");
        auto workout_collection = getCollection("workout_log");
        
        for (int w = weeks - 1; w >= 0; --w) {
            ProgressData week;
            week.date = "Week " + to_string(weeks - w);
            week.calories = 0; week.protein = 0; week.carbs = 0; week.fat = 0; 
            week.caloriesBurned = 0; week.duration = 0;
            
            for (int d = 0; d < 7; ++d) {
                auto now = chrono::system_clock::now();
                auto date = now - chrono::hours(24 * (w * 7 + d));
                auto in_time_t = chrono::system_clock::to_time_t(date);
                stringstream ss;
                ss << put_time(localtime(&in_time_t), "%Y-%m-%d");
                string dateStr = ss.str();
                
                // Food totals
                document food_filter;
                food_filter << "userId" << userId << "date" << dateStr;
                auto food_cursor = food_collection.find(food_filter.view());
                for (auto&& doc : food_cursor) {
                    week.calories += doc["calories"].get_int32().value;
                    week.protein += doc["protein"].get_int32().value;
                    week.carbs += doc["carbs"].get_int32().value;
                    week.fat += doc["fat"].get_int32().value;
                }
                
                // Workout totals
                document workout_filter;
                workout_filter << "userId" << userId << "date" << dateStr;
                auto workout_cursor = workout_collection.find(workout_filter.view());
                for (auto&& doc : workout_cursor) {
                    week.caloriesBurned += doc["calories_burned"].get_int32().value;
                    week.duration += doc["duration"].get_int32().value;  // ADD THIS
                }
            }
            week.netCalories = week.calories - week.caloriesBurned;
            progress.push_back(week);
        }
    } catch (const exception& e) {
        cerr << "Error getting weekly progress: " << e.what() << endl;
    }
    return progress;
}

vector<ProgressData> Database::getMonthlyProgress(const string& userId, int months) {
    vector<ProgressData> progress;
    vector<string> monthNames = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", 
                                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    try {
        auto food_collection = getCollection("food_log");
        auto workout_collection = getCollection("workout_log");
        
        for (int m = months - 1; m >= 0; --m) {
            ProgressData month;
            month.calories = 0; month.protein = 0; month.carbs = 0; month.fat = 0;
            month.caloriesBurned = 0; month.duration = 0;
            
            auto now = chrono::system_clock::now();
            auto targetMonth = now - chrono::hours(24 * 30 * m);
            auto in_time_t = chrono::system_clock::to_time_t(targetMonth);
            tm* tm_ptr = localtime(&in_time_t);
            
            month.date = monthNames[tm_ptr->tm_mon];
            int year = tm_ptr->tm_year + 1900;
            int monthNum = tm_ptr->tm_mon + 1;
            string monthPrefix = to_string(year) + "-" + (monthNum < 10 ? "0" : "") + to_string(monthNum);
            
            // Food totals
            document food_filter;
            food_filter << "userId" << userId << "date" << open_document 
                       << "$regex" << "^" + monthPrefix << close_document;
            auto food_cursor = food_collection.find(food_filter.view());
            for (auto&& doc : food_cursor) {
                month.calories += doc["calories"].get_int32().value;
                month.protein += doc["protein"].get_int32().value;
                month.carbs += doc["carbs"].get_int32().value;
                month.fat += doc["fat"].get_int32().value;
            }
            
            // Workout totals
            document workout_filter;
            workout_filter << "userId" << userId << "date" << open_document 
                          << "$regex" << "^" + monthPrefix << close_document;
            auto workout_cursor = workout_collection.find(workout_filter.view());
            for (auto&& doc : workout_cursor) {
                month.caloriesBurned += doc["calories_burned"].get_int32().value;
                month.duration += doc["duration"].get_int32().value;  // ADD THIS
            }
            
            month.netCalories = month.calories - month.caloriesBurned;
            progress.push_back(month);
        }
    } catch (const exception& e) {
        cerr << "Error getting monthly progress: " << e.what() << endl;
    }
    return progress;
}

vector<WorkoutProgress> Database::getWorkoutProgress(const string& userId, int days) {
    vector<WorkoutProgress> progress;
    try {
        auto workout_collection = getCollection("workout_log");
        for (int i = days - 1; i >= 0; --i) {
            auto now = chrono::system_clock::now();
            auto date = now - chrono::hours(24 * i);
            auto in_time_t = chrono::system_clock::to_time_t(date);
            stringstream ss;
            ss << put_time(localtime(&in_time_t), "%Y-%m-%d");
            string dateStr = ss.str();
            WorkoutProgress day;
            day.date = dateStr.substr(5);
            day.duration = 0; day.caloriesBurned = 0; day.workoutCount = 0;
            document filter;
            filter << "userId" << userId << "date" << dateStr;
            auto cursor = workout_collection.find(filter.view());
            for (auto&& doc : cursor) {
                day.duration += doc["duration"].get_int32().value;
                day.caloriesBurned += doc["calories_burned"].get_int32().value;
                day.workoutCount++;
            }
            progress.push_back(day);
        }
    } catch (const exception& e) {
        cerr << "Error getting workout progress: " << e.what() << endl;
    }
    return progress;
}

crow::json::wvalue Database::getProgressSummary(const string& userId) {
    auto daily = getDailyProgress(userId, 7);
    auto weekly = getWeeklyProgress(userId, 4);
    auto monthly = getMonthlyProgress(userId, 6);
    auto workoutProgress = getWorkoutProgress(userId, 7);
    
    crow::json::wvalue response;
    
    // Build daily array manually
    crow::json::wvalue dailyArr;
    for (size_t i = 0; i < daily.size(); ++i) {
        crow::json::wvalue item;
        item["date"] = daily[i].date;
        item["calories"] = daily[i].calories;
        item["protein"] = daily[i].protein;
        item["carbs"] = daily[i].carbs;
        item["fat"] = daily[i].fat;
        item["caloriesBurned"] = daily[i].caloriesBurned;
        item["netCalories"] = daily[i].netCalories;
        dailyArr[i] = std::move(item);
    }
    response["daily"] = std::move(dailyArr);
    
    // Build weekly array
    crow::json::wvalue weeklyArr;
    for (size_t i = 0; i < weekly.size(); ++i) {
        crow::json::wvalue item;
        item["label"] = weekly[i].date;
        item["calories"] = weekly[i].calories;
        item["protein"] = weekly[i].protein;
        item["carbs"] = weekly[i].carbs;
        item["fat"] = weekly[i].fat;
        item["caloriesBurned"] = weekly[i].caloriesBurned;
        item["duration"] = weekly[i].duration;
        item["netCalories"] = weekly[i].netCalories;
        weeklyArr[i] = std::move(item);
    }
    response["weekly"] = std::move(weeklyArr);
    
    // Build monthly array
    crow::json::wvalue monthlyArr;
    for (size_t i = 0; i < monthly.size(); ++i) {
        crow::json::wvalue item;
        item["label"] = monthly[i].date;
        item["calories"] = monthly[i].calories;
        item["protein"] = monthly[i].protein;
        item["carbs"] = monthly[i].carbs;
        item["fat"] = monthly[i].fat;
        item["caloriesBurned"] = monthly[i].caloriesBurned;
        item["duration"] = monthly[i].duration;
        item["netCalories"] = monthly[i].netCalories;
        monthlyArr[i] = std::move(item);
    }
    response["monthly"] = std::move(monthlyArr);
    
    // Build workouts array
    crow::json::wvalue workoutsArr;
    for (size_t i = 0; i < workoutProgress.size(); ++i) {
        crow::json::wvalue item;
        item["date"] = workoutProgress[i].date;
        item["duration"] = workoutProgress[i].duration;
        item["caloriesBurned"] = workoutProgress[i].caloriesBurned;
        item["workoutCount"] = workoutProgress[i].workoutCount;
        workoutsArr[i] = std::move(item);
    }
    response["workouts"] = std::move(workoutsArr);
    
    // Summary stats
    int totalWorkouts = 0, totalDuration = 0;
    for (const auto& w : workoutProgress) {
        totalWorkouts += w.workoutCount;
        totalDuration += w.duration;
    }
    
    crow::json::wvalue summary;
    summary["totalWorkouts"] = totalWorkouts;
    summary["totalDuration"] = totalDuration;
    summary["avgDailyCalories"] = daily.empty() ? 0 : daily.back().calories;
    response["summary"] = std::move(summary);
    
    return response;
}