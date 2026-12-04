# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)
project (haply_config VERSION 1.0.0)

# ROS 1
find_package (catkin QUIET)
if (catkin_FOUND)
  catkin_package ()
else (catkin_FOUND)

  # ROS 2
  find_package (ament_cmake QUIET)
  if (ament_cmake_FOUND)
    install (FILES
      sawHaplyService-JHU-Imerse-0699-069E.json
      sawHaplyService-JHU-Imerse-0699.json
      sawHaplyService-JHU-Imerse.json
      system-MTMR-Haply-PSM1_KIN_SIMULATED-Teleop.json
      DESTINATION share/${PROJECT_NAME})
    install (DIRECTORY dvrk_simulation
      DESTINATION share/${PROJECT_NAME})
    install (DIRECTORY launch
      DESTINATION share/${PROJECT_NAME})

    ament_package ()
  endif (ament_cmake_FOUND)

endif (catkin_FOUND)
