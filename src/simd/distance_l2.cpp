#include "velo/simd/distance_l2.hpp"
#include <cmath>
#include <immintrin.h>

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
float distance_l2_scalar(const float* a, const float* b, size_t dim){
    float sum_sq = 0.0f;

    for (size_t i = 0; i < dim; ++i) {
        float diff = a[i] - b[i];
        sum_sq += diff * diff;
    }

    return std::sqrt(sum_sq);
}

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
float distance_l2_avx2(const float* a, const float* b, size_t dim) {
#if defined(__AVX2__) && defined(__FMA__)
    __m256 sum = _mm256_setzero_ps();

    size_t i = 0;
    const size_t simd_width = 8;
    const size_t vec_end = (dim / simd_width) * simd_width;

    // Process 8 floats at a time using AVX2
    for (; i < vec_end; i += simd_width) {
        __m256 va = _mm256_load_ps(a + i);
        __m256 vb = _mm256_load_ps(b + i);
        __m256 diff = _mm256_sub_ps(va, vb);

        // FMA: sum += diff * diff
        sum = _mm256_fmadd_ps(diff, diff, sum);
    }

    // Horizontal sum of 8 floats in sum
    __m128 sum_high = _mm256_extractf128_ps(sum, 1);
    __m128 sum_low = _mm256_castps256_ps128(sum);
    __m128 sum128 = _mm_add_ps(sum_high, sum_low);

    sum128 = _mm_hadd_ps(sum128, sum128);
    sum128 = _mm_hadd_ps(sum128, sum128);

    float sum_sq = _mm_cvtss_f32(sum128);

    // Handle remaining elements with scalar code
    for (; i < dim; ++i) {
        float diff = a[i] - b[i];
        sum_sq += diff * diff;
    }

    return std::sqrt(sum_sq);
#else
    // Fallback to scalar implementation if AVX2 not available
    return distance_l2_scalar(a, b, dim);
#endif
}
