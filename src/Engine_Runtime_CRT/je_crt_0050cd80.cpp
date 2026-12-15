// Function: je_crt_0050cd80
// Address:  0x0050cd80 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:07:48.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cd80
/*
 * Notes:
 * Role & Subsystem:
 * CServerEffectListHandler::OnEffectAppliedCreatureModifier is an effect-application callback registered in the Aurora/Odyssey server effect list handler table (alongside sibling creature float/boolean effect callbacks in the same translation unit). It applies a single floating-point modifier from a CGameEffect onto a target CGameCreature instance.
 * 
 * Parameters & Layout:
 * - this (ECX, unused): CServerEffectListHandler instance (__thiscall, callee-cleaned 0xC bytes).
 * - pObject ([esp+0x4] before prologue): CGameObject* target object; vtable slot +0x18 (AsCreature) returns a CGameCreature* or NULL if the object is not a creature.
 * - pEffect ([esp+0x8] before prologue): CGameEffect* effect payload; calls CGameEffect::GetFloat(0) (which reads m_fFloat[0] at CGameEffect+0x58 after bounds-checking 0 <= index < 4).
 * - bLoadingGame ([esp+0xC] before prologue): unused save-load flag standard across effect handler callbacks.
 * - CGameCreature+0x49C (m_fEffectFloatModifier): float field overwritten directly with the effect's float parameter 0.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null pObject and non-creature objects via pObject->AsCreature().
 * 2. When pEffect is non-null, re-fetches pCreature via pObject->AsCreature(), invokes pEffect->GetFloat(0), and stores the x87 ST(0) result into pCreature->m_fEffectFloatModifier (+0x49C).
 * 3. Always returns the global effect handler result integer (g_nEffectHandlerSuccess, initialized to 1).
 * 
 * Compiler Codegen Notes:
 * Writing nested positive if-guards with a single trailing return and binding CGameCreature* pCreature in a separate statement before pEffect->GetFloat(0) triggers MSVC 7.1 shrink-wrapping of push edi/pop edi around the inner pEffect branch and emits the dual epilogue (with and without pop edi) with direct fstp DWORD PTR [esi+0x49C].
 */

#include "je_common.h"

struct CGameCreature {
    unsigned char m_pad000[0x49c];
    float m_fEffectFloatModifier;
};

class CGameObject {
public:
    virtual void Destructor();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameCreature* AsCreature();
};

class CGameEffect {
public:
    float GetFloat(int nIndex);
};

extern int g_nEffectHandlerSuccess;

class CServerEffectListHandler {
public:
    int OnEffectAppliedCreatureModifier(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CServerEffectListHandler::OnEffectAppliedCreatureModifier(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    (void)bLoadingGame;
    if (pObject && pObject->AsCreature()) {
        if (pEffect) {
            CGameCreature* pCreature = pObject->AsCreature();
            pCreature->m_fEffectFloatModifier = pEffect->GetFloat(0);
        }
    }
    return g_nEffectHandlerSuccess;
}
