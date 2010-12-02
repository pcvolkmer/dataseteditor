include(${QT_USE_FILE})

set(dataseteditor_SRCS
  ui/elementnamedialog.cpp
  ui/infodialog.cpp
  ui/mainwindow.cpp
  ui/xmlsyntaxhighlighter.cpp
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
  filevalidator.cpp
  filevalidatormessagehandler.cpp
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

qt4_wrap_ui(dataseteditor_UIS_H ${dataseteditor_UIS})
qt4_add_resources(dataseteditor_RCC_SRCS ${dataseteditor_RCCS})
qt4_add_resources(schema_RCC_SRCS ${schema_RCCS})
qt4_wrap_cpp(dataseteditor_SRCS ${dataseteditor_MOC_SRCS})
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
  ${QT_QTCORE_LIBRARY} 
  ${QT_QTGUI_LIBRARY}
  ${QT_QTSQL_LIBRARY}
  ${QT_QTXML_LIBRARY}
  ${QT_QTXMLPATTERNS_LIBRARY}
  xmldataset
)

target_link_libraries(xmldataset
  ${QT_QTCORE_LIBRARY} 
  ${QT_QTGUI_LIBRARY}
  ${QT_QTSQL_LIBRARY}
  ${QT_QTXML_LIBRARY}
  ${QT_QTXMLPATTERNS_LIBRARY}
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
