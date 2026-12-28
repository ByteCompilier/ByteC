cmake_minimum_required(VERSION 4.3)
project(ByteC C)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
if(WIN32)
enable_language(RC)
endif()

add_executable(ByteC
        src/dictionary/dictionary.c
        third_party/iniparser/iniparser.c
        src/vm/main.c
        src/parser/parser.c
        src/preprocessor/preprocessor.c
)
if(WIN32)
add_executable(bytec_installer
        src/installer/install.c
        resources.rc
)

add_executable(bytec_uninstaller
        src/installer/deinstall.c
)

add_executable(bpm src/bpm/Bpm.c src/dictionary/dictionary.c third_party/iniparser/iniparser.c
)
endif()
target_compile_options(ByteC PRIVATE -fanalyzer -g -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wformat-security -Wdouble-promotion -Wundef -Wstrict-prototypes -Wold-style-definition -Wnull-dereference -fno-common -fstrict-aliasing -Wstrict-aliasing=2 -Wpointer-arith -Wcast-qual -Wswitch-enum -Wvla -Wanalyzer-file-leak -Wanalyzer-fd-leak)
target_compile_options(bpm PRIVATE -fanalyzer -g -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wformat-security -Wdouble-promotion -Wundef -Wstrict-prototypes -Wold-style-definition -Wnull-dereference -fno-common -fstrict-aliasing -Wstrict-aliasing=2 -Wpointer-arith -Wcast-qual -Wswitch-enum -Wvla -Wanalyzer-file-leak -Wanalyzer-fd-leak)
target_compile_options(bytec_uninstaller PRIVATE -g -fanalyzer -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wformat-security -Wdouble-promotion -Wundef -Wstrict-prototypes -Wold-style-definition -Wnull-dereference -fno-common -fstrict-aliasing -Wstrict-aliasing=2 -Wpointer-arith -Wcast-qual -Wswitch-enum -Wvla -Wanalyzer-file-leak -Wanalyzer-fd-leak)
target_compile_options(bytec_installer PRIVATE -g -fanalyzer -Wall -Wextra -Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wformat-security -Wdouble-promotion -Wundef -Wstrict-prototypes -Wold-style-definition -Wnull-dereference -fno-common -fstrict-aliasing -Wstrict-aliasing=2 -Wpointer-arith -Wcast-qual -Wswitch-enum -Wvla -Wanalyzer-file-leak -Wanalyzer-fd-leak)
if(WIN32)
target_link_libraries(bpm PRIVATE urlmon wininet pthread)

add_dependencies(bytec_installer ByteC bpm)

set_source_files_properties(resources.rc PROPERTIES
        OBJECT_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/ByteC.exe;${CMAKE_CURRENT_BINARY_DIR}/bpm.exe;"
)
endif()
set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/third_party/raylib")

add_library(raylib STATIC IMPORTED)

set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION
        "${RAYLIB_DIR}/libraylib.a"

        INTERFACE_INCLUDE_DIRECTORIES
        "${RAYLIB_DIR}"
)
# In here please set your libraries!
target_link_libraries(ByteC PRIVATE
        raylib
        opengl32
        gdi32
        winmm
)
if(WIN32)
target_link_libraries(bytec_uninstaller PRIVATE
        shell32
)
endif()