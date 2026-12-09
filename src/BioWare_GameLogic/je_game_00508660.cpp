// Function: je_game_00508660
// Address:  0x00508660 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:51:00.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508660
/*
 * Notes:
 * CEffectHandler::OnRemoveVisualStyleEffect (0x00508660, 196 bytes) is a game-effect removal handler in BioWare's Aurora Engine that tears down a style/visual effect on an active creature, optionally playing a removal visual effect looked up from 2DA table 0x33 before clearing associated effect type 0x23.
 * 
 * Parameters & Key Offsets:
 * - Standard effect handler signature: (CGameObject* pTarget, CGameEffect* pEffect, int bLoading), where bLoading is unused.
 * - Downcasts pTarget via CGameObject::AsCreature() (vtable slot 6, +0x18).
 * - Reads CCreature::m_oidSelf (+0x08) and CCreature::m_bActive (+0x588).
 * - Reads CGameEffect::m_nParam (+0xd8) as a 2DA row index.
 * - Queries g_pRules->m_pTwoDimArrays (+0x00)->Get2DA(0x33) (0x0065e030) and C2DA::GetINTEntry(nRow, 6, &nVisualId) (0x00658500).
 * - Returns global status codes g_nEffectHandlerOk (0x006f4e70 = 0) on success or g_nEffectHandlerFail (0x006f4e74 = 1) when preconditions are not met.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = g_nEffectHandlerFail and checks that pTarget, pTarget->AsCreature(), and pEffect are non-null.
 * 2. Fetches pCreature = pTarget->AsCreature(); if m_bActive (+0x588) is non-zero and pEffect->m_nParam (+0xd8) > 0, retrieves 2DA table 0x33 and reads integer column 6 into nVisualId (default 0).
 * 3. If nVisualId > 0, invokes TriggerVisualEffect(nVisualId, pCreature->m_oidSelf, 0, -2, 1, 0, 1) (0x00504c20).
 * 4. Calls pCreature->RemoveEffect(0x23, 1, nRow, 0x40000000) (0x004be030) and returns g_nEffectHandlerOk.
 * 
 * Codegen Notes:
 * Declaring `int nVisualId = 0;` after `Get2DA(0x33)` lets MSVC 7.1 reuse the dead `pTarget` argument slot (`[esp+0x14]`) and schedule the zero-store (`[esp+0x20]`) inside the `GetINTEntry` argument pushes, matching all 72 instructions identically.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_id;

    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
};

extern void TriggerVisualEffect(int nVisualId, CObjectID oidTarget, int nArg3, int nDuration, int nArg5, int nArg6, int nArg7);
extern int g_nEffectHandlerOk;
extern int g_nEffectHandlerFail;

struct C2DA {
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct CTwoDimArrays {
    C2DA* Get2DA(int nTableId);
};

struct CRules {
    CTwoDimArrays* m_pTwoDimArrays; // +0x00
};

extern CRules* g_pRules;

struct CGameEffect {
    uint8_t m_pad00[0xD8];
    int m_nParam; // +0xD8
};

struct CCreature {
    uint8_t m_pad00[0x08];
    CObjectID m_oidSelf; // +0x08
    uint8_t m_pad0C[0x57C];
    int m_bActive;       // +0x588

    void RemoveEffect(int nEffectType, int nSubType, int nParam, int nFlags);
};

struct CGameObject {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CCreature* AsCreature(); // +0x18
};

struct CEffectHandler {
    int OnRemoveVisualStyleEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading);
};

int CEffectHandler::OnRemoveVisualStyleEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading) {
    (void)bLoading;
    int nResult = g_nEffectHandlerFail;
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreature = pTarget->AsCreature();
        if (pCreature->m_bActive != 0) {
            int nRow = pEffect->m_nParam;
            if (nRow > 0) {
                C2DA* p2DA = g_pRules->m_pTwoDimArrays->Get2DA(0x33);
                int nVisualId = 0;
                p2DA->GetINTEntry(nRow, 6, &nVisualId);
                if (nVisualId > 0) {
                    TriggerVisualEffect(nVisualId, pCreature->m_oidSelf, 0, -2, 1, 0, 1);
                }
                pCreature->RemoveEffect(0x23, 1, nRow, 0x40000000);
                return g_nEffectHandlerOk;
            }
        }
    }
    return nResult;
}
