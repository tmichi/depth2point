CMAKE_MINIMUM_REQUIRED(VERSION 4.0) #It works with 4.0 or lower
project(depth2point
        LANGUAGES CXX
        HOMEPAGE_URL https://github.com/tmichi/depth2point
        VERSION 2026.07.08)
SET(CMAKE_BUILD_TYPE Release) # Debug, RelWithDebInfo, MinSizeRel
IF(MSVC)
    SET(CMAKE_PREFIX_PATH "C:/Program Files (x86)/Eigen3")
ENDIF(MSVC)

find_package(Threads REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW 2.1.0 REQUIRED)
find_package(glfw3 3.3.0 REQUIRED)

IF (OpenGL_FOUND AND GLEW_FOUND AND glfw3_FOUND)
    MESSAGE(status, "OpenGL, GLEW or glfw3 found")
ELSE ()
    MESSAGE(fatal, "OpenGL, GLEW or glfw3 not found")
ENDIF ()

include (cmake/CppOptions.cmake)
ADD_EXECUTABLE(depth2point viewer_main.cpp save_depth_points.hpp ViewerProgram.hpp ViewerWindow.hpp)
TARGET_INCLUDE_DIRECTORIES(depth2point PRIVATE .)
TARGET_LINK_LIBRARIES(depth2point PRIVATE glfw Eigen3::Eigen Threads::Threads OpenGL::GL GLEW::GLEW)
ADD_CUSTOM_TARGET(check
                  COMMAND depth2point ${CMAKE_SOURCE_DIR}/data/sample_mesh.ply)
include (cmake/CPackConfig.cmake)
