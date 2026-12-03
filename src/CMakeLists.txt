#
#   SOURCE
#

### Core
file(GLOB_RECURSE SOURCES_CORE CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/core/*.cpp")

if(SOURCES_CORE)
    add_library(Core OBJECT)
    target_include_directories(Core PUBLIC "${CMAKE_SOURCE_DIR}/include")
    target_include_directories(Core PUBLIC "${CMAKE_SOURCE_DIR}/src")

    target_sources(Core PRIVATE ${SOURCES_CORE})
    
    target_link_libraries(Core PRIVATE webpdecoder)
    #...
endif()

## Match VS filters to directory structure on disk
source_group(TREE "${CMAKE_SOURCE_DIR}/src/core" FILES ${SOURCES_CORE})
###

### App
set(TARGET_NAME "imgexc")
file(GLOB_RECURSE SOURCES_APP CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/app/*.cpp")

add_executable(${TARGET_NAME})
target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include")
target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/src")

target_sources(${TARGET_NAME} PRIVATE ${SOURCES_APP})
if(TARGET Core)
    target_link_libraries(${TARGET_NAME} PRIVATE Core)
endif()
target_link_libraries(${TARGET_NAME} PRIVATE indicators)

## Match VS filters to directory structure on disk
source_group(TREE "${CMAKE_SOURCE_DIR}/src/app" FILES ${SOURCES_APP})

## Copies resources/_export folder's content
#add_custom_command(
#    TARGET ${TARGET_NAME} POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory
#        "${CMAKE_SOURCE_DIR}/resources/_export"
#        "$<TARGET_FILE_DIR:${TARGET_NAME}>"
#    COMMENT "Copying resources to build directory after build..."
#)
###