#--------------------------------------------------------------------------------#
cmake_minimum_required(VERSION 3.15...4.1)
project(CogDev)

#--------------------------------------------------------------------------------#
#                                 GLOBAL SETTINGS                                #
#--------------------------------------------------------------------------------#

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


#--------------------------------------------------------------------------------#
#                               ADD SUB-DIECTORIES                               #
#--------------------------------------------------------------------------------#

# Project Sub-directories
add_subdirectory(Cog)

# Make executables
add_executable(shell)
file(GLOB SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Tests/*.cpp")
target_sources(shell PRIVATE "${SRC}")
target_include_directories(shell PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Tests/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
)
target_link_libraries(shell PRIVATE Cog)