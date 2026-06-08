cmake_minimum_required(VERSION 3.15)

project(DistributedCacheServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_TARGET cache_server)

add_executable(${PROJECT_TARGET}
    main.cpp
    src/DoofusCache.cpp
    src/DoofusCache.h
    src/Bucket.cpp
    src/Bucket.h
    tests/ )

include(FetchContent)

# 1. Fetch Crow Web Framework Second
FetchContent_Declare(
  Crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG master
)
FetchContent_MakeAvailable(Crow)
target_link_libraries(${PROJECT_TARGET} PRIVATE Crow::Crow)
