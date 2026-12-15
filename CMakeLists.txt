cmake_minimum_required(VERSION 3.20)
project(nbody LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/*.h")
add_executable(nbody ${SOURCES})

set(DODO_BUILD_EXAMPLES OFF)
add_subdirectory(dodo)

find_package(OpenMP REQUIRED)

target_link_libraries(nbody PRIVATE OpenMP::OpenMP_CXX dodo::dodo)
