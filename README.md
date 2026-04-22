# Fitness & Nutrition Tracker

A high-performance fitness tracker built with C++ (Crow framework) and MongoDB.

## Prerequisites

- C++17 compatible compiler (GCC 15+ or Clang)
- MongoDB (running locally or remotely)
- CMake 3.14+
- vcpkg (for Crow dependencies)

## macOS Installation

### 1. Install Dependencies
```bash
# Install MongoDB
brew tap mongodb/brew
brew install mongodb-community

# Install MongoDB C++ drivers
brew install mongo-c-driver mongo-cxx-driver

# Start MongoDB
brew services start mongodb-community