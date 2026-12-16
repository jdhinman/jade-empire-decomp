// Function: je_crt_00408790
// Address:  0x00408790 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:04:54.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00408790
/*
 * Notes:
 * Subsystem & Purpose: CAnimationSystem::Update(float fDeltaTime) in Jade Empire Animation_Skeleton / canimationsystem.cpp (VA 0x00408790, 350 bytes, 109 instructions). Advances every active tracked CAnimationInstance in `m_aTrackedAnims` by `fDeltaTime` while setting `m_bDeferring = 1` so any re-entrant prune requests during `UpdateIdle` are queued rather than mutating `m_aTrackedAnims` mid-iteration. Completed instances (`UpdateIdle == 1`) have their tracked bit (`0x00020000`) cleared and are removed in-place; afterward, all queued `SDeferredPrune` entries in `m_aDeferredPrunes` are drained LIFO via `PruneFinishedAnimations`. Called from `0x0040ca50`.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CAnimationSystem* in ECX, preserved in EBX; 1 stack argument `float fDeltaTime` at [esp+0x4] / [esp+0x10] after saving EBX/ESI/EDI, cleaned via `ret 0x4`; void return). ESI holds the active loop index `i` (and `nLast` during deferred drain); EDI points first to `&m_aTrackedAnims` (`[ebx+0x24]`) and then to `&m_aDeferredPrunes` (`[ebx+0x30]`).
 * 
 * Struct Layouts, Offsets & Relationships:
 * - `CAnimationSystem`: `int m_bDeferring` (+0x04), `CExoArrayList<CAnimationInstance*> m_aTrackedAnims` (+0x24), `CExoArrayList<SDeferredPrune> m_aDeferredPrunes` (+0x30).
 * - `CExoArrayList<T>`: `int m_nNumElements` (+0x00), `int m_nArraySize` (+0x04), `T* m_pElements` (+0x08); `operator[]` asserts bounds at `../commoninclude\exobase.h:0x72b`; `RemoveAt(int)` callees at `0x0057ebe0` (pointer list) and `0x00459730` (8-byte struct list).
 * - `CAnimationInstance`: `uint32_t m_nAnimId` (+0x04, asserted `< 1000` / `0x3e8` at `.\canimationsystem.cpp:0x809`), `uint32_t m_nFlags` (+0x1c, bit `0x00020000` = byte `+0x1e` bit `0x02`); `UpdateIdle(float)` at VA `0x00408470`.
 * - `SDeferredPrune` (8 bytes): `{ CGameObject* m_pObject (+0x00), CExoArrayList<CAnimationInstance*>* m_pAnimList (+0x04) }`, dispatched to `CAnimationSystem::PruneFinishedAnimations` at VA `0x00407390`.
 * - `CExoBase::GetDebug()` (+0x08) -> `CExoDebug::Assert` at VA `0x006531f0`.
 * 
 * Edge Cases & Invariants: Decrements `i` after `RemoveAt(i)` so the element shifted into slot `i` is not skipped. Sets `m_bDeferring = 0` unconditionally before checking `nDone == 1`. Drains `m_aDeferredPrunes` from the tail (`m_nNumElements - 1`) in a `while (m_nNumElements != 0)` loop so newly pushed prunes are also processed before returning.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Modeling `m_nFlags` accurately as 32-bit `uint32_t` at `+0x1c` cleared with `&= ~0x00020000` (which MSVC narrows to `and BYTE PTR [eax+0x1e], 0xfd`) together with the inlined `CExoBase::GetDebug()` accessor (matching sibling `je_anim_00407390.cpp`) shifts the register-coloring tie-breaker so `this` is allocated to EBX instead of EBP across all 10 uses, achieving a 100% 109/109 instruction match.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint32_t m_pad00[2];
    CExoDebug* m_pDebug; // +0x08

    CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nNumElements;  // +0x00
    int m_nArraySize;    // +0x04
    T* m_pElements;      // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->GetDebug()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int nIndex);
};

class CAnimationInstance {
public:
    uint32_t m_pad00;
    uint32_t m_nAnimId;       // +0x04
    uint8_t m_pad08[0x14];
    uint32_t m_nFlags;        // +0x1c (bit 0x00020000 = tracked in m_aTrackedAnims)

    int UpdateIdle(float fDeltaTime);
};

class CGameObject;

struct SDeferredPrune {
    CGameObject* m_pObject;
    CExoArrayList<CAnimationInstance*>* m_pAnimList;
};

class CAnimationSystem {
public:
    uint32_t m_pad00;
    int m_bDeferring;                                    // +0x04
    uint32_t m_pad08[(0x24 - 0x08) / 4];
    CExoArrayList<CAnimationInstance*> m_aTrackedAnims;  // +0x24
    CExoArrayList<SDeferredPrune> m_aDeferredPrunes;     // +0x30

    int PruneFinishedAnimations(CGameObject* pObj, CExoArrayList<CAnimationInstance*>* pAnimList);
    void Update(float fDeltaTime);
};

void CAnimationSystem::Update(float fDeltaTime) {
    for (int i = 0; i < m_aTrackedAnims.m_nNumElements; ++i) {
        if (m_aTrackedAnims[i]->m_nAnimId >= 0x3e8) {
            g_pExoBase->GetDebug()->Assert(0x809, ".\\canimationsystem.cpp", 0);
        }
        m_bDeferring = 1;
        int nDone = m_aTrackedAnims[i]->UpdateIdle(fDeltaTime);
        m_bDeferring = 0;
        if (nDone == 1) {
            m_aTrackedAnims[i]->m_nFlags &= ~0x00020000;
            m_aTrackedAnims.RemoveAt(i);
            --i;
        }
    }

    while (m_aDeferredPrunes.m_nNumElements != 0) {
        int nLast = m_aDeferredPrunes.m_nNumElements - 1;
        PruneFinishedAnimations(m_aDeferredPrunes[nLast].m_pObject, m_aDeferredPrunes[nLast].m_pAnimList);
        m_aDeferredPrunes.RemoveAt(nLast);
    }
}
