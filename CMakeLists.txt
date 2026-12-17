cmake_minimum_required(VERSION 3.16)
project(PhoneBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE APP_SOURCES
    src/models/*.cpp
    src/validation/*.cpp
    src/storage/*.cpp
    src/core/*.cpp
    src/ui/*.cpp
)

add_library(phonebook_core ${APP_SOURCES})
target_include_directories(phonebook_core PUBLIC src)

include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)
target_link_libraries(phonebook_core PRIVATE nlohmann_json::nlohmann_json)

add_executable(phonebook main.cpp)
target_link_libraries(phonebook PRIVATE phonebook_core)