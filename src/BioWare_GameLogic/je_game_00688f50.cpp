// Function: je_game_00688f50
// Address:  0x00688f50 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:00.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688f50
/*
 * Notes:
 * Purpose: Adjusts the Y coordinate of an entity's sub-object position by fDeltaY, applying the updated Vector3 back to the sub-object whenever the parent object's state is not equal to 1. Struct offsets: On this (GameEntity, passed in ECX and saved in ESI), offset +0x04 holds an int32 state flag (m_nState, compared against 1) and offset +0x10 holds a pointer to a polymorphic sub-object (SubObj* m_pObj). On SubObj's vtable, slot 39 (+0x9c) is a method taking a 12-byte Vector3 by value and returning a 12-byte Vector3 by value, and slot 43 (+0xac) returns a 12-byte Vector3 by value. ABI/codegen rationale: Both Vector3-returning virtual methods use MSVC __thiscall hidden-return-buffer convention (caller passes &retSlot as the first stack argument, callee cleans stack), accounting for the 0x18 local frame (12 bytes for pos at [esp+0x4] and 12 bytes for the ignored return temporary of vtable+0x9c at [esp+0x10]). Under /O2, MSVC interleaves the state comparison (cmp DWORD PTR [esi+0x4], 1) between fld and fadd for x87 latency scheduling, and copies the 12-byte Vector3 argument using esi/edx after sub esp, 0xc. Edge cases: pos.y += fDeltaY executes unconditionally on the local copy before the state branch; when m_nState == 1, the setter call at vtable +0x9c is skipped and the modified local vector is discarded.
 */

#include "je_common.h"

struct SubObj {
    virtual void v00() {}
    virtual void v04() {}
    virtual void v08() {}
    virtual void v0c() {}
    virtual void v10() {}
    virtual void v14() {}
    virtual void v18() {}
    virtual void v1c() {}
    virtual void v20() {}
    virtual void v24() {}
    virtual void v28() {}
    virtual void v2c() {}
    virtual void v30() {}
    virtual void v34() {}
    virtual void v38() {}
    virtual void v3c() {}
    virtual void v40() {}
    virtual void v44() {}
    virtual void v48() {}
    virtual void v4c() {}
    virtual void v50() {}
    virtual void v54() {}
    virtual void v58() {}
    virtual void v5c() {}
    virtual void v60() {}
    virtual void v64() {}
    virtual void v68() {}
    virtual void v6c() {}
    virtual void v70() {}
    virtual void v74() {}
    virtual void v78() {}
    virtual void v7c() {}
    virtual void v80() {}
    virtual void v84() {}
    virtual void v88() {}
    virtual void v8c() {}
    virtual void v90() {}
    virtual void v94() {}
    virtual void v98() {}
    virtual Vector3 SetPosition(Vector3 pos) = 0;
    virtual void va0() {}
    virtual void va4() {}
    virtual void va8() {}
    virtual Vector3 GetPosition() = 0;
};

struct GameEntity {
    void* vftable;
    int32_t m_nState;
    int32_t m_unk08;
    int32_t m_unk0c;
    SubObj* m_pObj;

    void sub_00688f50(float fDeltaY);
};

void GameEntity::sub_00688f50(float fDeltaY) {
    Vector3 pos = m_pObj->GetPosition();
    pos.y += fDeltaY;
    if (m_nState != 1) {
        m_pObj->SetPosition(pos);
    }
}
