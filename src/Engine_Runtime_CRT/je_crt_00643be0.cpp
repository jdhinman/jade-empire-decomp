// Function: je_crt_00643be0
// Address:  0x00643be0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:32:45.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643be0
/*
 * Notes:
 * Role & Subsystem:
 * CPointerVector::Erase (0x00643be0, 53 bytes) is the MSVC .NET 2003 (Dinkumware) std::vector<T>::erase(iterator first, iterator last) instantiation for 4-byte trivially destructible elements (e.g., pointers or 32-bit IDs), called by 0x00645fa0 in the renderer/engine runtime.
 * 
 * Parameters & Struct Layout:
 * - this (CPointerVector*, ECX): standard VC7.1 std::vector layout with 4-byte allocator base padding at +0x00, `m_pFirst` (`_Myfirst`) at +0x04, `m_pLast` (`_Mylast`) at +0x08, and `m_pEnd` (`_Myend`) at +0x0C.
 * - Hidden return pointer ([esp+0x4]): sret pointer to caller-allocated CPointerIterator (1st stack argument), because VC7.1's `std::vector::iterator` is a non-POD wrapper struct with a user-defined constructor, causing MSVC to return it via hidden pointer even though `sizeof == 4`.
 * - first (CPointerIterator, [esp+0x8]): start pointer of the range to erase.
 * - last (CPointerIterator, [esp+0xc]): one-past-the-end pointer of the range to erase.
 * - Return value: writes `first` into `*sret` and returns `sret` in EAX (`ret 0xc`).
 * 
 * Algorithm & Edge Cases:
 * 1. If `first == last`, skips all memory movement and immediately writes `first` to `*sret`.
 * 2. Otherwise loads `pEnd = m_pLast` (`[ecx+0x8]`) and copies 4-byte elements from `[last, pEnd)` down to `first` in forward order (`*pDest++ = *pSrc++`).
 * 3. Updates `m_pLast` (`[ecx+0x8]`) to the new logical end pointer `pDest`.
 * 4. Stores `first` into `*sret` and returns `sret` in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) shrink-wraps `push esi` inside `first != last` and `push ebx` inside the inner copy loop `last != _Mylast`, using a tight 6-instruction dword copy loop (`mov ebx,[eax]; mov [edx],ebx; add eax,4; add edx,4; cmp eax,esi; jne`) before updating `[ecx+0x8]` and returning the sret pointer.
 */

#include "je_common.h"

struct CPointerIterator {
    uint32_t* m_pPtr;
    CPointerIterator(uint32_t* p) : m_pPtr(p) {}
};

class CPointerVector {
public:
    uint32_t m_nAllocatorPad;
    uint32_t* m_pFirst;
    uint32_t* m_pLast;
    uint32_t* m_pEnd;

    CPointerIterator Erase(CPointerIterator first, CPointerIterator last);
};

CPointerIterator CPointerVector::Erase(CPointerIterator first, CPointerIterator last) {
    if (first.m_pPtr != last.m_pPtr) {
        uint32_t* pDest = first.m_pPtr;
        uint32_t* pSrc = last.m_pPtr;
        uint32_t* pEnd = m_pLast;
        while (pSrc != pEnd) {
            *pDest = *pSrc;
            ++pSrc;
            ++pDest;
        }
        m_pLast = pDest;
    }
    return first;
}
