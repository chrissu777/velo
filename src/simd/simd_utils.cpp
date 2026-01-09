#include "velo/simd/simd_utils.hpp"
#include <iostream>
#include <cpuid.h>

namespace velo::simd {

namespace {
    void cpuid(uint32_t leaf, uint32_t subleaf,
               uint32_t& eax, uint32_t& ebx, uint32_t& ecx, uint32_t& edx) {
        __cpuid_count(leaf, subleaf, eax, ebx, ecx, edx);
    }
}

bool has_avx2() {
#ifdef __AVX2__
    uint32_t eax, ebx, ecx, edx;

    cpuid(0, 0, eax, ebx, ecx, edx);
    if (eax < 7) {
        return false;
    }

    cpuid(7, 0, eax, ebx, ecx, edx);
    bool has_avx2_bit = (ebx & (1 << 5)) != 0;

    cpuid(1, 0, eax, ebx, ecx, edx);
    bool osxsave = (ecx & (1 << 27)) != 0;

    if (!osxsave) {
        return false;
    }

    uint32_t xcr0_low, xcr0_high;
    __asm__ __volatile__ ("xgetbv" : "=a"(xcr0_low), "=d"(xcr0_high) : "c"(0));
    bool avx_enabled = ((xcr0_low & 0x6) == 0x6);

    return has_avx2_bit && avx_enabled;
#else
    return false;
#endif
}

bool has_avx512() {
#ifdef __AVX512F__
    uint32_t eax, ebx, ecx, edx;

    cpuid(0, 0, eax, ebx, ecx, edx);
    if (eax < 7) {
        return false;
    }

    cpuid(7, 0, eax, ebx, ecx, edx);
    bool has_avx512f_bit = (ebx & (1 << 16)) != 0;

    cpuid(1, 0, eax, ebx, ecx, edx);
    bool osxsave = (ecx & (1 << 27)) != 0;

    if (!osxsave) {
        return false;
    }

    uint32_t xcr0_low, xcr0_high;
    __asm__ __volatile__ ("xgetbv" : "=a"(xcr0_low), "=d"(xcr0_high) : "c"(0));
    bool avx512_enabled = ((xcr0_low & 0x6) == 0x6) && ((xcr0_low & 0xE0) == 0xE0);

    return has_avx512f_bit && avx512_enabled;
#else
    return false;
#endif
}

SimdType detect_simd_support() {
    if (has_avx512()) {
        return SimdType::AVX512;
    }
    if (has_avx2()) {
        return SimdType::AVX2;
    }
    return SimdType::Scalar;
}

std::string simd_type_to_string(SimdType simd) {
    switch (simd) {
        case SimdType::AVX512:
            return "AVX-512";
        case SimdType::AVX2:
            return "AVX2";
        case SimdType::Scalar:
            return "Scalar";
        default:
            return "Unknown";
    }
}

void print_cpu_capabilities() {
    std::cout << "=== Velo CPU Capabilities ===" << std::endl;

    uint32_t eax, ebx, ecx, edx;
    cpuid(0, 0, eax, ebx, ecx, edx);

    char vendor[13];
    *reinterpret_cast<uint32_t*>(vendor) = ebx;
    *reinterpret_cast<uint32_t*>(vendor + 4) = edx;
    *reinterpret_cast<uint32_t*>(vendor + 8) = ecx;
    vendor[12] = '\0';

    std::cout << "CPU Vendor: " << vendor << std::endl;

    bool avx2_support = has_avx2();
    bool avx512_support = has_avx512();
    SimdType best_simd = detect_simd_support();

    std::cout << "AVX2:       " << (avx2_support ? "YES" : "NO") << std::endl;
    std::cout << "AVX-512:    " << (avx512_support ? "YES" : "NO") << std::endl;
    std::cout << "Best SIMD:  " << simd_type_to_string(best_simd) << std::endl;

    cpuid(1, 0, eax, ebx, ecx, edx);
    bool sse42 = (ecx & (1 << 20)) != 0;
    bool fma = (ecx & (1 << 12)) != 0;

    std::cout << "SSE4.2:     " << (sse42 ? "YES" : "NO") << std::endl;
    std::cout << "FMA:        " << (fma ? "YES" : "NO") << std::endl;

    std::cout << "=============================" << std::endl;
}

} // namespace velo::simd