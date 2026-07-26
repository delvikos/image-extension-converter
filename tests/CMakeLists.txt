#
#   TESTS
#

option(${PROJECT_NAME}_build_tests "Вefines whether to build tests." TRUE)

if(${PROJECT_NAME}_build_tests)

    file(GLOB_RECURSE SOURCES_TESTS CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/tests/*.cpp")

    if(SOURCES_TESTS)
        add_executable(${PROJECT_NAME}_tests ${SOURCES_TESTS})
        target_include_directories(${PROJECT_NAME}_tests PRIVATE "${CMAKE_SOURCE_DIR}/include")
        target_include_directories(${PROJECT_NAME}_tests PRIVATE "${CMAKE_SOURCE_DIR}/src")
        source_group(TREE "${CMAKE_SOURCE_DIR}/tests" FILES ${SOURCES_TESTS})
        if(TARGET Core)
            target_link_libraries(${PROJECT_NAME}_tests PRIVATE Core)
        endif()

        ### Linking libs for testing
        ## GoogleTests
        include(GoogleTest)
        target_link_libraries(${PROJECT_NAME}_tests PRIVATE gtest_main)
        gtest_discover_tests(${PROJECT_NAME}_tests)
        ##
        ###

    endif()
endif()