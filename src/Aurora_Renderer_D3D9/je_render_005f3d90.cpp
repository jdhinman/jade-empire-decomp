// Function: je_render_005f3d90
// Address:  0x005f3d90 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:27:09.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3d90
/*
 * Notes:
 * CAurDebugDrawList::AddEntry (Aurora_Renderer_D3D9.cpp) constructs a 24-byte render list entry on the stack from a 3D position vector and three 32-bit parameters, then appends it to an internal CExoArrayList member at offset 0x0c.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): Pointer to the owning container class. Offset 0x0c holds a 12-byte CExoArrayList header (`m_pElement`, `m_nNum`, `m_nAllocatedSize`) storing 24-byte entries.
 * - `vPosition` (const Vector3&): 12-byte 3D position copied by value into entry offsets 0x00..0x08.
 * - `nParam1`, `nParam2`, `nParam3` (uint32_t / 32-bit scalar fields): Stored at entry offsets 0x0c, 0x10, and 0x14 respectively.
 * 
 * Algorithm & Side Effects:
 * 1. Reserves 24 bytes (0x18) on the stack for a temporary entry struct.
 * 2. Copies the 3 components of `vPosition` and the three 32-bit arguments into the local struct.
 * 3. Passes the local struct address and `this + 0x0c` (in ECX) to `CExoArrayList::Add` (0x005f3c10), which grows the backing array (starting at 8 elements and doubling thereafter) when full and performs a 24-byte copy into the next slot.
 * 
 * Codegen & ABI:
 * - Standard MSVC 7.1 `__thiscall` with 4 stack arguments (`ret 0x10`), frameless (`/Oy`), interleaving loads/stores into the 0x18-byte local struct before pushing `&entry` and adjusting `ecx` by `0x0c`.
 */

#include "je_common.h"

struct CAurDebugDrawEntry {
    Vector3 m_vPosition;
    uint32_t m_nParam1;
    uint32_t m_nParam2;
    uint32_t m_nParam3;
};

struct CExoArrayList_DebugDrawEntry {
    CAurDebugDrawEntry* m_pElement;
    int32_t m_nNum;
    int32_t m_nAllocatedSize;

    void Add(const CAurDebugDrawEntry& entry);
};

class CAurDebugDrawList {
public:
    uint32_t m_pad00[3];
    CExoArrayList_DebugDrawEntry m_aEntries;

    void AddEntry(const Vector3& vPosition, uint32_t nParam1, uint32_t nParam2, uint32_t nParam3);
};

void CAurDebugDrawList::AddEntry(const Vector3& vPosition, uint32_t nParam1, uint32_t nParam2, uint32_t nParam3) {
    CAurDebugDrawEntry entry;
    entry.m_vPosition = vPosition;
    entry.m_nParam1 = nParam1;
    entry.m_nParam2 = nParam2;
    entry.m_nParam3 = nParam3;
    m_aEntries.Add(entry);
}
