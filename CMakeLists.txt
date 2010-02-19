project(dataseteditor)
cmake_minimum_required(VERSION 2.6)
find_package(Qt4 REQUIRED)

set(VERSION_MAJOR 0)
set(VERSION_MINOR 1)
set(VERSION_RELEASE 20100219)

CONFIGURE_FILE( version.h.cmake src/version.h )

include_directories(${QT_INCLUDES})

add_subdirectory(src)

if(TESTS)
  message ("Build of tests is enabled")
  add_subdirectory(tests)
else(TESTS)
  message ("To enable build of tests use param '-DTESTS=ON'")
endif(TESTS)
