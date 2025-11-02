cmake_minimum_required(VERSION 3.30)
project(RageRiders)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # TIME SAVER
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 20)

add_executable(RageRiders src/main.cpp src/DebugLogger.cpp src/CoSS.cpp src/level/Level.cpp)
set_target_properties(RageRiders PROPERTIES RUNTIME_OUTPUT_DIRECTORY "RageRiders")


find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)
find_package(nlohmann_json REQUIRED)
target_link_libraries(RageRiders PRIVATE SDL3::SDL3)
target_link_libraries(RageRiders PRIVATE SDL3_ttf::SDL3_ttf)
target_link_libraries(RageRiders PRIVATE nlohmann_json::nlohmann_json)


if (APPLE)
    set_target_properties(RageRiders PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE INSTALL_RPATH_USE_LINK_PATH TRUE INSTALL_RPATH "@executable_path/../Resources/lib")
    add_custom_command(TARGET RageRiders POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> "build/RageRiders/../Resources/lib")
elseif (UNIX)
    file(COPY "buildfiles/Resources" DESTINATION "RageRiders")
endif()
