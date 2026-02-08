cmake_minimum_required(VERSION 3.10)
project(NumberNexus VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library is header-only, so we create an interface target
add_library(NumberNexus INTERFACE)
target_include_directories(NumberNexus INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Add compile definitions if needed
target_compile_definitions(NumberNexus INTERFACE)

# Create examples
add_executable(basic_example examples/basic_example.cpp)
target_link_libraries(basic_example NumberNexus)

# Create tests
add_executable(test_basic tests/test_basic.cpp)
target_link_libraries(test_basic NumberNexus)

# Installation
install(TARGETS NumberNexus
    EXPORT NumberNexusTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

install(DIRECTORY include/NumberNexus
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)

install(EXPORT NumberNexusTargets
    FILE NumberNexusConfig.cmake
    NAMESPACE NumberNexus::
    DESTINATION lib/cmake/NumberNexus
)

# Enable testing
enable_testing()
add_test(NAME test_basic COMMAND test_basic)

# Package configuration
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/NumberNexusConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/NumberNexusConfigVersion.cmake"
    DESTINATION lib/cmake/NumberNexus
)

# Export package for find_package
export(EXPORT NumberNexusTargets
    FILE "${CMAKE_CURRENT_BINARY_DIR}/NumberNexusTargets.cmake"
    NAMESPACE NumberNexus::
)