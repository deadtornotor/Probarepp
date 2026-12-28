include_guard(GLOBAL)

# project_setup_target_compiler_options() lives in CompilerOptions; for
# installed consumers it is found via the CMAKE_MODULE_PATH entry that
# includes this file. Skip if the command is already available.
if(NOT COMMAND probare_setup_target_compiler_options)
    include(CompilerOptions)
endif()

# ====================================================================
# Internal helpers
# ====================================================================

# Resolve the library target to link test executables against.
# Works both for in-tree builds (probarepp) and for consumers that
# pulled us in via find_package (probarepp::probarepp).
function(_probare_test_library OUT_VAR)
    if(TARGET probarepp)
        set(${OUT_VAR} probarepp PARENT_SCOPE)
    elseif(TARGET probarepp::probarepp)
        set(${OUT_VAR} probarepp::probarepp PARENT_SCOPE)
    else()
        message(FATAL_ERROR "add_probare_test: probarepp library target not found")
    endif()
endfunction()

# Resolve the main library target (same in-tree / find_package logic).
function(_probare_main_library OUT_VAR)
    if(TARGET probarepp_main)
        set(${OUT_VAR} probarepp_main PARENT_SCOPE)
    elseif(TARGET probarepp::probarepp_main)
        set(${OUT_VAR} probarepp::probarepp_main PARENT_SCOPE)
    else()
        message(FATAL_ERROR "MAIN requested but probarepp_main target not found")
    endif()
endfunction()

# ====================================================================
# add_probare_test(<target> [MAIN])
# ====================================================================
#
# Applies the project compiler options to an existing target, links it
# against probarepp and registers it as a CTest test. With MAIN it also
# links against the probarepp_main library.
function(add_probare_test TARGET)
    cmake_parse_arguments(
        PROBARE_ADD_TEST
        "MAIN"
        ""
        ""
        ${ARGN}
    )

    if(PROBARE_ADD_TEST_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "add_probare_test: unexpected arguments: ${PROBARE_ADD_TEST_UNPARSED_ARGUMENTS}")
    endif()

    # Linking probarepp raises this target to C++20 via the library's PUBLIC
    # cxx_std_20. If the consumer explicitly pinned a lower standard, that
    # upgrade is silent — warn instead.
    get_target_property(PROBARE_ADD_TEST_CXX_STANDARD ${TARGET} CXX_STANDARD)
    if(PROBARE_ADD_TEST_CXX_STANDARD MATCHES "^[0-9]+$" AND PROBARE_ADD_TEST_CXX_STANDARD LESS 20)
        message(AUTHOR_WARNING
            "probarepp requires C++20 but ${TARGET} pins C++${PROBARE_ADD_TEST_CXX_STANDARD}; "
            "it will be raised to C++20 by CMake.")
    endif()

    _probare_test_library(PROBARE_TEST_LIBRARY)

    probare_setup_target_compiler_options(${TARGET})

    target_link_libraries(${TARGET} PRIVATE ${PROBARE_TEST_LIBRARY})

    if(PROBARE_ADD_TEST_MAIN)
        _probare_main_library(PROBARE_MAIN_LIBRARY)
        target_link_libraries(${TARGET} PRIVATE ${PROBARE_MAIN_LIBRARY})
    endif()

    add_test(NAME ${TARGET} COMMAND ${TARGET})
endfunction()

# ====================================================================
# create_probare_test(<name> [MAIN] [DIR <directory>] [SOURCES <files...>])
# ====================================================================
#
# Creates a test executable target and wires it up via add_probare_test.
# Sources come from a directory (globbed recursively) and/or an explicit
# file list, or from both. MAIN additionally links probarepp_main.

function(create_probare_test TARGET)
    cmake_parse_arguments(
        PROBARE_TEST
        "MAIN"
        "DIR"
        "SOURCES"
        ${ARGN}
    )

    set(TEST_SRC_FILES ${PROBARE_TEST_SOURCES})

    if(PROBARE_TEST_DIR)
        file(GLOB_RECURSE PROBARE_TEST_GLOBBED CONFIGURE_DEPENDS
            "${PROBARE_TEST_DIR}/*.hpp"
            "${PROBARE_TEST_DIR}/*.cpp"
            "${PROBARE_TEST_DIR}/*.h"
            "${PROBARE_TEST_DIR}/*.c"
        )

        if(NOT PROBARE_TEST_GLOBBED)
            message(FATAL_ERROR "create_probare_test(${TARGET}): no sources found in ${PROBARE_TEST_DIR}")
        endif()

        list(APPEND TEST_SRC_FILES ${PROBARE_TEST_GLOBBED})
    endif()

    if(NOT TEST_SRC_FILES)
        message(FATAL_ERROR "create_probare_test(${TARGET}): no DIR or SOURCES given")
    endif()

    add_executable(${TARGET} ${TEST_SRC_FILES})

    if(PROBARE_TEST_MAIN)
        add_probare_test(${TARGET} MAIN)
    else()
        add_probare_test(${TARGET})
    endif()
endfunction()
