project(dataseteditor)
cmake_minimum_required(VERSION 2.8)
find_package(Qt4 REQUIRED)

set(VERSION_MAJOR 0)
set(VERSION_MINOR 1)
set(VERSION_RELEASE 20101031)

set(EXECUTABLE_OUTPUT_PATH
  ${CMAKE_CURRENT_BINARY_DIR}/bin
)

set(LIBRARY_OUTPUT_PATH
  ${CMAKE_CURRENT_BINARY_DIR}/lib
)

CONFIGURE_FILE( version.h.cmake src/version.h )
CONFIGURE_FILE( Doxyfile.cmake Doxyfile )

include_directories(${QT_INCLUDES})

add_subdirectory(src)

if(TESTS)
  message ("Build of tests is enabled")
  add_subdirectory(tests)
else(TESTS)
  message ("To enable build of tests use param '-DTESTS=ON'")
endif(TESTS)

SET(DESKTOP
  dataseteditor.desktop
)

INSTALL(FILES ${DESKTOP}
  DESTINATION /usr/share/applications
)

SET(FILES
  AUTHORS
  COPYING
  README
)

INSTALL(FILES ${FILES}
  DESTINATION /opt/dataseteditor
)

# CPACK
INCLUDE(InstallRequiredSystemLibraries)
#SET(CPACK_RPM_USER_BINARY_SPECFILE ${CMAKE_CURRENT_BINARY_DIR}/dataseteditor.spec)
SET(CPACK_SET_DESTDIR ON)
SET(CPACK_RESOURCE_FILE_LICENSE "COPYING")
SET(CPACK_RESOURCE_FILE_README "README")
SET(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Editor for xml dataset files")
SET(CPACK_PACKAGE_VENDOR "Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>")
SET(CPACK_PACKAGE_CONTACT "Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>")
SET(CPACK_RPM_PACKAGE_RELEASE "1")
SET(CPACK_SYSTEM_NAME "opensuse_11.3")
SET(CPACK_PACKAGE_VERSION_MAJOR ${VERSION_MAJOR})
SET(CPACK_PACKAGE_VERSION_MINOR ${VERSION_MINOR})
SET(CPACK_PACKAGE_VERSION_PATCH ${VERSION_RELEASE})
SET(CPACK_GENERATOR  "RPM")
SET(CPACK_RPM_PACKAGE_LICENSE "GPLv3")
SET(CPACK_RPM_PACKAGE_DESCRIPTION "DataSetEditor is a graphical editor for XML based dataset files used by phpUnit and others.")
SET(CPACK_STRIP_FILES "/opt/dataseteditor/dataseteditor;/usr/lib/libxmldataset.so")
INCLUDE(CPack)