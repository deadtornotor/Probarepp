# find_package(probarepp) entry point: loads the exported targets and the
# add_probare_test / create_probare_test helpers.
include("${CMAKE_CURRENT_LIST_DIR}/probareppTargets.cmake")

# ProbareTest.cmake includes CompilerOptions.cmake by name.
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")
include(ProbareTest)
list(POP_BACK CMAKE_MODULE_PATH)