# --- Version ------------------------------------------------------------
# translations.cmake 2.2.9

# --- Version history ----------------------------------------------------
# v2.2.9: The catalog is the library's translations, carried by every program (docs/translations.md)
# v2.2.8: Initial release

# The library's own translation catalog, made in Poedit. US English is written in the code; every other language is a
# .po file in translations/, made from the template translations/chrono-cpp-library.pot.
#
#   cmake --build build --target update_library_translations
#       gathers every text of the library into translations/chrono-cpp-library.ts (Qt's own format) and from that
#       writes translations/chrono-cpp-library.pot, the template Poedit opens.
#
# Every program carries these files and loads them beside its own catalog (docs/translations.md); so does the example.

find_package(Qt6 REQUIRED COMPONENTS LinguistTools)

set(CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR "${PROJECT_SOURCE_DIR}/translations")

add_custom_target(update_library_translations
    COMMAND Qt6::lupdate -silent -locations relative -extensions cpp,h "${PROJECT_SOURCE_DIR}/src"
            -ts "${CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR}/chrono-cpp-library.ts"
    COMMAND Qt6::lconvert -i "${CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR}/chrono-cpp-library.ts"
            -o "${CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR}/chrono-cpp-library.pot" -of pot
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    COMMENT "Gathering the library's texts into translations/chrono-cpp-library.ts and chrono-cpp-library.pot"
    VERBATIM
)

# Compiles every .po into a .qm and carries them inside the given target, under :/i18n.
function(chrono_cpp_library_add_translations target)
    file(GLOB po_files CONFIGURE_DEPENDS "${CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR}/chrono-cpp-library_*.po")
    set(qm_files "")
    foreach(po_file IN LISTS po_files)
        get_filename_component(name "${po_file}" NAME_WE)
        set(qm_file "${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm")
        add_custom_command(
            OUTPUT "${qm_file}"
            COMMAND Qt6::lconvert -i "${po_file}" -o "${qm_file}" -of qm
            DEPENDS "${po_file}"
            VERBATIM
        )
        list(APPEND qm_files "${qm_file}")
    endforeach()
    if(qm_files)
        qt_add_resources(${target} chrono_cpp_library_translations
            PREFIX "/i18n"
            BASE "${CMAKE_CURRENT_BINARY_DIR}/i18n"
            FILES ${qm_files}
        )
    endif()
endfunction()
