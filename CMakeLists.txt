cmake_minimum_required(VERSION 3.16)
project(Cesichi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- SFML 2.6.1 : telechargee et compilee avec le projet ---
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)   # liaison statique : pas de .so a installer
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.1
    GIT_SHALLOW    ON
)
FetchContent_MakeAvailable(SFML)

# --- Sources : tous les .cpp de src/ (CONFIGURE_DEPENDS detecte les nouveaux fichiers) ---
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(Cesichi ${SOURCES})

# --- Dossiers d'include : permet d'ecrire #include "Creature.hpp" sans le chemin ---
target_include_directories(Cesichi PRIVATE
    src
    src/core
    src/creature
    src/creature/forms
    src/minigames
    src/graphics
    src/audio
    src/demo
)

target_link_libraries(Cesichi PRIVATE
    sfml-graphics sfml-window sfml-audio sfml-system
)

target_compile_options(Cesichi PRIVATE -Wall -Wextra)

# --- Copie des ressources a cote de l'executable apres chaque compilation ---
add_custom_command(TARGET Cesichi POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:Cesichi>/assets
)