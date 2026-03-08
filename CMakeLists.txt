cmake_minimum_required(VERSION 3.10)
project(AStarPathPlanning VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

# GDAL is optional (for SHP support)
option(ENABLE_GDAL "Enable GDAL for SHP file support" ON)
if(ENABLE_GDAL)
    find_package(GDAL)
    if(GDAL_FOUND)
        add_definitions(-DHAVE_GDAL=1)
        message(STATUS "GDAL found: ${GDAL_VERSION}")
        include_directories(${GDAL_INCLUDE_DIR})
    else()
        message(WARNING "GDAL not found. SHP file support will be limited.")
    endif()
else()
    message(STATUS "GDAL support disabled. Using CSV reader only.")
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Add executable
add_executable(astar_path_planning
    src/main.cpp
    src/astar.cpp
    src/graph.cpp
    src/shp_reader.cpp
)

# Link libraries
if(ENABLE_GDAL AND GDAL_FOUND)
    target_link_libraries(astar_path_planning ${GDAL_LIBRARIES})
    target_compile_definitions(astar_path_planning PRIVATE HAVE_GDAL=1)
endif()

# Installation
install(TARGETS astar_path_planning DESTINATION bin)