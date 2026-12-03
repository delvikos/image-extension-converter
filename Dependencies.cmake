#
# Dependencies
#

include(FetchContent)

### GTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        52eb8108c5bdec04579160ae17225d66034bd723 #v1.17.0
    FIND_PACKAGE_ARGS NAMES GTest
)
FetchContent_MakeAvailable(googletest)

## IDE virtual folders
set_target_properties(gtest PROPERTIES FOLDER "Dependencies/GoogleTest")
set_target_properties(gtest_main PROPERTIES FOLDER "Dependencies/GoogleTest")
set_target_properties(gmock PROPERTIES FOLDER "Dependencies/GoogleTest")
set_target_properties(gmock_main PROPERTIES FOLDER "Dependencies/GoogleTest")
###

### Indicators
FetchContent_Declare(
  indicators
  GIT_REPOSITORY https://github.com/p-ranav/indicators.git
  GIT_TAG        26d39ad8fb438f5f50fb16427f554045d8431030
  FIND_PACKAGE_ARGS NAMES indicators
)
FetchContent_MakeAvailable(indicators)

## IDE virtual folders
set_target_properties(indicators PROPERTIES FOLDER "Dependencies/Indicators")
###

### libwebp
set(WEBP_BUILD_ANIM_UTILS OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_CWEBP      OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_DWEBP      OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_GIF2WEBP   OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_IMG2WEBP   OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_VWEBP      OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_WEBPINFO   OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_LIBWEBPMUX OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_WEBPMUX    OFF CACHE BOOL "" FORCE)
set(WEBP_BUILD_EXTRAS     OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  libwebp
  GIT_REPOSITORY https://github.com/webmproject/libwebp.git
  GIT_TAG        v1.6.0
)
FetchContent_MakeAvailable(libwebp)
foreach(_webp_target webpdecoder webp sharpyuv libwebpmux webpdemux webpdspdecode webpdecode webputilsdecode)
    if(TARGET ${_webp_target})
        set_target_properties(${_webp_target} PROPERTIES
            FOLDER "Dependencies/libwebp"
            ARCHIVE_OUTPUT_DIRECTORY "${libwebp_BINARY_DIR}/lib"
            ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${libwebp_BINARY_DIR}/lib/Debug"
            ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${libwebp_BINARY_DIR}/lib/Release"
            ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${libwebp_BINARY_DIR}/lib/RelWithDebInfo"
            ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${libwebp_BINARY_DIR}/lib/MinSizeRel"
        )
    endif()
endforeach()

## IDE virtual folders
set_target_properties(webpdecoder PROPERTIES FOLDER "Dependencies/libwebp")
set_target_properties(webpdspdecode PROPERTIES FOLDER "Dependencies/libwebp")
set_target_properties(webpdecode PROPERTIES FOLDER "Dependencies/libwebp")
set_target_properties(webputilsdecode PROPERTIES FOLDER "Dependencies/libwebp")
###