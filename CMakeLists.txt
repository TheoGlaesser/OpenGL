cmake_minimum_required(VERSION 3.13)

project(main)

add_executable(main main.cpp)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)


add_definitions(-DASSET_PATH="${CMAKE_SOURCE_DIR}/assets")


target_compile_definitions(main PUBLIC GLFW_INCLUDE_NONE)
target_link_options(main PUBLIC -fPIC)


# Find OpenGL
find_package(OpenGL REQUIRED)

# Include GLFW (optional, for window management)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

###############GLM###################
find_package(glm CONFIG REQUIRED)
target_link_libraries(main PRIVATE glm::glm-header-only)

target_include_directories(main PUBLIC ${GLFW_INCLUDE_DIRS})
target_include_directories(main PUBLIC ${CMAKE_SOURCE_DIR}/Extern/glad/include)
target_include_directories(main PUBLIC ${CMAKE_SOURCE_DIR})
target_include_directories(main PUBLIC ${CMAKE_SOURCE_DIR}/Textures)
#target_include_directories(main PUBLIC ${CMAKE_SOURCE_DIR}/Extern/glfw/include)

#-----------------------------------
# ADD SUBDIRECTORIES
#-----------------------------------
add_subdirectory(Extern/glfw)
add_subdirectory(Extern/glad)


#----------------------------------
#LINK LIBRARIES OF TARGET main
#----------------------------------
target_link_libraries(main PUBLIC glfw)
target_link_libraries(main PUBLIC glad)
target_link_libraries(main PRIVATE OpenGL::GL ${GLFW_LIBRARIES})



