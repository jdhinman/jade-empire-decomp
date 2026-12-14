// Function: je_crt_006439e0
// Address:  0x006439e0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:23:34.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006439e0
/*
 * Notes:
 * Role and Subsystem:
 * CVectorStorage::FillUninitialized corresponds to MSVC .NET 2003 Dinkumware STL std::vector<T>::_Ufill for a 4-byte scalar/pointer element type (uint32_t / void* / float) in the Jade Empire runtime/renderer subsystem (called from 0x00645849, delegating to _Uninit_fill_n at 0x006435A0). It fills an uninitialized contiguous buffer range with nCount copies of a 4-byte value and returns the past-the-end pointer.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): vector container base address, whose offset +0x00 holds the empty std::allocator<T> sub-object (_Alval) passed as argument 4 to UninitFillN.
 * - pFirst ([esp+0x4]): pointer to the first uninitialized 32-bit element slot to fill.
 * - nCount ([esp+0x8]): number of 4-byte elements to initialize.
 * - rVal ([esp+0xC]): const reference (pointer) to the 4-byte fill value.
 * 
 * Algorithm and Side Effects:
 * 1. Calls PtrCat(pFirst, pFirst) to produce an empty ScalarPtrTag (std::_Scalar_ptr_iterator_tag) for scalar-pointer tag dispatch.
 * 2. Invokes __cdecl helper UninitFillN(pFirst, nCount, rVal, this, tag) (0x006435A0), which loops nCount times copying *rVal into pFirst[0..nCount-1] when nCount > 0.
 * 3. Computes and returns pFirst + nCount (via `lea eax, [edi+esi*4]`).
 * 
 * Edge Cases and Compiler Codegen:
 * When nCount == 0, UninitFillN returns immediately without dereferencing pFirst or rVal, and FillUninitialized returns pFirst. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), passing the uninitialized empty ScalarPtrTag returned by PtrCat by value causes the compiler to load [esp+0xC] into EAX as the 5th stack argument while still reloading rVal from [esp+0x1C] into ECX for the 3rd argument, cleaning 20 bytes (add esp, 0x14) after the __cdecl call and returning via __thiscall ret 0xC.
 */

#include "je_common.h"

struct ScalarPtrTag {};

inline ScalarPtrTag PtrCat(uint32_t*, uint32_t*) {
    ScalarPtrTag tag;
    return tag;
}

extern "C" void UninitFillN(
    uint32_t* pFirst,
    uint32_t nCount,
    const uint32_t& rVal,
    void* pAlloc,
    ScalarPtrTag tag);

class CVectorStorage {
public:
    uint32_t* FillUninitialized(uint32_t* pFirst, uint32_t nCount, const uint32_t& rVal);
};

uint32_t* CVectorStorage::FillUninitialized(uint32_t* pFirst, uint32_t nCount, const uint32_t& rVal) {
    UninitFillN(pFirst, nCount, rVal, this, PtrCat(pFirst, pFirst));
    return pFirst + nCount;
}
