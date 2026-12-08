cmake_minimum_required(VERSION 3.16)
project(Cesichi LANGUAGES C CXX)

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

# DoomGeneric fournit le moteur Doom; le rendu et les entrées sont adaptés à SFML.
set(DOOMGENERIC_DIR ${CMAKE_SOURCE_DIR}/third_party/doomgeneric/doomgeneric)
file(STRINGS ${DOOMGENERIC_DIR}/Makefile.win DOOM_SOURCE_LINE REGEX "^SRC_DOOM")
string(REGEX REPLACE "^SRC_DOOM = " "" DOOM_SOURCE_NAMES "${DOOM_SOURCE_LINE}")
string(REPLACE ".o" ".c" DOOM_SOURCE_NAMES "${DOOM_SOURCE_NAMES}")
separate_arguments(DOOM_SOURCE_NAMES UNIX_COMMAND "${DOOM_SOURCE_NAMES}")
list(REMOVE_ITEM DOOM_SOURCE_NAMES doomgeneric_win.c)
set(DOOM_ENGINE_SOURCES)
foreach(DOOM_SOURCE IN LISTS DOOM_SOURCE_NAMES)
    list(APPEND DOOM_ENGINE_SOURCES ${DOOMGENERIC_DIR}/${DOOM_SOURCE})
endforeach()
target_sources(Cesichi PRIVATE ${DOOM_ENGINE_SOURCES})

target_include_directories(Cesichi PRIVATE src ${DOOMGENERIC_DIR})
target_compile_definitions(Cesichi PRIVATE SNDSERV _DEFAULT_SOURCE DOOMGENERIC_RESX=640 DOOMGENERIC_RESY=400)

target_link_libraries(Cesichi PRIVATE
    sfml-graphics sfml-window sfml-audio sfml-system
)
if(UNIX)
    target_link_libraries(Cesichi PRIVATE m)
endif()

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
