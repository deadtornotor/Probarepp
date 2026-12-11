include_guard(GLOBAL)

if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In source builds are not allowed\n"
        "Please use:\n"
        "cmake -B build"
    )
endif()

