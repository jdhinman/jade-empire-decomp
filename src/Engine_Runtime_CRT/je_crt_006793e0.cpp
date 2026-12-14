// Function: je_crt_006793e0
// Address:  0x006793e0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:23:51.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006793e0
/*
 * Notes:
 * CExoArrayList<uint32_t>::IndexOf is a generic linear-search container method in Engine_Runtime_CRT.cpp (shared across gameplay and audio subsystems, called from 0x00591ce0 and 0x0067ab50) that locates the first index of a 32-bit value (or pointer/handle via COMDAT folding) in a dynamic array.
 * 
 * Parameters and layout: uses __thiscall with the CExoArrayList instance in ECX and a const reference (const uint32_t& rValue) passed by pointer at [esp+0x4]. The container layout places int32_t m_nCount at +0x0, int32_t m_nCapacity at +0x4, and uint32_t* m_pElements at +0x8.
 * 
 * Algorithm and invariants: tests m_nCount > 0 before dereferencing rValue or m_pElements, returning -1 immediately on an empty (or non-positive count) array without touching either pointer. Otherwise it caches *(&rValue) in ESI and linearly scans m_pElements[0..m_nCount-1], returning the zero-based index of the first equal element or -1 if absent.
 * 
 * Codegen: compiled as a 39-byte leaf __thiscall (ret 0x4, zero stack frame) saving only ESI. MSVC 7.1 (/G7) hoists the reference load out of the loop, walks a strength-reduced element pointer in ECX (+4 per iteration) alongside the loop index in EAX (add eax, 1), and sets -1 via OR EAX, 0xFFFFFFFF on miss.
 */

#include "je_common.h"

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    T* m_pElements;

    int32_t IndexOf(const T& rValue) const;
};

template <typename T>
int32_t CExoArrayList<T>::IndexOf(const T& rValue) const {
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (m_pElements[i] == rValue) {
            return i;
        }
    }
    return -1;
}

template int32_t CExoArrayList<uint32_t>::IndexOf(const uint32_t& rValue) const;
