// Function: je_render_0059ad30
// Address:  0x0059ad30 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:58:00.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ad30
/*
 * Notes:
 * CExoArrayList<Vector3>::Add(const Vector3& vElement) is a __thiscall template instantiation in Aurora_Renderer_D3D9.cpp (VA 0x0059ad30, 71 B) called from geometry/mesh builders at 0x00629dc0 and 0x0062ab60. It appends a 12-byte 3D vector (or 3-dword POD struct) to a dynamic array, growing capacity geometrically when full.
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> ESI): CExoArrayList<Vector3>* container.
 * - this +0x00: Vector3* m_pElements (heap-allocated contiguous array).
 * - this +0x04: int m_nNumElements (current element count).
 * - this +0x08: int m_nArraySize (current allocated capacity).
 * - vElement (stack arg +0x4, ret 0x4): const reference to the 12-byte element to append.
 * - Allocate(int nSize) at 0x0059a1d0: reallocates m_pElements to hold nSize entries.
 * 
 * Algorithm & Edge Cases:
 * 1. If m_nNumElements == m_nArraySize, calls Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8) to start at 8 elements or double capacity.
 * 2. Copies the 12-byte vElement into m_pElements[m_nNumElements] via three 32-bit moves.
 * 3. Increments m_nNumElements by 1.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy /G7) computes the 12-byte stride with `lea eax, [eax+eax*2]; lea edx, [ecx+eax*4]`, copies all three dwords via ECX/EAX, and increments the count with `add DWORD PTR [esi+0x4], 1` (/G7).
 */

#include "je_common.h"

class CExoArrayListVector3 {
public:
    Vector3* m_pElements; // +0x00
    int m_nNumElements;   // +0x04
    int m_nArraySize;     // +0x08

    void Allocate(int nSize);
    void Add(const Vector3& vElement);
};

void CExoArrayListVector3::Add(const Vector3& vElement) {
    if (m_nNumElements == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
    }
    m_pElements[m_nNumElements] = vElement;
    m_nNumElements++;
}
