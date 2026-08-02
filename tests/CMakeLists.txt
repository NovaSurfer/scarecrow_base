set(SC_BASE_TEST_SOURCES
        unit.cpp
        non_pod_struct.h
        vec_test.cpp
        hashmap_test.cpp
        arr_test.cpp
        queue_test.cpp
        unique_test.cpp
        shared_test.cpp
        event_queue_tests.cpp
        arena_alloc_test.cpp
        ecs_tests.cpp
        bitset_test.cpp
        sparse_set_tests.cpp
        typetraits_tests.cpp
        tuple_test.cpp
)

add_executable(sc_base_test ${SC_BASE_TEST_SOURCES})

#if (MSVC)
#    set(MSVC_COMPILE_OPTIONS "/Wall")
#    set(MSVC_COMPILE_DEBUG_OPTIONS ${MSVC_COMPILE_OPTIONS} "/ZI" "/Od")
#    set(MSVC_COMPILE_RELEASE_OPTIONS ${MSVC_COMPILE_OPTIONS} "/O2")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:DEBUG>:${MSVC_COMPILE_DEBUG_OPTIONS}>")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:RELEASE>:${MSVC_COMPILE_RELEASE_OPTIONS}>")
#    set_source_files_properties(TEST_SOURCES PROPERTIES COMPILE_FLAGS ${MSVC_COMPILE_OPTIONS})
#else ()
#    set(UNIX_COMPILE_OPTIONS "-Wall;-Wextra;-Wshadow;-Wnon-virtual-dtor;-pedantic;-Wpadded;-Winvalid-pch;-faligned-new;-O3;-g")
#    set(UNIX_COMPILE_OPTIONS_DEBUG "-O0;-Wall;-g;-fsanitize=address")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:RELEASE>:${UNIX_COMPILE_OPTIONS}>")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:DEBUG>:${UNIX_COMPILE_OPTIONS_DEBUG}>")
    # Setting COMPILE_OPTIONS specifically for TEST_SOURCES to check for warnings library's code and test cases only
    #    set_source_files_properties(${TEST_SOURCES} PROPERTIES COMPILE_FLAGS ${UNIX_COMPILE_OPTIONS})
#    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
#      target_link_options(${PROJECT_NAME} PRIVATE -g -fsanitize=address)
#    endif()
#endif ()

include(doctest.cmake)
target_include_directories(sc_base_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${doctest_SOURCE_DIR})

target_link_libraries(sc_base_test
    PRIVATE
        sc::base
)

sc_base_set_warnings(sc_base_test)
sc_base_enable_asan(sc_base_test LINK)

add_test(
    NAME sc_base.tests
    COMMAND sc_base_tests
)