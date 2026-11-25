cmake_minimum_required(VERSION 3.16)
project(Cesichi CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW ON)
set(SFML_BUILD_NETWORK OFF)   # inutile pour Cesichi
FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(Cesichi ${SOURCES})
target_include_directories(Cesichi PRIVATE src)
target_link_libraries(Cesichi PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)

add_custom_command(TARGET Cesichi POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Cesichi>/assets)