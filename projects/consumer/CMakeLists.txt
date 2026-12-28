cmake_minimum_required(VERSION 3.20)
project(probarepp_consumer CXX)

# Standalone consumer of the installed probarepp package. scripts/test.sh
# builds it against a temp install. PROBAREPP_REQ_VERSION is optional:
# test.sh passes the installed version to exercise versioned find_package.
list(LENGTH CMAKE_MODULE_PATH _probare_module_path_len)

find_package(probarepp ${PROBAREPP_REQ_VERSION} REQUIRED)

# probareppConfig.cmake must not leak its directory into the caller's scope.
list(LENGTH CMAKE_MODULE_PATH _probare_module_path_len_after)
if(NOT _probare_module_path_len EQUAL _probare_module_path_len_after)
    message(FATAL_ERROR "probarepp config polluted CMAKE_MODULE_PATH")
endif()

create_probare_test(consumer_tests DIR tests MAIN)
