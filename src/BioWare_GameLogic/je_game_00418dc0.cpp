// Function: je_game_00418dc0
// Address:  0x00418dc0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:11.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418dc0
/*
 * Notes:
 * Purpose: Queries a float render parameter from an entity's nested visual sub-object (called by je_game_00419030 and je_game_0041c4f0), falling back to 0.15f when the entity is not eligible or lacks a render target. Vtable & Struct Offsets: On CEntity (arg1 in ESI), vtable+0x94 (slot 37) checks primary eligibility, vtable+0x18 (slot 6) retrieves CSubObject*, and vtable+0x28 (slot 10) performs a secondary fallback check. CSubObject+0x37c holds CVisualHolder*, CVisualHolder+0x14 holds CInnerData*, and CInnerData+0x28 holds CRenderTarget* (on which je_render_005e1570 is invoked via ECX). ABI & Codegen Rationale: Implemented as a __thiscall member on CGameLogic (1 stack argument, ret 0x4; ECX 'this' is unused). Because GetSubObject() is virtual and its result is not cached across the condition, MSVC emits a second call to vtable+0x18 inside the branch, preserving the exact EAX/EDX register alternation and x87 ST(0) tail call/fld float return. Edge Cases: Short-circuits immediately to return 0.15f if slot 0x94 returns 0, if both slots 0x18 and 0x28 return 0, or if the resolved CRenderTarget* at +0x28 is NULL; intermediate pointers (+0x37c, +0x14) are assumed non-null whenever the guard succeeds.
 */

#include "je_common.h"

class CRenderTarget {
public:
    float GetFloatValue();
};

struct CInnerData {
    uint8_t pad00[0x28];
    CRenderTarget* m_pRenderTarget;
};

struct CVisualHolder {
    uint8_t pad00[0x14];
    CInnerData* m_pInner;
};

struct CSubObject {
    uint8_t pad00[0x37c];
    CVisualHolder* m_pVisual;
};

class CEntity {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual CSubObject* GetSubObject();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int CheckSecondary();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual int CheckPrimary();
};

class CGameLogic {
public:
    float sub_00418dc0(CEntity* pEntity);
};

float CGameLogic::sub_00418dc0(CEntity* pEntity) {
    if (pEntity->CheckPrimary() && (pEntity->GetSubObject() != 0 || pEntity->CheckSecondary())) {
        CRenderTarget* pTarget = pEntity->GetSubObject()->m_pVisual->m_pInner->m_pRenderTarget;
        if (pTarget != 0) {
            return pTarget->GetFloatValue();
        }
    }
    return 0.15f;
}
