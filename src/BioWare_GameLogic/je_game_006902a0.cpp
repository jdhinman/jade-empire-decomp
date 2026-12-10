// Function: je_game_006902a0
// Address:  0x006902a0 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:30:39.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006902a0
/*
 * Notes:
 * CEmitterPoolManager::SpawnEmitter allocates and initializes an active emitter instance from a fixed 5-slot embedded pool (`CEmitterInstance m_aPool[5]` at offset `+0x20434`, stride `0x10c` bytes, followed by round-robin hint `m_nNextSlot` at `+0x20970`, definition table pointer `m_pDefs` at `+0x20974`, and `m_nDefCount` at `+0x20978`).
 * 
 * If `nDefIndex == -1` or `nDefIndex >= m_nDefCount`, it returns null immediately. Otherwise it calls `AcquireFreeSlot(m_aPool, 5, &m_aPool[m_nNextSlot], &m_nNextSlot)` (0x0068e3f0). If no free slot is found (`nSlot == -1`), it returns null at the tail.
 * 
 * For a valid slot, it indexes into `m_pDefs[nDefIndex]` (stride `0x84` bytes). If `m_nOriginMode == 1` (`+0x54`), it overwrites `*pPos` with the 12-byte vector returned by `__cdecl QueryDefaultOrigin(12, 0)` (0x00691d30). It then resolves two resource references on the definition via `ResolveResource()` (0x00653f10) — storing `+0x2c` into `pInst->m_pSecondaryRes` (`+0xdc`) and `+0x20` into `pInst->m_pPrimaryRes` (`+0x6c`) — invokes virtual `StartEmitter(&m_pDefs[nDefIndex], pPos, nArg3, nArg4)` (vtable `+0x30`), and returns `pInst`.
 * 
 * Under MSVC 7.1 `/O2`, caching `pInst = &m_aPool[nSlot]` for the two resource stores while dispatching `m_aPool[nSlot].StartEmitter(...)` places the vtable load `mov edx, [ebx]` immediately after `mov eax, [esp+0x2c]`, matching all 96 instructions byte-for-byte.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

struct CExoResRefLike {
    uint8_t m_pad00[0x0C];
    void* ResolveResource();
};

struct CEmitterDef {
    uint8_t m_pad00[0x20];
    CExoResRefLike m_resPrimary;
    CExoResRefLike m_resSecondary;
    uint8_t m_pad38[0x1C];
    int32_t m_nOriginMode;
    uint8_t m_pad58[0x2C];
};

class CEmitterInstance {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void StartEmitter(CEmitterDef* pDef, CFloatVec3* pPos, int32_t nArg3, int32_t nArg4) {}

    uint8_t m_pad04[0x68];
    void* m_pPrimaryRes;
    uint8_t m_pad70[0x6C];
    void* m_pSecondaryRes;
    uint8_t m_padE0[0x2C];
};

extern CFloatVec3 __cdecl QueryDefaultOrigin(int32_t nKind, int32_t nIndex);

class CEmitterPoolManager {
public:
    uint8_t m_pad00[0x20434];
    CEmitterInstance m_aPool[5];
    int32_t m_nNextSlot;
    CEmitterDef* m_pDefs;
    int32_t m_nDefCount;

    int32_t AcquireFreeSlot(CEmitterInstance* pPool, int32_t nCapacity,
                            CEmitterInstance* pHintSlot, int32_t* pNextSlot);

    CEmitterInstance* SpawnEmitter(int32_t nDefIndex, CFloatVec3* pPos, int32_t nArg3, int32_t nArg4);
};

CEmitterInstance* CEmitterPoolManager::SpawnEmitter(int32_t nDefIndex, CFloatVec3* pPos, int32_t nArg3, int32_t nArg4) {
    if (nDefIndex == -1 || nDefIndex >= m_nDefCount) {
        return 0;
    }

    int32_t nSlot = AcquireFreeSlot(m_aPool, 5, &m_aPool[m_nNextSlot], &m_nNextSlot);
    if (nSlot != -1) {
        if (m_pDefs[nDefIndex].m_nOriginMode == 1) {
            *pPos = QueryDefaultOrigin(12, 0);
        }

        CEmitterInstance* pInst = &m_aPool[nSlot];
        pInst->m_pSecondaryRes = m_pDefs[nDefIndex].m_resSecondary.ResolveResource();
        pInst->m_pPrimaryRes = m_pDefs[nDefIndex].m_resPrimary.ResolveResource();
        m_aPool[nSlot].StartEmitter(&m_pDefs[nDefIndex], pPos, nArg3, nArg4);

        return pInst;
    }

    return 0;
}
