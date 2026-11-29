cmake_minimum_required(VERSION 3.10)
project(ATC_Simulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DSEPARATE_COMPILATION)

include_directories(include)

set(SOURCES
    src/Registration.cpp
    src/HashTable.cpp
    src/EmergencyLanding.cpp
    src/CommandHistory.cpp
    src/BSTflight.cpp
    src/AVLflight.cpp
    src/SpaceGraph.cpp
    src/RadarSweep.cpp
    src/RouteFinder.cpp
    src/RadarMST.cpp
    src/LeaderBoard.cpp
    src/GameEngine.cpp
)

add_executable(atc_sim main.cpp ${SOURCES})
