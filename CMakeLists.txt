cmake_minimum_required(VERSION 3.10.0)
project(Bomberman_SFML-main VERSION 0.1.0 LANGUAGES C CXX)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(Bomberman_SFML-main Bomb.cpp Player.cpp main.cpp)


target_link_libraries(Bomberman_SFML-main PRIVATE 
    SFML::Graphics 
    SFML::Window 
    SFML::System
)
