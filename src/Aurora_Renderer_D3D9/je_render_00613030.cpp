// Function: je_render_00613030
// Address:  0x00613030 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:10:32.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613030
/*
 * Notes:
 * CAuroraRenderRecordList::Add (an instantiation of the renderer's growable array template in Aurora_Renderer_D3D9.cpp for a 44-byte / 11-dword element type) appends a record by const reference to the end of the array, resizing geometrically when full. It uses __thiscall (this in ECX, single const-reference argument cleaned by ret 4).
 * 
 * Struct layout and algorithm:
 * - Offset +0x0: `CAuroraRenderRecord* m_pElements` (backing heap buffer).
 * - Offset +0x4: `int m_nCount` (number of populated elements).
 * - Offset +0x8: `int m_nCapacity` (allocated capacity in elements).
 * - Checks `if (m_nCount == m_nCapacity)` and invokes the reallocation helper `Allocate` (0x00611530) with `m_nCapacity != 0 ? m_nCapacity * 2 : 8`. Using a single shared ternary call causes MSVC 7.1 (/O2) to materialize the new capacity in EAX (`add eax, eax` vs `mov eax, 8`) before a single `push eax; mov ecx, ebx; call`.
 * - Computes the byte offset `m_nCount * 44` using shift-add-sub strength reduction (`lea ecx, [eax+eax*2]; add ecx, ecx; add ecx, ecx; sub ecx, eax; lea edi, [edx+ecx*4]`, i.e., `(3 * 4 - 1) * 4 = 44`), copies 11 dwords via `mov ecx, 0xb; rep movsd`, and increments `m_nCount` by 1.
 * 
 * Edge cases and invariants:
 * - Initial allocation size is 8 elements (352 bytes), doubling on each subsequent growth.
 * - Reloads `m_pElements` and `m_nCount` after the conditional `Allocate` call so any buffer relocation during growth is safely observed before writing the new element.
 */

#include "je_common.h"

struct CAuroraRenderRecord {
    uint32_t m_data[11];
};

class CAuroraRenderRecordList {
public:
    CAuroraRenderRecord* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);
    void Add(const CAuroraRenderRecord& rRecord);
};

void CAuroraRenderRecordList::Add(const CAuroraRenderRecord& rRecord) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
    }
    m_pElements[m_nCount] = rRecord;
    m_nCount++;
}
