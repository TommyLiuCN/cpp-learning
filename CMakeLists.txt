cmake_minimum_required(VERSION 3.20)
project(CppLearn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 把每个 .cpp 文件自动注册为一个可独立运行的练习目标
file(GLOB_RECURSE LESSON_SOURCES RELATIVE "${CMAKE_SOURCE_DIR}" "src/*.cpp")

foreach(src ${LESSON_SOURCES})
    # 从路径生成目标名，例如 src/01_hello/01_hello_world.cpp → 01_hello_world
    get_filename_component(dir ${src} DIRECTORY)
    get_filename_component(name ${src} NAME_WE)
    get_filename_component(folder ${dir} NAME)
    set(target_name "${folder}/${name}")
    string(REPLACE "/" "_" target_name "${target_name}")

    add_executable(${target_name} ${src})
    set_target_properties(${target_name} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${folder}"
    )
endforeach()