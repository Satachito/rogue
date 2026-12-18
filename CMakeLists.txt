cmake_minimum_required(VERSION 3.16)
project(Rogue VERSION 5.4.4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# User options
# ---------------------------------------------------------------------------
set(ROGUE_PROGRAM_NAME "rogue"     CACHE STRING "Name of the installed executable")
set(ROGUE_SCOREFILE    "rogue.scr" CACHE STRING "Path of the score file")
set(ROGUE_LOCKFILE     "rogue.lck" CACHE STRING "Path of the score lock file")
set(ROGUE_NUMSCORES    10          CACHE STRING "Number of entries in the score file")
set(ROGUE_NUMNAME      "Ten"       CACHE STRING "NUMSCORES spelled out (\"Top Ten Rogueists\")")
option(ROGUE_ALLSCORES "Keep every score, not only one per user" ON)
option(ROGUE_WIZARD    "Build with wizard (debug) mode (defines MASTER)" OFF)
option(ROGUE_SANITIZE  "Build with AddressSanitizer and UBSan" OFF)
option(ROGUE_TESTING   "Test build: honour SEED and ROGUE_TEST_WIZARD environment variables" OFF)

# ---------------------------------------------------------------------------
# Curses
# ---------------------------------------------------------------------------
set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)

# ---------------------------------------------------------------------------
# Platform probes -> config.h
# ---------------------------------------------------------------------------
include(CheckIncludeFileCXX)
include(CheckSymbolExists)
include(CheckCXXSourceCompiles)

foreach(hdr unistd.h pwd.h termios.h fcntl.h limits.h
            sys/types.h sys/stat.h sys/utsname.h sys/ioctl.h arpa/inet.h)
    string(TOUPPER "HAVE_${hdr}" var)
    string(REGEX REPLACE "[/.]" "_" var "${var}")
    check_include_file_cxx(${hdr} ${var})
endforeach()

set(CMAKE_REQUIRED_INCLUDES ${CURSES_INCLUDE_DIRS})
set(CMAKE_REQUIRED_LIBRARIES ${CURSES_LIBRARIES})
check_include_file_cxx(curses.h HAVE_CURSES_H)
check_include_file_cxx(term.h HAVE_TERM_H)
check_include_file_cxx(ncurses/term.h HAVE_NCURSES_TERM_H)
check_symbol_exists(ESCDELAY curses.h HAVE_ESCDELAY)
check_symbol_exists(erasechar curses.h HAVE_ERASECHAR)
check_symbol_exists(killchar curses.h HAVE_KILLCHAR)
unset(CMAKE_REQUIRED_LIBRARIES)
unset(CMAKE_REQUIRED_INCLUDES)

set(CMAKE_REQUIRED_DEFINITIONS -D_DEFAULT_SOURCE -D_GNU_SOURCE)
foreach(fn alarm fork getuid getgid setuid setgid setreuid setregid
           setresuid setresgid getpwuid getpass getloadavg)
    string(TOUPPER "HAVE_${fn}" var)
    check_symbol_exists(${fn} "unistd.h;pwd.h;stdlib.h" ${var})
endforeach()
unset(CMAKE_REQUIRED_DEFINITIONS)
set(HAVE_WORKING_FORK ${HAVE_FORK})

set(SCOREFILE "${ROGUE_SCOREFILE}")
set(LOCKFILE  "${ROGUE_LOCKFILE}")
set(NUMSCORES ${ROGUE_NUMSCORES})
set(NUMNAME   "${ROGUE_NUMNAME}")
set(ALLSCORES ${ROGUE_ALLSCORES})
set(MASTER    ${ROGUE_WIZARD})
set(PACKAGE_VERSION "${PROJECT_VERSION}")
configure_file(src/config.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config.h)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
file(GLOB ROGUE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

function(rogue_setup_target tgt)
    target_include_directories(${tgt} PRIVATE ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/src ${CURSES_INCLUDE_DIRS})
    target_compile_definitions(${tgt} PRIVATE HAVE_CONFIG_H _DEFAULT_SOURCE _GNU_SOURCE)
    target_link_libraries(${tgt} PRIVATE ${CURSES_LIBRARIES})
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${tgt} PRIVATE -Wall -Wextra -Wno-unused-parameter
                                              -Wno-missing-field-initializers)
    endif()
    if(ROGUE_TESTING)
        target_compile_definitions(${tgt} PRIVATE ROGUE_TESTING)
    endif()
    if(ROGUE_SANITIZE)
        target_compile_options(${tgt} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(${tgt} PRIVATE -fsanitize=address,undefined)
    endif()
endfunction()

add_executable(rogue ${ROGUE_SOURCES})
set_target_properties(rogue PROPERTIES OUTPUT_NAME "${ROGUE_PROGRAM_NAME}")
rogue_setup_target(rogue)

# ---------------------------------------------------------------------------
# Regression tests:  cmake --build build && ctest --test-dir build
# ---------------------------------------------------------------------------
option(ROGUE_BUILD_TESTS "Build the regression tests" ON)
if(ROGUE_BUILD_TESTS)
    enable_testing()
    add_executable(rogue_tests tests/unit_tests.cpp ${ROGUE_SOURCES})
    target_compile_definitions(rogue_tests PRIVATE ROGUE_NO_MAIN)
    rogue_setup_target(rogue_tests)
    add_test(NAME rogue_tests COMMAND rogue_tests)
endif()

# ---------------------------------------------------------------------------
# Documentation (substitute program name and score file)
# ---------------------------------------------------------------------------
set(PROGRAM   "${ROGUE_PROGRAM_NAME}")
foreach(doc rogue.6 rogue.me rogue.html rogue.doc rogue.cat)
    configure_file(doc/${doc}.in ${CMAKE_CURRENT_BINARY_DIR}/doc/${doc} @ONLY)
endforeach()

include(GNUInstallDirs)
install(TARGETS rogue RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/doc/rogue.6 DESTINATION ${CMAKE_INSTALL_MANDIR}/man6)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/doc/rogue.doc ${CMAKE_CURRENT_BINARY_DIR}/doc/rogue.html
              ${CMAKE_CURRENT_BINARY_DIR}/doc/rogue.cat ${CMAKE_CURRENT_BINARY_DIR}/doc/rogue.me
              LICENSE.TXT
        DESTINATION ${CMAKE_INSTALL_DOCDIR})
