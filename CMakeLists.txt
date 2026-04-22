cmake_minimum_required(VERSION 3.14)
project(FitnessTracker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

find_package(asio CONFIG REQUIRED)
find_package(Crow CONFIG REQUIRED)

# MongoDB paths
set(MONGOCXX_BASE "/opt/homebrew/Cellar/mongo-cxx-driver/4.2.0")
set(MONGOC_BASE "/opt/homebrew/Cellar/mongo-c-driver/2.2.4")

add_executable(fitness_tracker main.cpp Database.cpp)

target_include_directories(fitness_tracker PRIVATE
    "${MONGOCXX_BASE}/include/mongocxx/v_noabi"
    "${MONGOCXX_BASE}/include/bsoncxx/v_noabi"
    "${MONGOCXX_BASE}/include"
)

target_link_libraries(fitness_tracker PRIVATE 
    Crow::Crow
    "${MONGOCXX_BASE}/lib/libmongocxx.dylib"
    "${MONGOCXX_BASE}/lib/libbsoncxx.dylib"
    "${MONGOC_BASE}/lib/libmongoc2.dylib"
    "${MONGOC_BASE}/lib/libbson2.dylib"
)