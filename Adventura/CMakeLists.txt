# CMakeList.txt: Projekt CMake pro Adventura, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (Adventura "Adventura.cpp" "Adventura.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Adventura PROPERTY CXX_STANDARD 20)
endif()

# Kopírovat map.txt do výstupního adresáře
add_custom_command(TARGET Adventura POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/map.txt"
        "$<TARGET_FILE_DIR:Adventura>/map.txt"
)

# TODO: V případě potřeby přidejte testy a cíle instalace.
