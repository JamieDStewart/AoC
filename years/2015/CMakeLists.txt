# Day 4 needs MD5. hashlib++ is third-party code, so it builds on its own
# without the project's warning level.
add_library( hashlibpp STATIC
    lib/hashlibpp/hl_md5.cpp
    lib/hashlibpp/hl_md5wrapper.cpp
)
target_include_directories( hashlibpp SYSTEM PUBLIC lib/hashlibpp )
if( MSVC )
    target_compile_options( hashlibpp PRIVATE /W0 )
endif()

aoc_add_year( 2015 LIBRARIES hashlibpp )
