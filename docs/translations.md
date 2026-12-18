# Translations

The library carries its own translations, as Qt carries `qtbase_<language>.qm` for its own dialogs. Each program
loads the library's catalog beside its own; the program's catalog holds only the program's own texts.

## The catalog

`translations/` of the library holds:

1. `chrono-cpp-library.pot`, the template Poedit opens, made from `chrono-cpp-library.ts` (Qt's own format).
2. `chrono-cpp-library_<language>.po`, one per language: `da`, `de`, `en_GB`, `es`, `fr`, `it`, `nl`, `nb`, `pt_PT`,
   `fi`, `sv` and `ja`. US English (`en_US`) is written in the code and needs no file. Every text is translated in
   every language, with its placeholders (`%1`, `%2`, ...) kept; `tests/test_translations.cpp` checks that.

After a change of the library's texts, `cmake --build build --target update_library_translations` (in the library
built on its own) gathers them again into the `.ts` and the `.pot`; each `.po` is then brought up to date from the `.pot`
in Poedit and its new texts translated.

## In a program

1. **Carry the catalog.** The program compiles each `.po` of `${chrono_cpp_library_SOURCE_DIR}/translations` into a
   `.qm` with `lconvert` and carries it among its resources, for example under `:/i18n`. The library's
   `cmake/translations.cmake` shows how (`chrono_cpp_library_add_translations`, used by the example program).
2. **Load it beside the program's own.** At the start and at every change of language, the program installs a
   `QTranslator` with `:/i18n/chrono-cpp-library_<language>` besides its own translator and Qt's
   `qtbase_<language>`; for US English it installs none. The change of translators makes every window of the
   library show its texts again. `example/main.cpp` (`ExampleGeneral::setLanguage`) shows it in full.
3. **The names of days and months.** Before the translators change, the program calls
   `CRegionalFormats::setProgramLanguage(code)` ([regional formats](regional-formats.md)).
4. **Drop the library's texts from the program's own catalog.** The program runs `lupdate` over its own sources only,
   no longer over `${chrono_cpp_library_SOURCE_DIR}/src`, so its catalog keeps only its own texts and the library's
   texts are translated once, in the library.
