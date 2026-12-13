include_guard(GLOBAL)

if(DEFINED MAIN_PROJECT AND MAIN_PROJECT)
    message(STATUS "CMAKE_GENERATOR: ${CMAKE_GENERATOR}")
    message(STATUS "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
    message(STATUS "CMAKE_CXX_COMPILER_ID: ${CMAKE_CXX_COMPILER_ID}")
    message(STATUS "CMAKE_CXX_STANDARD: ${CMAKE_CXX_STANDARD}")
endif()

function(_setup_sanitizer TARGET)
    if(NOT DEFINED ${PROJECT}_SANITIZER OR NOT ${PROJECT}_SANITIZER)
        return()
    endif()

    if (MSVC)
        message(FATAL_ERROR "Sanatizer not supported under msvc")
    endif()

    target_link_options(${TARGET}
        PRIVATE
        -fsanitize=${${PROJECT}_SANITIZER}
    )
endfunction()

function(project_setup_target_compiler_options TARGET)

    set_target_properties(${TARGET}
        PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )

    if(MSVC)
        target_compile_options(
            ${TARGET}
            PRIVATE
            /W4
            /WX
            /MP
            /Zi
        )

        target_compile_options(
            ${TARGET}
            PRIVATE
            $<$<CONFIG:Debug>:/Od>
            $<$<CONFIG:Release>:/O2>
            $<$<CONFIG:RelWithDebInfo>:/O2>
            $<$<CONFIG:MinSizeRel>:/O1>
        )

        target_link_options(
          ${TARGET}
            PRIVATE
            $<$<CONFIG:Release>:/DEBUG>
            $<$<CONFIG:Release>:/OPT:REF>
            $<$<CONFIG:Release>:/OPT:ICF>
            $<$<CONFIG:MinSizeRel>:/DEBUG>
            $<$<CONFIG:MinSizeRel>:/OPT:REF>
            $<$<CONFIG:MinSizeRel>:/OPT:ICF>
        )
    else()
        target_compile_options(
            ${TARGET}
            PRIVATE
            -Wall
            -Wextra
            -pedantic
            -Werror
            -g
        )

        target_compile_options(
            ${TARGET}
            PRIVATE
            $<$<CONFIG:Debug>:-O0>
            $<$<CONFIG:Release>:-O3>
            $<$<CONFIG:RelWithDebInfo>:-O2>
            $<$<CONFIG:MinSizeRel>:-Os>
        )
    endif()

    target_compile_definitions(
        ${TARGET}
        PRIVATE
        $<$<CONFIG:Release>:NDEBUG>
        $<$<CONFIG:RelWithDebInfo>:NDEBUG>
        $<$<CONFIG:MinSizeRel>:NDEBUG>
        $<$<CONFIG:Debug>:DEBUG>
    )

    _setup_sanitizer(${TARGET})
endfunction()
