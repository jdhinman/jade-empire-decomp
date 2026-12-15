// Function: je_game_004478f0
// Address:  0x004478f0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:42:52.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004478f0
/*
 * Notes:
 * CGameObject::VisualEffect_Destroy(uint32_t nEffectId) is a __thiscall method from cgameobject.h (line 309 / 0x135) in the Aurora game object subsystem. It destroys an active visual effect on a CGameObject by delegating to its visual effect data component.
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> ESI): CGameObject* instance.
 * - nEffectId (stack arg +0x4, ret 0x4): 32-bit visual effect identifier forwarded to CVisualEffectData::Destroy (0x004e4360).
 * - CGameObject vtable +0x84 (slot 33): virtual CVisualEffectData* GetVisualEffectData(), returning NULL if the subclass has no visual effect data.
 * - g_pExoBase (0x0076c588) +0x08: CExoDebug* m_pExoDebug, used for CExoDebug::Assert (0x006531f0).
 * 
 * Behavior & Edge Cases:
 * 1. Calls virtual this->GetVisualEffectData().
 * 2. If NULL, calls g_pExoBase->m_pExoDebug->Assert(0x135, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::VisualEffect_Destroy() Object does not have visual effect data").
 * 3. Calls this->GetVisualEffectData()->Destroy(nEffectId) unconditionally (no early return after the assert).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) preserves this in ESI, pushes nEffectId via EDX before the second virtual GetVisualEffectData() call, moves the returned pointer into ECX for CVisualEffectData::Destroy, and exits with pop esi; ret 0x4.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CVisualEffectData {
public:
    void Destroy(uint32_t nEffectId);
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual CVisualEffectData* GetVisualEffectData() = 0; // vtable + 0x84 (index 33)

    void VisualEffect_Destroy(uint32_t nEffectId);
};

void CGameObject::VisualEffect_Destroy(uint32_t nEffectId) {
    if (GetVisualEffectData() == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x135,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::VisualEffect_Destroy() Object does not have visual effect data");
    }
    GetVisualEffectData()->Destroy(nEffectId);
}
