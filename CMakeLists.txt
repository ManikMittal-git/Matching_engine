cmake_minimum_required(VERSION 3.10) # user should have this version installed to use it
project(MatchingEngine VERSION 1.0) # it names the whole environment as MatchingEngine, so it knows to run this settings

# to force cmake to use c++ 20 only, otherwise dont let run
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED true)

# this tells cmake to include these directories while checking 'include'
include_directories(include)

# final execution command to tell cmake to gather all listed source files and compile them into a runnable program named engine in this case
add_executable(engine src/main.cpp)