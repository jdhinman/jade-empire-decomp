// Function: je_render_005ab410
// Address:  0x005ab410 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:30:19.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab410
/*
 * Notes:
 * CAuroraRenderContainer::AddRenderItem (0x005ab410, 53 bytes, Aurora_Renderer_D3D9.cpp) is a __thiscall mutator that appends a pointer item to an embedded dynamic array (`CAuroraArrayList<void*>`) located at offset `+0x3c` of the container object.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAuroraRenderContainer*` instance containing `CAuroraArrayList<void*> m_aItems` at `+0x3c`:
 *   - `+0x3c` (`m_aItems.m_pData`): `void**` backing array buffer.
 *   - `+0x40` (`m_aItems.m_nCount`): `int` current element count.
 *   - `+0x44` (`m_aItems.m_nCapacity`): `int` allocated slot capacity.
 * - `pItem` (`[esp+0x4]`): 32-bit pointer element to append (callee cleans 4 bytes via `ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * - Inlines `CAuroraArrayList<void*>::Add(pItem)`: if `m_nCount == m_nCapacity`, calls `CAuroraArrayList<void*>::Allocate(nNewCapacity)` (`0x0059a2d0`) with `m_nCapacity * 2` when non-zero or initial capacity `8` when empty.
 * - Writes `pItem` into `m_pData[m_nCount]` and increments `m_nCount` by 1.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy /G7`), `this + 0x3c` is cached in `esi`, the ternary growth capacity uses `add eax, eax` vs `mov eax, 0x8`, and the post-increment emits `add DWORD PTR [esi+0x4], 0x1` (Pentium 4 tuning avoiding `inc` partial-flags stall).
 */

#include "je_common.h"

template <typename T>
class CAuroraArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);

    void Add(T elem) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = elem;
    }
};

class CAuroraRenderContainer {
public:
    unsigned char m_pad00[0x3c];
    CAuroraArrayList<void*> m_aItems;

    void AddRenderItem(void* pItem);
};

void CAuroraRenderContainer::AddRenderItem(void* pItem) {
    m_aItems.Add(pItem);
}
