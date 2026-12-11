include_guard(GLOBAL)

option(${PROJECT}_TEST         "Enable tests" ON)
option(${PROJECT}_PCH          "Enable tests" ON)
option(${PROJECT}_SANITIZER    "Enable and set sanitizer" OFF)
option(${PROJECT}_UNITY        "Enable unity builds" OFF)

# only with clang
option(${PROJECT}_TIDY         "Enable clang tidy checks" ON)


