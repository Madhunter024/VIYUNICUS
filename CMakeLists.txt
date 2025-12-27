cmake_minimum_required(VERSION 3.10)
project(VIYUNICUS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

add_executable(viyunicus src/main.cpp src/Grid.cpp src/LBM.cpp src/PointCloud.cpp src/Voxelizer.cpp src/VTKExporter.cpp src/Config.cpp)
