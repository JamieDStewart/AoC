cmake_minimum_required( VERSION 3.25 )

project( AdventOfCode LANGUAGES CXX )

set( CMAKE_CXX_STANDARD 20 )
set( CMAKE_CXX_STANDARD_REQUIRED ON )
set( CMAKE_CXX_EXTENSIONS OFF )
set( CMAKE_EXPORT_COMPILE_COMMANDS ON )

# Headers and compile settings every day file shares.
add_library( aoc_core INTERFACE )
target_include_directories( aoc_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/core/include" )
if( MSVC )
    target_compile_options( aoc_core INTERFACE /W4 /permissive- /utf-8 /Zc:__cplusplus )
else()
    target_compile_options( aoc_core INTERFACE -Wall -Wextra )
endif()

add_executable( aoc
    core/src/main.cpp
    core/src/memory.cpp
    core/src/registry.cpp
)
target_link_libraries( aoc PRIVATE aoc_core )
target_compile_definitions( aoc PRIVATE AOC_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/years" )
set_target_properties( aoc PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" )
set_property( DIRECTORY PROPERTY VS_STARTUP_PROJECT aoc )

# aoc_add_year( <year> [DIR <folder>] [SOURCES <files>...] [LIBRARIES <targets>...] )
#
# Builds every days/*.cpp in the year folder into the aoc executable. The days
# are an OBJECT library so every file is linked in: a day registers itself from
# a static object, and nothing else references it, so a static library would
# let the linker drop it.
function( aoc_add_year year )
    cmake_parse_arguments( ARG "" "DIR" "SOURCES;LIBRARIES" ${ARGN} )
    if( NOT ARG_DIR )
        set( ARG_DIR "${CMAKE_CURRENT_SOURCE_DIR}" )
    endif()

    file( GLOB day_sources CONFIGURE_DEPENDS "${ARG_DIR}/days/*.cpp" )
    if( NOT day_sources AND NOT ARG_SOURCES )
        return()
    endif()

    add_library( aoc_${year} OBJECT ${day_sources} ${ARG_SOURCES} )
    target_link_libraries( aoc_${year} PRIVATE aoc_core ${ARG_LIBRARIES} )
    target_link_libraries( aoc PRIVATE aoc_${year} )
    source_group( TREE "${ARG_DIR}" FILES ${day_sources} ${ARG_SOURCES} )
endfunction()

# Every years/<YYYY> folder is a year. One with its own CMakeLists.txt (for
# extra libraries) calls aoc_add_year itself; the rest are added here.
file( GLOB year_dirs LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/years/*" )
foreach( year_dir IN LISTS year_dirs )
    get_filename_component( year "${year_dir}" NAME )
    if( NOT IS_DIRECTORY "${year_dir}" OR NOT year MATCHES "^[0-9][0-9][0-9][0-9]$" )
        continue()
    endif()
    if( EXISTS "${year_dir}/CMakeLists.txt" )
        add_subdirectory( "${year_dir}" )
    else()
        aoc_add_year( ${year} DIR "${year_dir}" )
    endif()
endforeach()
