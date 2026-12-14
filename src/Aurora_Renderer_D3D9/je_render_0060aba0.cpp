// Function: je_render_0060aba0
// Address:  0x0060aba0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:35:51.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060aba0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer model attachment collection method (`CAurModelInstance::CollectAttachments`). Resets and pre-allocates the caller-supplied pointer array to a capacity of 100 entries, then—if the model header flag at `+0x5C` indicates attachments are present—grows the output array as needed and copies the instance's attachment pointer list into it.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `ebx`): `CAurModelInstance` pointer.
 *   - `+0x04`: `CAurModelHeader* m_pHeader`; byte flag `m_bHasAttachments` is at `m_pHeader + 0x5C`.
 *   - `+0x44..+0x4F`: `CPtrArrayList m_aAttachments` (`m_pElement` at `+0x44`, `m_nNum` at `+0x48`, `m_nArraySize` at `+0x4C`).
 * - `pOutList` (`[esp+0x0C]` after 2 pushes, preserved in `ebp`): output `CPtrArrayList*` (`m_pElement` at `+0x00`, `m_nNum` at `+0x04`, `m_nArraySize` at `+0x08`).
 * - `nFilter` (second stack argument, unused; `ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Clears `pOutList->m_nNum = 0`, calls `pOutList->Allocate(100)`, and clears `pOutList->m_nNum = 0` again.
 * 2. Checks `m_pHeader->m_bHasAttachments != 0`.
 * 3. If non-zero, runs the inlined `AppendArray(m_aAttachments)` logic: if `m_nNum + src.m_nNum > m_nArraySize`, computes the next power-of-two capacity starting from `m_nArraySize ? m_nArraySize * 2 : 8` until `>= nNeeded`, calls `Allocate(nNewSize)`, copies `src.m_nNum * 4` bytes via `memcpy` into `&m_pElement[m_nNum]`, and increments `m_nNum += src.m_nNum`.
 * 
 * Compiler Codegen Details:
 * - Because `pOutList->m_nNum` is known to be `0` right before `AppendArray`, MSVC simplifies `m_nNum + src.m_nNum` to `src.m_nNum` in the capacity check while still emitting the general `&m_pElement[m_nNum]` destination calculation and `rep movsd` + `rep movsb` inline `memcpy`.
 */

#include <string.h>

class CPtrArrayList {
public:
    void** m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);

    __forceinline void AppendArray(const CPtrArrayList& src) {
        int nNeeded = m_nNum + src.m_nNum;
        if (nNeeded > m_nArraySize) {
            int nNewSize = m_nArraySize ? (m_nArraySize * 2) : 8;
            while (nNewSize < nNeeded) {
                nNewSize *= 2;
            }
            Allocate(nNewSize);
        }
        memcpy(&m_pElement[m_nNum], src.m_pElement, src.m_nNum * sizeof(void*));
        m_nNum += src.m_nNum;
    }
};

struct CAurModelHeader {
    unsigned char m_pad00[0x5C];
    unsigned char m_bHasAttachments;
};

class CAurModelInstance {
public:
    unsigned char m_pad00[0x04];
    CAurModelHeader* m_pHeader;
    unsigned char m_pad08[0x3C];
    CPtrArrayList m_aAttachments;

    void CollectAttachments(CPtrArrayList* pOutList, int nFilter);
};

void CAurModelInstance::CollectAttachments(CPtrArrayList* pOutList, int nFilter) {
    CAurModelHeader* pHeader = m_pHeader;
    pOutList->m_nNum = 0;
    pOutList->Allocate(100);
    pOutList->m_nNum = 0;
    if (pHeader->m_bHasAttachments != 0) {
        pOutList->AppendArray(m_aAttachments);
    }
}
