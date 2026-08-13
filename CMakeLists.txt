cmake_minimum_required(VERSION 3.5)
project(MouseTracker VERSION 1.0 LANGUAGES CXX)

# 设置 C++ 标准 (Qt5 需要至少 C++11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# # 定义第三方库的根路径（请根据你的实际情况修改路径）
# ruckig第三方库
set(RUCKIG_LIB_ROOT "D:/ruckig-master/ruckiglib")
# vrep远程api库
set(VREP_LIB_ROOT "C:/Program Files/CoppeliaRobotics/CoppeliaSimEdu/programming")

# # 自动推导头文件和库文件路径
set(RUCKIG_LIB_INCLUDE_DIR "${RUCKIG_LIB_ROOT}/include")
set(RUCKIG_LIB_FILE "${RUCKIG_LIB_ROOT}/lib/libruckig.dll.a")

set(VREP_LIB_INCLUDE_DIR "${VREP_LIB_ROOT}/remoteApi")
set(VREP_LIB_FILE "${VREP_LIB_ROOT}/remoteApiBindings/lib/release/libremoteApi.a")

# 【注意这里的修改】：寻找 Qt5 Widgets 模块
find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(MouseTracker test_ruckig.cpp)

target_include_directories(MouseTracker PRIVATE "${RUCKIG_LIB_INCLUDE_DIR}" 
                                "${VREP_LIB_INCLUDE_DIR}")
# 【注意这里的修改】：链接 Qt5 库
target_link_libraries(MouseTracker PRIVATE 
                     Qt5::Widgets
                     "${RUCKIG_LIB_FILE}")