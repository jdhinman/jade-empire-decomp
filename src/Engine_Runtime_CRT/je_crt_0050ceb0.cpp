// Function: je_crt_0050ceb0
// Address:  0x0050ceb0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:07:27.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050ceb0
/*
 * Notes:
 * Property setter handler (`CPropertyHandler::SetCreatureScaleProperty`) that validates a target game object as a creature via virtual cast slot 6 (`vtable + 0x18`) and updates its float property at offset `+0x4a8` from a parameter object.
 * 
 * Parameters & Globals:
 * - `pObject` (`[esp+0x4]`): target `CGameObjectBase*` queried via virtual slot 6 (`AsCreature`, `vtable + 0x18`).
 * - `pParam` (`[esp+0x8]`): optional `CPropertyParam*` supplying the new floating-point value via `GetFloat(0)`.
 * - `nFlags` (`[esp+0xc]`): unused context/flags parameter (callee-cleaned via `ret 0xc`).
 * - `g_nPropertyCommandSuccess`: global `int` return code (`1`) returned on all paths.
 * 
 * Algorithm & Edge Cases:
 * - Checks `pObject != NULL` and `pObject->AsCreature() != NULL`; if either is null, skips mutation and returns `g_nPropertyCommandSuccess`.
 * - If `pParam != NULL`, resolves `CCreatureObject* pCreature = pObject->AsCreature()` again, calls `pParam->GetFloat(0)`, and stores the returned x87 `ST(0)` float into `pCreature->m_fScaleValue` at offset `+0x4a8`.
 * - Always returns `g_nPropertyCommandSuccess` whether or not the property was updated.
 * 
 * Compiler Codegen:
 * - Storing `pObject->AsCreature()` into a local `CCreatureObject*` forces MSVC 7.1 to evaluate `AsCreature()` before `pParam->GetFloat(0)`, keeping the pointer in `esi` across the call and emitting `fstp DWORD PTR [esi+0x4a8]` directly without spilling `ST(0)`. MSVC also shrink-wraps `push edi`/`pop edi` around the inner `pParam` block, producing two distinct `ret 0xc` epilogues.
 */

#include "je_common.h"

extern int g_nPropertyCommandSuccess;

class CPropertyParam {
public:
    float GetFloat(int nIndex);
};

class CCreatureObject {
public:
    unsigned char m_pad00[0x4a8];
    float m_fScaleValue; // +0x4a8
};

class CGameObjectBase {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual CCreatureObject* AsCreature() { return 0; }
};

class CPropertyHandler {
public:
    int SetCreatureScaleProperty(CGameObjectBase* pObject, CPropertyParam* pParam, int nFlags);
};

int CPropertyHandler::SetCreatureScaleProperty(CGameObjectBase* pObject, CPropertyParam* pParam, int nFlags) {
    if (pObject != 0 && pObject->AsCreature() != 0) {
        if (pParam != 0) {
            CCreatureObject* pCreature = pObject->AsCreature();
            pCreature->m_fScaleValue = pParam->GetFloat(0);
        }
    }
    return g_nPropertyCommandSuccess;
}
