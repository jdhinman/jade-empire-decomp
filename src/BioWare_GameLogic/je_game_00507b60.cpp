// Function: je_game_00507b60
// Address:  0x00507b60 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:06:21.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00507b60
/*
 * Notes:
 * CEffectHandler::OnRemoveDispelEffects (0x00507b60, 182 B, BioWare_GameLogic.cpp) is a __thiscall effect-handler callback invoked when a dispel/cleanse effect is applied to a target creature, stripping a fixed set of status effects and flushing timers if effect type 0x2A was active.
 * 
 * Parameters and layout:
 * - pTarget (arg0): CGameObject* exposing virtual AsCreature() at vtable +0x18 (slot 6); CCreature stores CObjectID m_oidSelf at +0x08.
 * - pEffect (arg1): CGameEffect* (null-checked before removing effects).
 * - Global g_nEffectHandlerOk (0x006f4e74 = 1): return status code.
 * - Callees: CCreature::HasEffect (0x004b81f0), CCreature::RemoveEffect (0x004be030), and FlushTimersForObject (0x00505290).
 * 
 * Algorithm and edge cases:
 * - Guards pTarget != NULL, pTarget->AsCreature() != NULL, and pEffect != NULL; if any check fails, jumps straight to returning g_nEffectHandlerOk.
 * - Calls pTarget->AsCreature() to obtain pCreature. If pCreature->HasEffect(0x2A) is true, removes effect 0x2A (subtype 0, creator -1, flags 0x40000000) and calls FlushTimersForObject(pCreature->m_oidSelf) passing CObjectID by value.
 * - Unconditionally removes effect types 0x1D, 0x01, 0x05, and 0x54 with arguments (0, -1, 0x40000000), then returns g_nEffectHandlerOk.
 * 
 * Compiler codegen:
 * - Defining CObjectID's copy constructor with a self-assignment guard (if (this != &rhs) m_id = rhs.m_id) reproduces the inline cmp ecx, eax sequence on the pushed argument slot across all 62 instructions with zero stack frame (ret 0x8).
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

extern void FlushTimersForObject(CObjectID oidTarget);
extern int g_nEffectHandlerOk;

struct CCreature {
    uint8_t m_pad00[0x8];
    CObjectID m_oidSelf; // +0x08

    int HasEffect(int nEffectType);
    void RemoveEffect(int nEffectType, int nSubType, int nCreator, int nFlags);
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

struct CGameEffect;

struct CEffectHandler {
    int OnRemoveDispelEffects(CGameObject* pTarget, CGameEffect* pEffect);
};

int CEffectHandler::OnRemoveDispelEffects(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreature = pTarget->AsCreature();
        if (pCreature->HasEffect(0x2A)) {
            pCreature->RemoveEffect(0x2A, 0, -1, 0x40000000);
            FlushTimersForObject(pCreature->m_oidSelf);
        }
        pCreature->RemoveEffect(0x1D, 0, -1, 0x40000000);
        pCreature->RemoveEffect(0x1, 0, -1, 0x40000000);
        pCreature->RemoveEffect(0x5, 0, -1, 0x40000000);
        pCreature->RemoveEffect(0x54, 0, -1, 0x40000000);
    }
    return g_nEffectHandlerOk;
}
