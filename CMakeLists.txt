cmake_minimum_required(VERSION 4.3.0)
project(dataseteditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql Xml)

qt_standard_project_setup()

set(VERSION_MAJOR 0)
set(VERSION_MINOR 3)
set(VERSION_RELEASE 20101202)

set(EXECUTABLE_OUTPUT_PATH
  ${CMAKE_CURRENT_BINARY_DIR}/bin
)

set(LIBRARY_OUTPUT_PATH
  ${CMAKE_CURRENT_BINARY_DIR}/bin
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

SET(FILES
  AUTHORS
  COPYING
  README.md
  ./src/resources/images/dataseteditor.svg
)

IF (UNIX AND NOT APPLE)
  INSTALL(FILES ${DESKTOP}
    DESTINATION /usr/share/applications
  )
  INSTALL(FILES ${FILES}
    DESTINATION /opt/dataseteditor
  )
ENDIF (UNIX AND NOT APPLE)

IF (APPLE)
  INSTALL(FILES ${FILES}
    DESTINATION ../../../
  )
ENDIF (APPLE)

IF (WIN32)
  INSTALL(FILES ${FILES}
    DESTINATION .
  )
  SET(WINQTFILES
    # This part should contain DLL files to be included in package e.g.:
    ${CMAKE_CURRENT_BINARY_DIR}/lib/libgcc_s_dw2-1.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/libstdc++-6.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/mingwm10.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/QtCore4.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/QtGui4.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/QtXml4.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/QtXmlPatterns4.dll
    ${CMAKE_CURRENT_BINARY_DIR}/lib/QtNetwork4.dll
  )
  INSTALL(FILES ${WINQTFILES}
    DESTINATION .
  )
ENDIF (WIN32)

# CPACK
INCLUDE(InstallRequiredSystemLibraries)
#SET(CPACK_RPM_USER_BINARY_SPECFILE ${CMAKE_CURRENT_BINARY_DIR}/dataseteditor.spec)
SET(CPACK_RESOURCE_FILE_LICENSE "COPYING")
SET(CPACK_RESOURCE_FILE_README "README.md")
SET(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Editor for xml dataset files")
SET(CPACK_PACKAGE_VENDOR "Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>")
SET(CPACK_PACKAGE_CONTACT "Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>")
SET(CPACK_PACKAGE_VERSION_MAJOR ${VERSION_MAJOR})
SET(CPACK_PACKAGE_VERSION_MINOR ${VERSION_MINOR})
SET(CPACK_PACKAGE_VERSION_PATCH ${VERSION_RELEASE})
IF (UNIX AND NOT APPLE)
  SET(CPACK_GENERATOR  "RPM")
  SET(CPACK_SYSTEM_NAME "i586")
  SET(CPACK_RPM_PACKAGE_RELEASE "1")
  SET(CPACK_RPM_PACKAGE_LICENSE "GPLv3")
  SET(CPACK_RPM_PACKAGE_DESCRIPTION "DataSetEditor is a graphical editor for XML based dataset files used by phpUnit and others.")
  SET(CPACK_RPM_CHANGELOG_FILE ${CMAKE_CURRENT_BINARY_DIR}/CHANGES)
  SET(CPACK_STRIP_FILES "/opt/dataseteditor/dataseteditor;/usr/lib/libxmldataset.so")
ENDIF (UNIX AND NOT APPLE)
IF (WIN32)
  SET(CPACK_GENERATOR  "NSIS")
  SET(CPACK_SYSTEM_NAME "win32")
  SET(CPACK_RESOURCE_FILE_LICENSE ${CMAKE_CURRENT_BINARY_DIR}/COPYING)
  SET(CPACK_RESOURCE_FILE_README ${CMAKE_CURRENT_BINARY_DIR}/README.md)
  SET(CPACK_NSIS_MODIFY_PATH ON)
  SET(CPACK_NSIS_PACKAGE_NAME "DataSetEditor")
  SET(CPACK_NSIS_DISPLAY_NAME "DataSetEditor")
  SET(CPACK_NSIS_CONTACT "${CPACK_PACKAGE_VENDOR}")
  SET(CPACK_PACKAGE_EXECUTABLES  ..\\\\dataseteditor;DataSetEditor)
  SET(CPACK_CREATE_DESKTOP_LINKS ..\\\\dataseteditor)
  SET(CPACK_PACKAGE_INSTALL_DIRECTORY dataseteditor)
ENDIF (WIN32)
IF (APPLE)
  SET(CPACK_GENERATOR  "Bundle")
  SET(CPACK_BUNDLE_NAME "dataseteditor")
  SET(CPACK_BUNDLE_PLIST ${CMAKE_CURRENT_BINARY_DIR}/Info.plist)
  SET(CPACK_BUNDLE_ICON ${CMAKE_CURRENT_BINARY_DIR}/src/resources/images/dataseteditor.icns)
ENDIF (APPLE)
INCLUDE(CPack)

#CTEST
ENABLE_TESTING()
ADD_TEST(UnitTests ${EXECUTABLE_OUTPUT_PATH}/app_tests -silent)
