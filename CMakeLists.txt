cmake_minimum_required(VERSION 3.16)
project(Cesichi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# # --- SFML 2.x : celle du système si elle existe, sinon la 2.6.1 est téléchargée ---
# find_package(SFML 2.5 COMPONENTS graphics window audio system QUIET)
# if(NOT SFML_FOUND)
#     message(STATUS "SFML 2.x introuvable : téléchargement de la 2.6.1")
#     include(FetchContent)
#     set(BUILD_SHARED_LIBS OFF)
#     FetchContent_Declare(
#         SFML
#         GIT_REPOSITORY https://github.com/SFML/SFML.git
#         GIT_TAG        2.6.1
#         GIT_SHALLOW    ON
#     )
#     FetchContent_MakeAvailable(SFML)
# endif()

# --- Sources : tous les .cpp de src/ ---
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(Cesichi ${SOURCES})

target_include_directories(Cesichi PRIVATE src)

target_link_libraries(Cesichi PRIVATE
    sfml-graphics sfml-window sfml-audio sfml-system
)

target_compile_options(Cesichi PRIVATE -Wall -Wextra)

# --- Copie des ressources à côté de l'exécutable (seulement si le dossier existe) ---
if(EXISTS ${CMAKE_SOURCE_DIR}/assets)
    add_custom_command(TARGET Cesichi POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/assets
                $<TARGET_FILE_DIR:Cesichi>/assets
    )
endif()

# --- Tests unitaires (n'ont pas besoin de SFML) ---
add_executable(Tests tests/tests.cpp src/creature/Need.cpp src/core/GameClock.cpp)
target_include_directories(Tests PRIVATE src)
target_compile_options(Tests PRIVATE -Wall -Wextra -UNDEBUG)