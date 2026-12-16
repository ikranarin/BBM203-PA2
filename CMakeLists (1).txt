cmake_minimum_required(VERSION 3.10)
project(QuakeAssist CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(quake_assist
    main.cpp
    QuakeAssistController.cpp
    RequestQueue.cpp
    MissionStack.cpp
    Team.cpp
    Request.cpp
)

if(MSVC)
    target_compile_options(quake_assist PRIVATE /W4)
else()
    target_compile_options(quake_assist PRIVATE -Wall)
endif()
