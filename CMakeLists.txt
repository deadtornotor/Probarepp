# ====================================================================
# CMake Modules
# ====================================================================

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake"
)

# ====================================================================
# Prevent in-source builds
# ====================================================================

include(ProbarePreventInSourceBuilds)

# ====================================================================
# Project
# ====================================================================

set(PROJECT_NAME "probarepp")
string(TOUPPER "${PROJECT_NAME}" PROJECT)

cmake_minimum_required(VERSION 4.0)

project(
    ${PROJECT_NAME}
    VERSION 1.3.0
    DESCRIPTION "Small and simple multithreaded c++ testing library"
    LANGUAGES CXX
)

# ====================================================================
# Main project detection
# ====================================================================

set(MAIN_PROJECT OFF)

if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(MAIN_PROJECT ON)
endif()

# ====================================================================
# GNU install dirs
# ====================================================================

include(GNUInstallDirs)

# ====================================================================
# Global Setup
# ====================================================================

include(ProbareOptions)
include(ProbareSettings)
include(ProbareCompilerOptions)
include(ProbareTest)

# ====================================================================
# Default out directories
# ====================================================================

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${${PROJECT}_DIST_DIR}/${CMAKE_INSTALL_BINDIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${${PROJECT}_DIST_DIR}/${CMAKE_INSTALL_LIBDIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${${PROJECT}_DIST_DIR}/${CMAKE_INSTALL_LIBDIR}")

foreach(CONFIG ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER ${CONFIG} CONFIG_UPPER)

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${CMAKE_BINARY_DIR}/${CONFIG}/${CMAKE_INSTALL_BINDIR}")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${CMAKE_BINARY_DIR}/${CONFIG}/${CMAKE_INSTALL_LIBDIR}")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${CMAKE_BINARY_DIR}/${CONFIG}/${CMAKE_INSTALL_LIBDIR}")
endforeach()


# ==============================================================================
# Source files
# ==============================================================================

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/version.cpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/src/version.cpp"
    @ONLY
)


file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.[ch]pp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.[ch]"
)

# main.cpp belongs to the probarepp_main library, not the probarepp library
list(FILTER SRC_FILES EXCLUDE REGEX ".*/src/main\\.cpp$")

file(GLOB_RECURSE INCLUDE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.[ch]pp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.[ch]"
)

# ==============================================================================
# Library
# ==============================================================================

add_library(
    ${PROJECT_NAME} STATIC
    ${SRC_FILES}
    ${INCLUDE_FILES}
    "${CMAKE_CURRENT_BINARY_DIR}/src/version.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/probare"
)

probare_setup_target_compiler_options(${PROJECT_NAME})

# Propagate the C++20 requirement to every consumer that links probarepp
# (FetchContent / find_package / add_probare_test). CMake raises a consumer
# that pins a lower standard up to C++20, and errors out if the compiler does
# not support C++20 at all.
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

# Mark the header as a public interface
target_include_directories(${PROJECT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/probare_core"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_BINARY_DIR}/src"
)

# ====================================================================
# Main library
# ====================================================================

set(MAIN_PROJECT_NAME "${PROJECT_NAME}_main")

add_library(
    ${MAIN_PROJECT_NAME}
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
)

target_link_libraries(${MAIN_PROJECT_NAME} PRIVATE ${PROJECT_NAME})

probare_setup_target_compiler_options(${MAIN_PROJECT_NAME})

# ====================================================================
# Unity
# ====================================================================

if(${PROJECT}_UNITY)
    set_target_properties(${PROJECT_NAME}
        PROPERTIES
        UNITY_BUILD ON
        CXX_SCAN_FOR_MODULES OFF
    )
endif()

# ====================================================================
# Pch
# ====================================================================

if(${PROJECT}_PCH)
    target_precompile_headers(${PROJECT_NAME}
        PRIVATE
        "<format>"
        "<chrono>"
        "<vector>"
        "<functional>"
        INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/probare"
    )
endif()

# ====================================================================
# Testing
# ====================================================================

if(${PROJECT}_TEST)
    enable_testing()

    set(TEST_PROJECT_NAME "${PROJECT_NAME}_test")
    create_probare_test(
        ${TEST_PROJECT_NAME}
        DIR "tests"
    )

    target_include_directories(${TEST_PROJECT_NAME}
        PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )


    set(DEMO_PROJECT_NAME "${PROJECT_NAME}_test_demo")
    create_probare_test(
        ${DEMO_PROJECT_NAME}
        DIR "projects/demo"
        MAIN
    )


    set(CUSTOM_FAILURE_DEMO_PROJECT_NAME "${PROJECT_NAME}_test_custom_failure")
    create_probare_test(
        ${CUSTOM_FAILURE_DEMO_PROJECT_NAME}
        DIR "projects/custom_failure"
        MAIN
    )
endif()

# ====================================================================
# Installing
# ====================================================================

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets

    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    TARGETS ${MAIN_PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets

    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT ${PROJECT_NAME}Targets
    FILE ${PROJECT_NAME}Targets.cmake
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

install(
    DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING
    PATTERN "probare"
    PATTERN "*.hpp"
    PATTERN "*.h"
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/probareppConfigVersion.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/probareppConfigVersion.cmake"
    @ONLY
)

install(
    FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/probareppConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/probareppConfigVersion.cmake"
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ProbareTest.cmake"
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ProbareCompilerOptions.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
