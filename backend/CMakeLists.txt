cmake_minimum_required(VERSION 3.16)
project(GameApi LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  Crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG v1.2.1
)
FetchContent_MakeAvailable(Crow)

add_executable(game-api main.cpp)
target_link_libraries(game-api PRIVATE Crow::Crow)
