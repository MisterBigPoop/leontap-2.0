cmake_minimum_required(VERSION 3.22.1)
project("esp_mod")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Флаги безопасности и оптимизации под arm64
add_compile_options(-fPIC -Wall -Wextra -Wno-unused-parameter)

add_library(
    esp_mod
    SHARED
    main.cpp
    esp.cpp
)

find_library(log-lib log)
find_library(android-lib android)
find_library(egl-lib EGL)
find_library(glesv3-lib GLESv3)

target_link_libraries(
    esp_mod
    ${log-lib}
    ${android-lib}
    ${egl-lib}
    ${glesv3-lib}
)
