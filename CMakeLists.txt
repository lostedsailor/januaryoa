cmake_minimum_required(VERSION 3.10)

# 项目名称
project(gm_cat_gendata)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)

# 添加 gm_lib 库
add_library(gm_lib_color gm_lib/gm_color.cpp)
add_library(gm_lib_time gm_lib/gm_time.cpp)
# 添加可执行文件 main
add_executable(gendata check/gendata.cpp)
# 链接 gm_lib 库到 gendata 可执行文件
target_link_libraries(gendata PRIVATE gm_lib_color)

add_executable(gendata2 check/gendata2.cpp)
target_link_libraries(gendata2 PRIVATE gm_lib_color)

add_executable(gendata3 check/gendata3.cpp)
target_link_libraries(gendata3 PRIVATE gm_lib_color)

#include_directories(/root/cplex_libandinclude/include)
#link_directories(/root/cplex_libandinclude/lib)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/cplex_libandinclude/include)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/cplex_libandinclude/lib)
#==================================================
add_library(functions_cmk STATIC ${SRC_DIR}/Function.cpp)
add_library(MCL_cmk STATIC ${SRC_DIR}/MCL.cpp)

add_executable(mcl src/main.cpp)

target_link_libraries(mcl functions_cmk MCL_cmk gm_lib_color gm_lib_time)
target_link_libraries(mcl ilocplex  cplex m pthread dl )








