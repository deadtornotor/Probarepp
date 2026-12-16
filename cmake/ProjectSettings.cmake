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

#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ftime-trace=trace.json")

