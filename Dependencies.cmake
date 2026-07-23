#
# Dependencies
#

include(FetchContent)

### GTest - as example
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