cmake_minimum_required(VERSION 3.30)
project(RageRiders)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # TIME SAVER
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 20)


if (APPLE)
    set(MACOSX_BUNDLE_ICON_FILE icon.icns)
    set_source_files_properties("${CMAKE_SOURCE_DIR}/comp/icon.icns" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    add_executable(RageRiders MACOSX_BUNDLE src/main.cpp src/CoSS.cpp src/level/Level.cpp src/controller/Control.cpp comp/icon.icns)

else()
    add_executable(RageRiders src/main.cpp src/CoSS.cpp src/level/Level.cpp src/controller/Control.cpp)
endif()
set_target_properties(RageRiders PROPERTIES RUNTIME_OUTPUT_DIRECTORY "build")


# find_package(SDL3 REQUIRED)
add_subdirectory(external/sdl)
find_package(nlohmann_json REQUIRED)
target_link_libraries(RageRiders PRIVATE SDL3::SDL3)
target_link_libraries(RageRiders PRIVATE nlohmann_json::nlohmann_json)


if (APPLE)
    set_target_properties(RageRiders PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE INSTALL_RPATH_USE_LINK_PATH TRUE INSTALL_RPATH "@executable_path/../Resources/lib")
    add_custom_command(TARGET RageRiders POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> "build/RageRiders.app/Contents/Resources/lib/$<TARGET_FILE_NAME:SDL3::SDL3>")
    add_custom_command(TARGET RageRiders POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/shaders/write/default.metallib" "build/RageRiders.app/Contents/Resources/shaders/")
    # add_custom_command(
    #     TARGET RageRiders POST_BUILD
    #     COMMAND ${CMAKE_COMMAND} -E copy_directory
    #     ${CMAKE_CURRENT_SOURCE_DIR}/your_directory
    #     $<TARGET_FILE_DIR:your_target>/your_directory
    # )


elseif (UNIX)
    file(COPY "buildfiles/Resources" DESTINATION "RageRiders")
    add_custom_command(TARGET RageRiders POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/shaders/write/default.vert.spv" "build/shaders/")
    add_custom_command(TARGET RageRiders POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/shaders/write/default.frag.spv" "build/shaders/")
endif()
