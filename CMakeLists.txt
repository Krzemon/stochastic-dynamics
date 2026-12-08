cmake_minimum_required(VERSION 3.10)
project(stochastic_dynamics VERSION 0.0.5 LANGUAGES CXX)
set(PROJECT_AUTHOR "Przemysław Ryś")

set(CMAKE_BUILD_TYPE Release) # Debug / Release
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -pedantic") # Debug
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -pedantic -O3 -march=native") # Release (bo szybciej)
    # -ffast-math  # szybsze obliczenia zmiennoprzecinkowe kosztem ścisłej zgodności z IEEE 754

set(SRC_DIR ${PROJECT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(DATA_DIR ${PROJECT_SOURCE_DIR}/data)
set(PLOTS_DIR ${PROJECT_SOURCE_DIR}/plots)
set(PYTHON_DIR ${PROJECT_SOURCE_DIR}/python)

set(PLOT_SCRIPT ${PYTHON_DIR}/plot.py)

# file(GLOB SOURCES "${SRC_DIR}/*.cpp")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX ".*/modes/.*")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

find_package(OpenMP REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE gsl gslcblas m OpenMP::OpenMP_CXX) # _OPENMP = TRUE
# target_link_libraries(${PROJECT_NAME} PRIVATE gsl gslcblas m)                  # _OPENMP = FALSE

target_compile_definitions(${PROJECT_NAME} PRIVATE PROJECT_ROOT_DIR="${PROJECT_SOURCE_DIR}")

add_custom_target(run_plot
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}
    # COMMAND python3 -B ${PLOT_SCRIPT}
)

