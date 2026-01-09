#pragma once

#include <cstddef>

namespace velo::simd {

/**
 * @brief Compute L2 (Euclidean) distance using scalar implementation
 *
 * Fallback implementation that works on all platforms.
 * Result: sqrt(sum((a[i] - b[i])^2))
 *
 * @param a First vector
 * @param b Second vector
 * @param dim Dimension of vectors
 * @return L2 distance
 */
float distance_l2_scalar(const float* a, const float* b, size_t dim);

/**
 * @brief Compute L2 distance using AVX2 instructions
 *
 * Processes 8 floats at a time using 256-bit SIMD registers.
 * Uses FMA (Fused Multiply-Add) for optimal performance.
 * Requires: 32-byte aligned pointers.
 *
 * @param a First vector (must be 32-byte aligned)
 * @param b Second vector (must be 32-byte aligned)
 * @param dim Dimension of vectors
 * @return L2 distance
 */
float distance_l2_avx2(const float* a, const float* b, size_t dim);

#ifdef VELO_HAS_AVX512
/**
 * @brief Compute L2 distance using AVX-512 instructions
 *
 * Processes 16 floats at a time using 512-bit SIMD registers.
 * Requires: 32-byte aligned pointers (AVX-512 is more forgiving than AVX2).
 *
 * @param a First vector (must be 32-byte aligned)
 * @param b Second vector (must be 32-byte aligned)
 * @param dim Dimension of vectors
 * @return L2 distance
 */
float distance_l2_avx512(const float* a, const float* b, size_t dim);
#endif

} // namespace velo::simd
