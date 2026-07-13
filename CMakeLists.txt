cmake_minimum_required(VERSION 4.2)
project(sqlLite3WithAGY LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)

# Find threads package (necessary for SQLite thread safety support)
find_package(Threads REQUIRED)

# Compile SQLite3 as a static library
add_library(sqlite3 STATIC 
    sqlite3/sqlite3.c 
    sqlite3/sqlite3.h
)

# Set include directories for sqlite3 targets
target_include_directories(sqlite3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/sqlite3)

# Link threads package to sqlite3
target_link_libraries(sqlite3 PRIVATE Threads::Threads)

# Define main executable and link it with SQLite3
add_executable(sqlLite3WithAGY main.cpp)
target_link_libraries(sqlLite3WithAGY PRIVATE sqlite3)

