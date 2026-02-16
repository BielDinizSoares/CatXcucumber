cmake_minimum_required(VERSION 4.1)
project(Trabalho_comp_grafica)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(Trabalho_comp_grafica main.cpp
        ObjLoader.h
        ObjLoader.cpp
        Camera.h
        GameObject.cpp
        GameObject.h
)


target_link_libraries(Trabalho_comp_grafica
        OpenGL::GL
        OpenGL::GLU
        GLUT::GLUT
)


