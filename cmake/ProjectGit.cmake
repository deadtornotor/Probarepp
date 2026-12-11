# --- GIT REVISION LOGIC ---
# We try to get the short hash (7 characters).
# If the command fails (e.g., not a git repo), it defaults to "unknown".
execute_process(
    COMMAND git rev-parse --short=7 HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE PROJECT_GIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)

if(NOT PROJECT_GIT_HASH)
    set(PROJECT_GIT_HASH "unknown")
endif()

