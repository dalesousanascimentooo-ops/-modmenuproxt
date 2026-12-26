cmake_minimum_required(VERSION 3.22.1)
project("proxtmenu")

add_library(proxtmenu SHARED proxtmenu.cpp)

find_library(log-lib log)
find_library(egl-lib EGL)

target_link_libraries(proxtmenu ${log-lib} ${egl-lib} dl)
