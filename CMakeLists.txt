cmake_minimum_required(VERSION 4.1)
project(Trabalho_comp_grafica)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories("/media/gabriel/784CEEAB4CEE62FC/Downloads/glm-1.0.3/glm/")

add_executable(Trabalho_comp_grafica main.cpp
        ObjLoader.h
        ObjLoader.cpp
        GameObject.cpp
        GameObject.h
        vec3.cpp
        vec3.h
        stb_image.h
)


target_link_libraries(Trabalho_comp_grafica
        OpenGL::GL
        OpenGL::GLU
        GLUT::GLUT
)


