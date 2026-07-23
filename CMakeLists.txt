cmake_minimum_required (VERSION 4.2)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
enable_testing()

## Projest settings
project (
  "imgexc"
  VERSION 0.0.2
  DESCRIPTION "Console utility for batch changing the extension (and/or format) of image files"
  #HOMEPAGE_URL "https://PLACEHOLDER.com"
  LANGUAGES CXX
  )

## Dependencies
include(Dependencies.cmake)

## Folders
add_subdirectory("src")
add_subdirectory("tests")