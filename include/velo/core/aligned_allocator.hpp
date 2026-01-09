#pragma once

#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>
#include <vector>

namespace velo {

/**
 * @brief STL-compatible allocator for aligned memory allocation
 *
 * Allocates memory aligned to the specified boundary (default 32 bytes for AVX2).
 * This ensures optimal SIMD performance by allowing aligned vector loads/stores.
 *
 * @tparam T The type to allocate
 * @tparam Alignment The alignment boundary in bytes (must be power of 2)
 */
template<typename T, size_t Alignment = 32>
class AlignedAllocator {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    // Rebind allocator to different type
    template<typename U>
    struct rebind {
        using other = AlignedAllocator<U, Alignment>;
    };

    // Constructors
    AlignedAllocator() noexcept = default;
    AlignedAllocator(const AlignedAllocator&) noexcept = default;

    template<typename U>
    AlignedAllocator(const AlignedAllocator<U, Alignment>&) noexcept {}

    // Destructor
    ~AlignedAllocator() = default;

    /**
     * @brief Allocate n elements of type T with proper alignment
     *
     * Uses posix_memalign to ensure the requested alignment boundary.
     *
     * @param n Number of elements to allocate
     * @return Pointer to aligned memory
     * @throws std::bad_alloc if allocation fails
     */
    [[nodiscard]] pointer allocate(size_type n) {
        if (n == 0) {
            return nullptr;
        }

        // Check for overflow
        if (n > std::numeric_limits<size_type>::max() / sizeof(T)) {
            throw std::bad_alloc();
        }

        void* ptr = nullptr;
        const size_t size = n * sizeof(T);

        // posix_memalign requires alignment to be a power of 2 and multiple of sizeof(void*)
        if (posix_memalign(&ptr, Alignment, size) != 0) {
            throw std::bad_alloc();
        }

        return static_cast<pointer>(ptr);
    }

    /**
     * @brief Deallocate memory allocated by allocate()
     *
     * @param p Pointer to memory to deallocate
     * @param n Number of elements (unused, kept for STL compatibility)
     */
    void deallocate(pointer p, size_type n [[maybe_unused]]) noexcept {
        std::free(p);
    }

    // Return the maximum number of elements that can be allocated
    size_type max_size() const noexcept {
        return std::numeric_limits<size_type>::max() / sizeof(T);
    }

    // Equality comparison
    template<typename U>
    bool operator==(const AlignedAllocator<U, Alignment>&) const noexcept {
        return true;
    }

    template<typename U>
    bool operator!=(const AlignedAllocator<U, Alignment>&) const noexcept {
        return false;
    }
};

/**
 * @brief Convenience alias for std::vector with aligned allocator
 *
 * Usage: AlignedVector<float> vec(128);  // 128 floats, 32-byte aligned
 */
template<typename T, size_t Alignment = 32>
using AlignedVector = std::vector<T, AlignedAllocator<T, Alignment>>;

/**
 * @brief Check if a pointer is aligned to the specified boundary
 *
 * @param ptr Pointer to check
 * @param alignment Alignment boundary in bytes
 * @return true if pointer is aligned, false otherwise
 */
inline bool is_aligned(const void* ptr, size_t alignment) noexcept {
    return reinterpret_cast<std::uintptr_t>(ptr) % alignment == 0;
}

} // namespace velo
