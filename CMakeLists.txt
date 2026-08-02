cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

project(
    sc_base
    VERSION 0.1.0
    DESCRIPTION "Scarecrow base structures, allocators and utilities"
)

option(SC_BASE_BUILD_TESTS
    "Build sc_base tests"
    ${PROJECT_IS_TOP_LEVEL}
)

option(SC_BASE_WARN_AS_ERROR
    "Treat sc_base compiler warnings as errors"
    OFF
)

option(SC_BASE_ENABLE_ASAN
    "Enable AddressSanitizer for sc_base tests"
    OFF
)

if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/")

set(SC_BASE_SOURCES
        memory.cpp
        heap_alloc.cpp
        murmur.cpp
        hash.cpp
        mutex.cpp
        #thread.cpp TODO: implement
        logout.cpp
        arena_alloc.cpp
        bitset64.cpp
        ecs/ecs.cpp
        ecs/entity_manager.cpp
)

set(SC_BASE_HEADERS
        compiler.h
        memory.h
        allocator.h
        heap_alloc.h
        arr.h
        vec.h
        queue.h
        murmur.h
        hash.h
        hashmap.h
        atomic_utils.h
        futex.h
        mutex.h
        typeutils.h
        tuple.h
        smart_ptr.h
        unique.h #TODO: add unit tests
        shared.h #TODO: implement, add unit tests
        event_queue.h
        event_queue.inl
        sc_types.h
        dbg_asserts.h
        logout.h
        arena_alloc.h
        algo.h
        bitset64.h
        sparse_set.h
        ecs/ecs.h
        ecs/entity.h
        ecs/component.h
        ecs/view.h
        ecs/entity_manager.h
        #thread.h TODO: implement
)

#set_source_files_properties(foo.cpp PROPERTIES COMPILE_FLAGS "-Wall" "-Werror" "-Wextra" "-Wshadow" "-Wnon-virtual-dtor" "-pedantic" "-Wpadded")
add_library(${PROJECT_NAME} ${SC_BASE_SOURCES} ${SC_BASE_HEADERS})
add_library(sc::base ALIAS ${PROJECT_NAME})

target_compile_features(${PROJECT_NAME} PUBLIC
    cxx_std_17
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

target_sources(sc_base
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES ${SC_BASE_HEADERS}
)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
    SC_ALLOC_WITH_HEADER
)

function(sc_base_set_warnings target_name)
     if (MSVC)
         target_compile_options(${target_name} PRIVATE /W4)
         if(SC_BASE_WARN_AS_ERROR)
             target_compile_options(${target_name} PRIVATE /WX)
         endif()
     else()
         target_compile_options(${target_name} PRIVATE
             -Wall
             -Wextra
             -Wshadow
             -Wnon-virtual-dtor
             -pedantic
             -Wpadded
             -Winvalid-pch
             -faligned-new
         )
         if(SC_BASE_WARN_AS_ERROR)
             target_compile_options(${target_name} PRIVATE -Werror)
         endif()
     endif()
endfunction()

function(sc_base_enable_asan target_name)
    if(NOT SC_BASE_ENABLE_ASAN)
        return()
    endif()

    if(MSVC)
        target_compile_options(${target_name}
            PRIVATE
                /fsanitize=address
                /Zi
        )

        if(ARGV1 STREQUAL "LINK")
            target_link_options(${target_name}
                PRIVATE
                    /INCREMENTAL:NO
            )
        endif()

    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang") # FIXME: not sure about AppleClang
        target_compile_options(${target_name}
            PRIVATE
                -fsanitize=address
                -fno-omit-frame-pointer
        )

        if(ARGV1 STREQUAL "LINK")
            target_link_options(${target_name}
                PRIVATE
                    -fsanitize=address
            )
        endif()
    endif()
endfunction()

sc_base_set_warnings(${PROJECT_NAME})
sc_base_enable_asan(${PROJECT_NAME})

if(SC_BASE_BUILD_TESTS)
    include(CTest)

    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()

include(GNUInstallDirs)

install(
    TARGETS sc_base
    EXPORT sc_baseTargets

    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}

    FILE_SET public_headers
)


#if (MSVC)
#    set(MSVC_COMPILE_OPTIONS "/Wall")
#    set(MSVC_COMPILE_DEBUG_OPTIONS ${MSVC_COMPILE_OPTIONS} "/ZI" "/Od")
#    set(MSVC_COMPILE_RELEASE_OPTIONS ${MSVC_COMPILE_OPTIONS} "/O2")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:DEBUG>:${MSVC_COMPILE_DEBUG_OPTIONS}>")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:RELEASE>:${MSVC_COMPILE_RELEASE_OPTIONS}>")
#else ()
#    set(UNIX_COMPILE_OPTIONS "-Wall" "-Werror" "-Wextra" "-Wshadow" "-Wnon-virtual-dtor" "-pedantic" "-Wpadded" "-Winvalid-pch" "-faligned-new")
#    set(UNIX_COMPILE_OPTIONS_DEBUG "${UNIX_COMPILE_OPTIONS};-O0")
#    set(UNIX_COMPILE_OPTIONS_RELEASE "${UNIX_COMPILE_OPTIONS};-O3")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:DEBUG>:${UNIX_COMPILE_OPTIONS_DEBUG}>")
#    target_compile_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:RELEASE>:${UNIX_COMPILE_OPTIONS_RELEASE}>")
#endif ()

#target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR})


#add_subdirectory(tests)
