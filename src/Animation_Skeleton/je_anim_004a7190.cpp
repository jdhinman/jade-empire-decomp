// Function: je_anim_004a7190
// Address:  0x004a7190 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:33:02.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7190
/*
 * Notes:
 * CRes::AcquireResource is an Aurora/Odyssey resource-acquisition helper in Animation_Skeleton.cpp (69 bytes, VA 0x004a7190, __thiscall returning CRes*). It ensures an animation or skeleton CRes object is resident in memory, promotes it if parked in the resource cache, and increments its demand refcount.
 * 
 * Flow and struct offsets:
 * - Checks m_pData at offset +0x94.
 * - Slow path (m_pData == nullptr): calls CRes::DemandResource() (0x006578d0, exoresman.cpp). If DemandResource() fails (returns 0), returns nullptr directly; otherwise jumps to the shared epilogue returning this.
 * - Fast path (m_pData != nullptr): checks bits 30-31 of m_nFlags at offset +0x08 (`(m_nFlags & 0xc0000000) == 0x40000000`, cached state). When set, loads g_pExoResMan (0x0076ad7c), calls CExoResMan::GetResourceEntry(this) (0x00655c70), dereferences the cache node pointer at entry offset +0x4c, and invokes virtual slot 1 (Promote, vtable +0x04).
 * - Increments 16-bit m_nDemands at offset +0x04 (`add WORD PTR [esi+0x4], 1`) and returns this.
 * 
 * MSVC 7.1 codegen: Using a single shared `return this;` after `if (!m_pData) { ... } else { ... }` prevents branchless `neg/sbb/and` folding on the DemandResource() check, matching the exact `test eax, eax; jne` jump to the epilogue.
 */

#include "je_common.h"

class CResCacheNode {
public:
    virtual void Destruct();
    virtual void Promote();
};

struct CExoResManEntry {
    uint8_t m_pad00[0x4c];
    CResCacheNode** m_ppCacheNode;
};

class CRes;

class CExoResMan {
public:
    CExoResManEntry* GetResourceEntry(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CRes {
public:
    uint32_t m_nVtbl;
    uint16_t m_nDemands;
    uint16_t m_nRequests;
    uint32_t m_nFlags;
    uint8_t m_pad0c[0x88];
    void* m_pData;

    int DemandResource();
    CRes* AcquireResource();
};

CRes* CRes::AcquireResource() {
    if (!m_pData) {
        if (!DemandResource()) {
            return 0;
        }
    } else {
        if ((m_nFlags & 0xc0000000u) == 0x40000000u) {
            CExoResManEntry* pEntry = g_pExoResMan->GetResourceEntry(this);
            (*pEntry->m_ppCacheNode)->Promote();
        }
        m_nDemands++;
    }

    return this;
}
