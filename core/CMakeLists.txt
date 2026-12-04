# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2016-2026 Johns Hopkins University

cmake_minimum_required(VERSION 3.10)
project (sawHaplyServiceCore VERSION 1.0.0)

find_package (cisst 1.5 REQUIRED)
cisst_cpack_settings (
  VENDOR "JHU"
  MAINTAINER "anton.deguet@jhu.edu")

add_subdirectory (components)

set (sawHaplyService_DIR "${sawHaplyServiceCore_BINARY_DIR}/components")
add_subdirectory (examples)

include (CPack)
cpack_add_component (sawHaplyService)
cpack_add_component (sawHaplyService-dev
                     DEPENDS sawHaplyService)
cpack_add_component (sawHaplyService-Qt
                     DEPENDS sawHaplyService)
cpack_add_component (sawHaplyService-Examples
                     DEPENDS sawHaplyService sawHaplyService-Qt)
