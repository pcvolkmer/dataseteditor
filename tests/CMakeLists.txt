include(${QT_USE_FILE})

set(test_SRCS
 #../src/dataset.cpp 
 #../src/datatable.cpp
 #../src/xmlreader.cpp 
 #../src/xmlwriter.cpp 
 #../src/flatxmlreader.cpp 
 #../src/flatxmlwriter.cpp 
 datasettest.cpp 
 datatabletest.cpp 
 flatxmlreadertest.cpp 
 flatxmlwritertest.cpp 
 xmlreadertest.cpp 
 xmlwritertest.cpp
 filevalidatortest.cpp
 main.cpp
)

set(test_MOC_SRCS
 datasettest.h
 datatabletest.h
 xmlreadertest.h
 xmlwritertest.h
 flatxmlreadertest.h
 flatxmlwritertest.h
 filevalidatortest.h
)

qt4_wrap_cpp(test_SRCS ${test_MOC_SRCS})
include_directories(${CMAKE_CURRENT_BINARY_DIR})

add_executable(app_tests ${test_SRCS})

target_link_libraries(app_tests
  ${QT_QTCORE_LIBRARY} 
  ${QT_QTGUI_LIBRARY} 
  ${QT_QTTEST_LIBRARY} 
  #${QT_QTXML_LIBRARY}
  xmldataset
)

#ENABLE_TESTING()
#ADD_TEST(app_tests ${EXECUTABLE_OUTPUT_PATH}/app_tests)