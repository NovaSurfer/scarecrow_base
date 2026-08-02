
include(FetchContent)

set(DOCTEST_NO_INSTALL ON CACHE BOOL
    "Disable doctest installation"
    FORCE
)

set(DOCTEST_WITH_TESTS OFF CACHE BOOL
    "Disable doctest own tests"
    FORCE
)

FetchContent_Declare(doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG dev)
FetchContent_MakeAvailable(doctest)

if(NOT doctest_SOURCE_DIR)
    message(FATAL_ERROR "No doctest was found, check FetchContent declaration")
else()
    message("Doctest sources location: ${doctest_SOURCE_DIR}")
endif()

