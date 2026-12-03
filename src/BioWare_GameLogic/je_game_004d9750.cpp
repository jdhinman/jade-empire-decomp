// Function: je_game_004d9750
// Address:  0x004d9750 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:40.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d9750
/*
 * Notes:
 * Purpose: ActionController::sub_004d9750 (__thiscall, 1 stack arg, ret 0x4) processes an ActionPayload for an entity action controller in BioWare_GameLogic.cpp. It first queries m_owner's virtual method at vtable+0xa4 (slot 41). If that returns 1, it calls ResetTarget (je_game_004d95c0) with the global invalid object ID and returns 3 without dereferencing the payload. Otherwise it reads payload->m_value (+0x34) and compares m_targetId (+0x78) against m_owner->m_objectId (+0x08). For self-targeting, it clamps m_value to >= 0 via (value > 0) ? value : 0, stores it at this+0x90, and returns 2. For remote targets, it looks up m_targetId through g_appManager->m_registry (+0xa0) via je_game_00461950; if non-null, it invokes je_game_00479df0(value) on the resolved target, then returns 2. Struct offsets: ActionController (+0x00 m_owner, +0x78 m_targetId, +0x90 m_clampedValue); GameObject (vtable+0xa4 GetMode, +0x08 m_objectId); ActionPayload (+0x34 m_value); AppManager (+0xa0 m_registry). ABI/Codegen: MSVC .NET 2003 (/O2 /Ob2 /Oy) shrink-wraps push/pop edi past the early return, lowers (value > 0) ? value : 0 branchlessly (xor/test/setle/sub/and), and coalesces the inlined Lookup(uint32_t id) parameter passed by const-ref to FindById into the dead parameter slot [esp+0xc] with zero extra stack allocation. Edge cases: null payload is safe only when GetMode()==1; negative values clamp to 0 on self-target but are forwarded unmodified to remote targets; missing remote targets (null lookup) safely no-op and return 2.
 */

#include "je_common.h"

struct GameObject {
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40();
    virtual int32_t GetMode();

    uint32_t m_pad04;
    uint32_t m_objectId;
};

struct TargetEntity {
    void ApplyValue(int32_t value);
};

struct ObjectRegistry {
    TargetEntity* FindById(const uint32_t& id);
    TargetEntity* Lookup(uint32_t id) { return FindById(id); }
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    ObjectRegistry* m_registry;
};

struct ActionPayload {
    uint8_t m_pad00[0x34];
    int32_t m_value;
};

extern uint32_t g_invalidObjectId;
extern AppManager* g_appManager;

struct ActionController {
    GameObject* m_owner;
    uint8_t m_pad04[0x74];
    uint32_t m_targetId;
    uint8_t m_pad7c[0x14];
    int32_t m_clampedValue;

    void ResetTarget(uint32_t invalidId);
    int32_t sub_004d9750(ActionPayload* payload);
};

int32_t ActionController::sub_004d9750(ActionPayload* payload) {
    if (m_owner->GetMode() == 1) {
        ResetTarget(g_invalidObjectId);
        return 3;
    }
    int32_t value = payload->m_value;
    if (m_targetId == m_owner->m_objectId) {
        m_clampedValue = (value > 0) ? value : 0;
    } else {
        TargetEntity* target = g_appManager->m_registry->Lookup(m_targetId);
        if (target != 0) {
            target->ApplyValue(value);
        }
    }
    return 2;
}
