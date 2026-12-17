cmake_minimum_required(VERSION 3.16)
project(PhoneBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_PREFIX_PATH "D:/qt_me/5.14.2/mingw73_64")

find_package(Qt5 COMPONENTS Widgets Sql REQUIRED)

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
target_link_libraries(phonebook_core PUBLIC nlohmann_json::nlohmann_json Qt5::Widgets Qt5::Sql)
add_executable(phonebook main.cpp)
target_link_libraries(phonebook PRIVATE phonebook_core)