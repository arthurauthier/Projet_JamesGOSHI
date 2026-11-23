cmake_minimum_required(VERSION 3.16)
project(Cesichi CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.6 COMPONENTS graphics window audio system REQUIRED)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(Cesichi ${SOURCES})
target_include_directories(Cesichi PRIVATE src)
target_link_libraries(Cesichi PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)

# copie les ressources à côté de l'exécutable
add_custom_command(TARGET Cesichi POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Cesichi>/assets)
          