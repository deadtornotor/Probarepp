include_guard(GLOBAL)

option(${PROJECT}_TEST         "Enable tests" ON)
option(${PROJECT}_PCH          "Enable pch" ON)
option(${PROJECT}_SANITIZER    "Enable and set sanitizer" OFF)
option(${PROJECT}_UNITY        "Enable unity builds" OFF)
option(${PROJECT}_TIME_TRACE        "Enable clang time trace benchmark" OFF)

# only with clang
option(${PROJECT}_TIDY         "Enable clang tidy checks" ON)


