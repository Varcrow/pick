cmake_minimum_required(VERSION 3.31)
project(pick LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(clargs
  GIT_REPOSITORY https://github.com/Varcrow/clargs.git
  GIT_TAG v0.1.0)
FetchContent_MakeAvailable(clargs)

add_executable(${PROJECT_NAME} "src/main.cpp")
target_link_libraries(${PROJECT_NAME} PRIVATE clargs::clargs)
