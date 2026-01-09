#pragma once

#include "types.hpp"
#include <cstddef>

namespace velo {

/**
 * @brief Function pointer type for distance calculation
 *
 * @param a First vector (must be aligned to 32-byte boundary)
 * @param b Second vector (must be aligned to 32-byte boundary)
 * @param dim Dimension of vectors
 * @return Distance value (lower means more similar)
 */
using DistanceFunc = float (*)(const float* a, const float* b, size_t dim);

/**
 * @brief Structure holding all available distance function implementations
 *
 * Contains function pointers for different SIMD implementations.
 * The appropriate function is selected at runtime based on CPU capabilities.
 */
struct DistanceFunctions {
    // L2 (Euclidean) distance implementations
    DistanceFunc l2_scalar = nullptr;
    DistanceFunc l2_avx2 = nullptr;
    DistanceFunc l2_avx512 = nullptr;

    // Inner Product distance implementations
    DistanceFunc ip_scalar = nullptr;
    DistanceFunc ip_avx2 = nullptr;
    DistanceFunc ip_avx512 = nullptr;
};

/**
 * @brief Initialize distance functions based on CPU capabilities
 *
 * Detects available SIMD instructions at runtime and populates
 * the DistanceFunctions structure with appropriate function pointers.
 *
 * @return DistanceFunctions structure with initialized function pointers
 */
DistanceFunctions initialize_distance_functions();

/**
 * @brief Select the best distance function for the given type and available SIMD
 *
 * @param funcs Distance functions structure
 * @param type Distance metric type (L2 or InnerProduct)
 * @param simd_type Preferred SIMD type (will fall back if not available)
 * @return Function pointer to the best available implementation
 */
DistanceFunc select_distance_function(
    const DistanceFunctions& funcs,
    DistanceType type,
    SimdType simd_type = SimdType::AVX2
);

// Scalar fallback implementations (always available)
namespace scalar {
    float distance_l2(const float* a, const float* b, size_t dim);
    float distance_ip(const float* a, const float* b, size_t dim);
} // namespace scalar

} // namespace velo
