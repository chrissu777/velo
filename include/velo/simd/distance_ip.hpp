#pragma once

#include <cstddef>

namespace velo::simd {

/**
 * @brief Compute Inner Product using scalar implementation
 *
 * Fallback implementation that works on all platforms.
 * Result: sum(a[i] * b[i])
 *
 * Note: For normalized vectors, this gives cosine similarity.
 * For distance metric, you may want to return -inner_product or 1 - inner_product.
 *
 * @param a First vector
 * @param b Second vector
 * @param dim Dimension of vectors
 * @return Inner product (NOT negated - higher means more similar)
 */
float distance_ip_scalar(const float* a, const float* b, size_t dim);

/**
 * @brief Compute Inner Product using AVX2 instructions
 *
 * Processes 8 floats at a time using 256-bit SIMD registers.
 * Uses FMA (Fused Multiply-Add) for optimal performance.
 * Requires: 32-byte aligned pointers.
 *
 * @param a First vector (must be 32-byte aligned)
 * @param b Second vector (must be 32-byte aligned)
 * @param dim Dimension of vectors
 * @return Inner product (NOT negated - higher means more similar)
 */
float distance_ip_avx2(const float* a, const float* b, size_t dim);

#ifdef VELO_HAS_AVX512
/**
 * @brief Compute Inner Product using AVX-512 instructions
 *
 * Processes 16 floats at a time using 512-bit SIMD registers.
 * Requires: 32-byte aligned pointers.
 *
 * @param a First vector (must be 32-byte aligned)
 * @param b Second vector (must be 32-byte aligned)
 * @param dim Dimension of vectors
 * @return Inner product (NOT negated - higher means more similar)
 */
float distance_ip_avx512(const float* a, const float* b, size_t dim);
#endif

} // namespace velo::simd
