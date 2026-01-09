#pragma once

#include <cstdint>
#include <limits>

namespace velo {

/**
 * @brief Node ID type for HNSW graph
 *
 * Using 32-bit integers instead of 64-bit pointers provides better cache density
 * and reduces memory bandwidth requirements. This allows for up to 4 billion nodes.
 */
using NodeId = uint32_t;

/**
 * @brief Invalid/null node ID constant
 */
constexpr NodeId INVALID_NODE = std::numeric_limits<NodeId>::max();

/**
 * @brief Distance metric types supported by Velo
 */
enum class DistanceType {
    L2,           ///< Euclidean (L2) distance: sqrt(sum((a[i] - b[i])^2))
    InnerProduct  ///< Inner product: sum(a[i] * b[i]). For normalized vectors, this is cosine similarity.
};

/**
 * @brief SIMD instruction set availability
 */
enum class SimdType {
    Scalar,   ///< No SIMD, fallback implementation
    AVX2,     ///< AVX2 with FMA support (256-bit, 8 floats)
    AVX512    ///< AVX-512 support (512-bit, 16 floats)
};

} // namespace velo
