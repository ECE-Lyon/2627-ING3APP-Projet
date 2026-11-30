cmake_minimum_required(VERSION 3.12)
project(Arene C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Les fichiers sources du jeu : tous les .c de src/ sont pris automatiquement.
# Si vous ajoutez un fichier, rechargez CMake dans CLion : File -> Reload CMake Project.
# ---------------------------------------------------------------------------
file(GLOB SOURCES_JEU CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.c)

# Le jeu : configuration "Arene" en haut à droite de CLion.
add_executable(Arene main.c ${SOURCES_JEU})
target_include_directories(Arene PRIVATE src)
target_compile_options(Arene PRIVATE -Wall -Wextra)

# ---------------------------------------------------------------------------
# Les tests : un programme par fichier tests/test_*.c (configurations "test_combattant",
# "test_hasard"...). Chacun est compilé avec le code de src/, mais SANS main.c.
# ---------------------------------------------------------------------------
enable_testing()
file(GLOB FICHIERS_TESTS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.c)
foreach (FICHIER_TEST ${FICHIERS_TESTS})
    get_filename_component(NOM_TEST ${FICHIER_TEST} NAME_WE)
    add_executable(${NOM_TEST} ${FICHIER_TEST} ${SOURCES_JEU})
    target_include_directories(${NOM_TEST} PRIVATE src tests)
    target_compile_options(${NOM_TEST} PRIVATE -Wall -Wextra)
    add_test(NAME ${NOM_TEST} COMMAND ${NOM_TEST})
endforeach ()

# ---------------------------------------------------------------------------
# Les expériences du jour 4 : de petits programmes indépendants du jeu
# (configurations "experience1_pile", "experience2_adresse_locale", "experience3_malloc").
# ---------------------------------------------------------------------------
file(GLOB FICHIERS_EXPERIENCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/experiences/*.c)
foreach (FICHIER_EXPERIENCE ${FICHIERS_EXPERIENCES})
    get_filename_component(NOM_EXPERIENCE ${FICHIER_EXPERIENCE} NAME_WE)
    add_executable(${NOM_EXPERIENCE} ${FICHIER_EXPERIENCE})
    target_compile_options(${NOM_EXPERIENCE} PRIVATE -Wall -Wextra)
endforeach ()
