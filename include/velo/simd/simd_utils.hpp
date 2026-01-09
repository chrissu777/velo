#pragma once

#include "../core/types.hpp"
#include <string>

namespace velo::simd {

/**
 * @brief Detect if AVX2 instructions are available
 *
 * Checks both compile-time availability and runtime CPU support.
 *
 * @return true if AVX2 is available, false otherwise
 */
bool has_avx2();

/**
 * @brief Detect if AVX-512 instructions are available
 *
 * Checks both compile-time availability and runtime CPU support.
 *
 * @return true if AVX-512F is available, false otherwise
 */
bool has_avx512();

/**
 * @brief Detect the best available SIMD instruction set
 *
 * Returns the most advanced SIMD instruction set available on the current CPU.
 *
 * @return SimdType enum representing the best available SIMD
 */
SimdType detect_simd_support();

/**
 * @brief Get a human-readable string for the SIMD type
 *
 * @param simd SIMD type enum
 * @return String representation (e.g., "AVX2", "AVX-512", "Scalar")
 */
std::string simd_type_to_string(SimdType simd);

/**
 * @brief Print CPU capabilities and available SIMD instructions
 *
 * Useful for debugging and verification of SIMD support.
 */
void print_cpu_capabilities();

} // namespace velo::simd
