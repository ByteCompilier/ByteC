cmake_minimum_required(VERSION 4.3)
project(ByteC C)

set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(WIN32)
    enable_language(RC)
endif()

function(bytec_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${target} PRIVATE
            -fanalyzer
            -g
            -Wall
            -Wextra
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wformat=2
            -Wformat-security
            -Wdouble-promotion
            -Wundef
            -Wstrict-prototypes
            -Wold-style-definition
            -Wnull-dereference
            -fno-common
            -fstrict-aliasing
            -Wstrict-aliasing=2
            -Wpointer-arith
            -Wcast-qual
            -Wswitch-enum
            -Wvla
            -Wanalyzer-file-leak
            -Wanalyzer-fd-leak
        )
    elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
        target_compile_options(${target} PRIVATE
            -g
            -Wall
            -Wextra
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wformat=2
            -Wformat-security
            -Wdouble-promotion
            -Wundef
            -Wstrict-prototypes
            -Wold-style-definition
            -Wpointer-arith
            -Wcast-qual
            -Wswitch-enum
            -Wvla
        )
    endif()
endfunction()

add_executable(ByteC
    src/dictionary/dictionary.c
    third_party/iniparser/iniparser.c
    src/vm/main.c
    src/parser/parser.c
    src/preprocessor/preprocessor.c
)
bytec_enable_warnings(ByteC)

if(WIN32)
    add_executable(bytec_installer
        src/installer/install.c
        resources.rc
    )

    add_executable(bytec_uninstaller
        src/installer/deinstall.c
    )

    add_executable(bpm
        src/bpm/Bpm.c
        src/dictionary/dictionary.c
        third_party/iniparser/iniparser.c
    )

    bytec_enable_warnings(bytec_installer)
    bytec_enable_warnings(bytec_uninstaller)
    bytec_enable_warnings(bpm)

    target_link_libraries(bpm PRIVATE
        urlmon
        wininet
        pthread
    )

    target_link_libraries(bytec_uninstaller PRIVATE
        shell32
    )

    add_dependencies(bytec_installer ByteC bpm)

    set_source_files_properties(resources.rc PROPERTIES
        OBJECT_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/ByteC.exe;${CMAKE_CURRENT_BINARY_DIR}/bpm.exe"
    )

    # The checked-in Raylib libraries are Windows/MinGW builds.
    set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/third_party/raylib")

    add_library(raylib STATIC IMPORTED)
    set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION "${RAYLIB_DIR}/libraylib.a"
        INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_DIR}"
    )

    target_link_libraries(ByteC PRIVATE
        raylib
        opengl32
        gdi32
        winmm
    )
else()
    # The bundled Raylib archives are Windows-specific. Build the portable
    # interpreter without the optional audio module on non-Windows systems.
    target_compile_definitions(ByteC PRIVATE _NO_AUDIO)
    message(STATUS "Non-Windows build: building the ByteC interpreter only; audio, BPM, installer and uninstaller are disabled.")
endif()
