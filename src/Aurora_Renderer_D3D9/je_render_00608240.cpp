// Function: je_render_00608240
// Address:  0x00608240 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:27:59.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608240
/*
 * Notes:
 * Role & Subsystem:
 * Appends a 16-byte AuroraQuaternion element to a dynamic CExoArrayList<AuroraQuaternion> container inside the Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9.cpp). The element type is confirmed by its array allocator helper (Allocate), which constructs 0x10-byte elements initialized to the identity quaternion (w = 1.0f, x = 0.0f, y = 0.0f, z = 0.0f).
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CExoArrayListQuaternion* with three 32-bit fields:
 *   - +0x00: AuroraQuaternion* m_pElements (heap-allocated contiguous element buffer)
 *   - +0x04: int m_nNum (current count of active elements)
 *   - +0x08: int m_nArraySize (allocated element capacity)
 * - qItem (ESP+0x04, const AuroraQuaternion&): reference to the 16-byte quaternion (four 32-bit floats: w, x, y, z) to append.
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_nNum against m_nArraySize. If the array is full (m_nNum == m_nArraySize), calls Allocate with a new capacity of m_nArraySize * 2 when non-zero, or an initial capacity of 8 when m_nArraySize == 0.
 * 2. Computes the destination slot address as m_pElements + (m_nNum << 4) and performs a bitwise 16-byte copy (four 32-bit DWORD transfers) from qItem into m_pElements[m_nNum].
 * 3. Increments m_nNum by 1.
 * 
 * Edge Cases & Codegen Details:
 * - Assumes Allocate succeeds and leaves m_pElements non-null; passing an element aliasing into m_pElements before reallocation would dangle if growth triggers.
 * - Compiled with MSVC 7.1 (/O2 /G7): uses __thiscall (ret 0x4), preserves ESI for `this`, uses `add eax, eax` for doubling, `shl eax, 4` for 16-byte element indexing, and Pentium 4-tuned `add DWORD PTR [esi+0x4], 1` instead of `inc`.
 */

#include "je_common.h"

struct AuroraQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CExoArrayListQuaternion {
public:
    AuroraQuaternion* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    void Add(const AuroraQuaternion& qItem);
};

void CExoArrayListQuaternion::Add(const AuroraQuaternion& qItem) {
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
    }
    m_pElements[m_nNum] = qItem;
    m_nNum++;
}
