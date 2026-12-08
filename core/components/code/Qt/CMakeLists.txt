# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2014-2026 Johns Hopkins University

set (REQUIRED_CISST_LIBRARIES
     cisstCommon
     cisstVector
     cisstVectorQt
     cisstOSAbstraction
     cisstMultiTask
     cisstMultiTaskQt
     cisstParameterTypes
     cisstParameterTypesQt
)

# cisst
find_package (cisst 1.5 REQUIRED COMPONENTS ${REQUIRED_CISST_LIBRARIES})

# for Qt generated header files
include_directories (${CMAKE_CURRENT_BINARY_DIR})
set (CMAKE_AUTOMOC ON)

add_library (sawHaplyServiceQt
             ${sawHaplyService_HEADER_DIR}/mtsHaplyQtWidget.h
             mtsHaplyQtWidget.cpp)
set_target_properties (sawHaplyServiceQt PROPERTIES
                       VERSION ${sawHaplyService_VERSION}
                       FOLDER "sawHaplyService")
target_link_libraries (sawHaplyServiceQt PUBLIC
                       ${cisst_LIBRARIES}
                       ${sawHaplyService_LIBRARIES})

install (TARGETS sawHaplyServiceQt COMPONENT sawHaplyService-Qt
         RUNTIME DESTINATION bin
         LIBRARY DESTINATION lib
         ARCHIVE DESTINATION lib)
