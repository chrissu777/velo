cmake_minimum_required(VERSION 3.20)
project(velo VERSION 0.1.0 LANGUAGES CXX)

# C++20 standard required
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(VELO_BUILD_TESTS "Build tests" ON)
option(VELO_BUILD_BENCHMARKS "Build benchmarks" ON)
option(VELO_BUILD_EXAMPLES "Build examples" ON)
option(VELO_ENABLE_AVX512 "Enable AVX-512 support" OFF)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -march=native)

    if(CMAKE_BUILD_TYPE MATCHES "Release")
        add_compile_options(-O3 -DNDEBUG)
    elseif(CMAKE_BUILD_TYPE MATCHES "Debug")
        add_compile_options(-g -O0)
    endif()
endif()

# SIMD source files with specific compilation flags
set(SIMD_AVX2_SOURCES
    src/simd/distance_l2_avx2.cpp
    src/simd/distance_ip_avx2.cpp
)

set(SIMD_AVX512_SOURCES
    src/simd/distance_l2_avx512.cpp
    src/simd/distance_ip_avx512.cpp
)

# Core source files
set(CORE_SOURCES
    src/core/distance.cpp
    src/simd/simd_utils.cpp
    src/memory/vector_store.cpp
    src/hnsw/hnsw_index.cpp
    src/hnsw/hnsw_builder.cpp
    src/hnsw/hnsw_search.cpp
)

# Main library
add_library(velo
    ${CORE_SOURCES}
    ${SIMD_AVX2_SOURCES}
)

# Apply SIMD-specific compilation flags
set_source_files_properties(${SIMD_AVX2_SOURCES}
    PROPERTIES COMPILE_FLAGS "-mavx2 -mfma"
)

# Conditionally add AVX-512 support
if(VELO_ENABLE_AVX512)
    target_sources(velo PRIVATE ${SIMD_AVX512_SOURCES})
    set_source_files_properties(${SIMD_AVX512_SOURCES}
        PROPERTIES COMPILE_FLAGS "-mavx512f -mavx512dq"
    )
    target_compile_definitions(velo PRIVATE VELO_HAS_AVX512)
endif()

# Include directories
target_include_directories(velo PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Link threading library
find_package(Threads REQUIRED)
target_link_libraries(velo PUBLIC Threads::Threads)

# Testing
if(VELO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Benchmarks
if(VELO_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# Examples
if(VELO_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Installation rules
install(TARGETS velo
    EXPORT veloTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/velo DESTINATION include)

# Export targets
install(EXPORT veloTargets
    FILE veloTargets.cmake
    NAMESPACE velo::
    DESTINATION lib/cmake/velo
)

# Print configuration summary
message(STATUS "Velo Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Tests: ${VELO_BUILD_TESTS}")
message(STATUS "  Build Benchmarks: ${VELO_BUILD_BENCHMARKS}")
message(STATUS "  Build Examples: ${VELO_BUILD_EXAMPLES}")
message(STATUS "  AVX-512 Support: ${VELO_ENABLE_AVX512}")
