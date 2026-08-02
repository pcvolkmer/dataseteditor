set(dataseteditor_SRCS
  ui/elementnamedialog.cpp
  ui/infodialog.cpp
  ui/mainwindow.cpp
  ui/databaseconnectdialog.cpp
  main.cpp
)

set(dataseteditor_LIBSRCS
  dataset.cpp 
  datatable.cpp 
  abstractxmlreader.cpp
  abstractxmlwriter.cpp
  flatxmlreader.cpp 
  flatxmlwriter.cpp
  xmlreader.cpp 
  xmlwriter.cpp
  sqlconnector.cpp
)

set(dataseteditor_MOC_SRCS
  ui/elementnamedialog.h
  ui/infodialog.h
  ui/mainwindow.h
  ui/xmlsyntaxhighlighter.h
  ui/databaseconnectdialog.h
)

set(dataseteditor_UIS 
  ui/elementNameDialog.ui
  ui/infoDialog.ui
  ui/mainWindow.ui
  ui/databaseConnectDialog.ui
)

SET(dataseteditor_RCCS 
  resources/resources.qrc
)

SET(schema_RCCS
  resources/schema.qrc
)

qt_add_resources(dataseteditor_RCC_SRCS ${dataseteditor_RCCS})

include_directories(${CMAKE_CURRENT_BINARY_DIR})

IF( WIN32 AND MINGW )
  ADD_CUSTOM_COMMAND( OUTPUT dataseteditoricon.rc.obj
    COMMAND windres.exe -I${CMAKE_CURRENT_SOURCE_DIR} -i${CMAKE_CURRENT_SOURCE_DIR}/resources/dataseteditoricon.rc 
	-o dataseteditoricon.rc.obj
  )
  SET(dataseteditor_SRCS ${dataseteditor_SRCS} ${CMAKE_CURRENT_BINARY_DIR}/dataseteditoricon.rc.obj)
ENDIF( WIN32 AND MINGW )
IF( WIN32 AND NOT MINGW )
  SET(dataseteditor_SRCS ${dataseteditor_SRCS} dataseteditoricon.rc)
ENDIF( WIN32 AND NOT MINGW )

add_executable(dataseteditor MACOSX_BUNDLE WIN32
  ${dataseteditor_SRCS} 
  ${dataseteditor_UIS_H}
  ${dataseteditor_RCC_SRCS}
)

add_library(xmldataset STATIC
  ${dataseteditor_LIBSRCS}
  ${schema_RCC_SRCS}
)

target_link_libraries(dataseteditor
  Qt6::Core
  Qt6::Widgets
  Qt6::Xml
  Qt6::Sql
  xmldataset
)

target_link_libraries(xmldataset
  Qt6::Core
  Qt6::Widgets
  Qt6::Xml
  Qt6::Sql
)

IF(APPLE)
  SET (CMAKE_CXX_FLAGS "-mmacosx-version-min=10.5") 
  INSTALL(CODE
    "SET(BUNDLE
      \"\${CMAKE_INSTALL_PREFIX}/../..\"
    )"
  )
  INSTALL(CODE "EXECUTE_PROCESS(COMMAND macdeployqt ./bin/dataseteditor.app)")
  INSTALL(TARGETS dataseteditor BUNDLE DESTINATION ../../../)
ENDIF(APPLE)

IF (UNIX AND NOT APPLE)
  INSTALL(TARGETS dataseteditor
    RUNTIME DESTINATION /opt/dataseteditor
  )
ENDIF (UNIX AND NOT APPLE)

IF (WIN32)
  INSTALL(TARGETS dataseteditor
    RUNTIME DESTINATION .
  )
ENDIF (WIN32)
