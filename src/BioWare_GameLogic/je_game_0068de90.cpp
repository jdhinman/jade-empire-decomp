// Function: je_game_0068de90
// Address:  0x0068de90 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:29.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068de90
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall entity update method (VA 0x0068DE90, 139 bytes, 1 stack arg, ret 0x4, 0x18-byte local stack frame). Purpose: forwards its 32-bit update parameter to the base update method (je_game_00685b00), then updates target tracking on the entity's visual controller if both this entity and its tracked target are in an active state (1, 2, or 4). Struct offsets on GameEntity: +0x04 (`m_nState`, int32_t active-state enum checked against 1, 2, and 4), +0x10 (`m_pVisual`, pointer to a polymorphic visual/controller object whose vtable slot 39 at +0x9c takes a 12-byte Vector3 by value and returns a 12-byte Vector3 by value), and +0xD4 (`m_pTarget`, pointer to another GameEntity). ABI and codegen rationale: the 0x18-byte frame holds two 12-byte Vector3 return-value temporaries (`[esp+0x8]` for `m_pTarget->je_game_00685c00()` and `[esp+0x14]` / `[esp+0x20]` after `sub esp, 0xc` for the discarded return value of vtable slot +0x9c). Extracting `IsActiveState()` as an inline `bool` helper with early returns matches MSVC .NET 2003's branch inversion so `cmp eax, 4; jne` branches to the `m_pTarget = 0` cleanup block while the active-target path falls straight through. Edge cases: if `this` is not in states {1, 2, 4} or `m_pTarget` is null, `m_pTarget` is left untouched; if `m_pTarget` is non-null but no longer in states {1, 2, 4}, `m_pTarget` at +0xD4 is cleared to null.
 */

#include "je_common.h"

struct VisualController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual Vector3 LookAtPosition(Vector3 pos);
};

struct GameEntity {
    uint32_t m_nField00;
    int32_t m_nState;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    VisualController *m_pVisual;
    uint8_t m_aPad14[0xc0];
    GameEntity *m_pTarget;

    void UpdateBase(int32_t arg);
    Vector3 GetWorldPosition();
    bool IsActiveState() const {
        return m_nState == 1 || m_nState == 2 || m_nState == 4;
    }
    void sub_0068de90(int32_t arg);
};

void GameEntity::sub_0068de90(int32_t arg) {
    UpdateBase(arg);
    if (!IsActiveState()) {
        return;
    }
    if (m_pTarget == 0) {
        return;
    }
    if (m_pTarget->IsActiveState()) {
        m_pVisual->LookAtPosition(m_pTarget->GetWorldPosition());
    } else {
        m_pTarget = 0;
    }
}
