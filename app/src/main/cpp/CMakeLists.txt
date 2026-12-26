cmake_minimum_required(VERSION 3.22.1)
project("proxtmenu")

add_library(proxtmenu SHARED
        proxtmenu.cpp
        common.h
        offsets.h
        aimbot.cpp
        dodge.cpp
        fps.cpp
        input.cpp
)

find_library(log-lib log)
find_library(android-lib android)
find_library(egl-lib EGL)

target_link_libraries(proxtmenu
        ${log-lib}
        ${android-lib}
        ${egl-lib}
        dl
)
