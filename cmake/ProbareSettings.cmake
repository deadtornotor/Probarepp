include_guard(GLOBAL)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if (${PROJECT}_UNITY)
    set(CMAKE_UNITY_BUILD ON)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(DEFINED ${PROJECT}_TIDY AND ${PROJECT}_TIDY)
        set(CMAKE_CXX_CLANG_TIDY "clang-tidy;-p=${CMAKE_BINARY_DIR}")
    endif()
else()
    if(DEFINED ${PROJECT}_TIDY AND ${PROJECT}_TIDY)
        message(STATUS "Clang tidy only supported with clang")
    endif()
endif()

set(${PROJECT}_DIST_DIR "${CMAKE_BINARY_DIR}/dist")

if(${PROJECT}_TIME_TRACE)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # -Wno-unused-command-line-argument: clang-tidy receives -ftime-trace but ignores it
        add_compile_options(
            -ftime-trace=trace.json
            -ftime-trace-granularity=1
            -Wno-unused-command-line-argument
        )
    else()
        message(FATAL_ERROR "ftime-trace only supported with clang")
    endif()
endif()
