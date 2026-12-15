// Function: je_render_00402fb0
// Address:  0x00402fb0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:27:04.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402fb0
/*
 * Notes:
 * CAuroraRenderVolumeList::GetCurrentBounds (Aurora_Renderer_D3D9.cpp, 0x00402fb0) queries the active entry in a contiguous array of 0xC4-byte polymorphic render volume entries for a pair of Vector3 bounds (e.g., min/max extents).
 * 
 * Parameters & Key Fields (this in ECX, 2 stack args, ret 0x8):
 * - vMin (Vector3&, [esp+0x4]): output first 3-component vector.
 * - vMax (Vector3&, [esp+0x8]): output second 3-component vector.
 * - +0x00 (CAuroraRenderVolumeEntry* m_pEntries): base pointer to the array of 196-byte (0xC4) entry objects.
 * - +0x04 (int m_nEntryCount): valid element count in m_pEntries.
 * - +0x08 (int m_nCurrentIndex): active index currently selected.
 * 
 * Algorithm & Side Effects:
 * Checks that 0 <= m_nCurrentIndex < m_nEntryCount. When in range, computes &m_pEntries[m_nCurrentIndex] (stride 49 * 4 = 0xC4 bytes) and tail-calls its third virtual method (vtable + 0x8) forwarding both Vector3 references. When out of range, zeroes all three components of vMin and vMax (z, y, x) and returns 0.
 * 
 * Codegen Notes:
 * Chained assignment (vMin.x = vMin.y = vMin.z = 0.0f) writes z, y, x in reverse offset order using the zeroed EDX register already created for the index >= 0 comparison, and the identical virtual signature enables MSVC 7.1 (/O2) sibling tail-call jmp [edx+0x8].
 */

#include "je_common.h"

class CAuroraRenderVolumeEntry {
public:
    virtual ~CAuroraRenderVolumeEntry();
    virtual void Update();
    virtual int GetBounds(Vector3& vMin, Vector3& vMax);

    unsigned char m_pad04[0xC0];
};

class CAuroraRenderVolumeList {
public:
    CAuroraRenderVolumeEntry* m_pEntries;
    int m_nEntryCount;
    int m_nCurrentIndex;

    int GetCurrentBounds(Vector3& vMin, Vector3& vMax);
};

int CAuroraRenderVolumeList::GetCurrentBounds(Vector3& vMin, Vector3& vMax) {
    if (m_nCurrentIndex >= 0 && m_nCurrentIndex < m_nEntryCount) {
        return m_pEntries[m_nCurrentIndex].GetBounds(vMin, vMax);
    }
    vMin.x = vMin.y = vMin.z = 0.0f;
    vMax.x = vMax.y = vMax.z = 0.0f;
    return 0;
}
