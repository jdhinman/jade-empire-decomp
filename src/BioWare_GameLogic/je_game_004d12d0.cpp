// Function: je_game_004d12d0
// Address:  0x004d12d0 (521 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:05:58.195Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d12d0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall AI action handler (VA 0x004D12D0, 521 bytes, ret 0x4, 0x1c local frame) that orients/turns a Creature actor toward a target object specified by an ActionNode parameter block. Key struct layouts: ActionNode stores the target object ID at +0x34, an orientation parameter at +0x38, and a first-run flag at +0x3c; GameApp holds the ObjectManager pointer at +0xa0; Creature has a vtable whose slot +0xcc returns an AnimController (vtable slot +0x0c takes layer index 0xff and returns an AnimLayer with stop/reset at vtable slot +0x54) and a 16-bit animation/state word at +0x770 (checked against sentinel 0xffff). Behavior and edge cases: immediately fails (g_nActionFailed) if HasState(9) or HasState(8) is active, if the target object lookup via ObjectManager::GetCreatureById(&oid) returns null, or if target->GetArea() != this->GetArea(). Computes the 2D XY displacement (z = 0.0f) between target and self positions; if Vec3Length(&delta) is below the distance threshold, returns g_nActionComplete immediately without turning. On the first tick (firstRun != 0), normalizes delta via __cdecl Vec3Normalize (sret reusing the dead targetPos slot at [esp+0x14]) and invokes StartOrient(dir, 0, param38, 15.0f); if StartOrient returns 0, stops animation layer 0xff (returning g_nActionComplete if controller or layer is null), then clears ActionNode+0x3c to 0 and returns g_nActionInProgress. On subsequent ticks, returns g_nActionComplete if HasState(0x2c) is clear, returns g_nActionInProgress if m_wAnimState == 0xffff, and otherwise stops layer 0xff and returns g_nActionInProgress. ABI/codegen notes: reusing the address-taken local `oid` for `pTarget->GetArea()` keeps it in the dead parameter slot [esp+0x30] so `param38` claims `ebp` (avoiding a 4-byte spill), fetching `g_pGameApp->m_pObjectManager` between `firstRun` and `param38` schedules `edx` for `g_pGameApp` and `eax` for `&oid`, and the inlined `SetVec3` helper evaluates `dy` before `dx` on the x87 stack to match L47-L55 instruction-for-instruction.
 */

#include "je_common.h"

struct AnimLayer {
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
    virtual void StopLayer();
};

struct AnimController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual AnimLayer *GetLayer(int32_t index);
};

inline void SetVec3(Vector3 &v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

struct ActionNode {
    uint8_t m_pad00[0x34];
    uint32_t m_oidTarget;
    uint32_t m_param38;
    int32_t m_nFirstRun;
};

struct Creature;

struct ObjectManager {
    Creature *GetCreatureById(const uint32_t *oid);
};

struct GameApp {
    uint8_t m_pad00[0xa0];
    ObjectManager *m_pObjectManager;
};

extern GameApp *g_pGameApp;
extern uint32_t g_nActionFailed;
extern uint32_t g_nActionComplete;
extern uint32_t g_nActionInProgress;

extern "C" float __cdecl Vec3Length(const Vector3 *v);
extern "C" Vector3 __cdecl Vec3Normalize(const Vector3 *v);

struct Creature {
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
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual AnimController *GetAnimController();

    uint8_t m_pad04[0x76c];
    uint16_t m_wAnimState;

    int32_t HasState(int32_t state);
    uint32_t GetArea();
    const Vector3 &GetPosition();
    int32_t StartOrient(Vector3 dir, int32_t flags, uint32_t param, float rate);

    uint32_t sub_004d12d0(ActionNode *pAction);
};

uint32_t Creature::sub_004d12d0(ActionNode *pAction) {
    if (!HasState(9) && !HasState(8)) {
        uint32_t oid = pAction->m_oidTarget;
        int32_t firstRun = pAction->m_nFirstRun;
        ObjectManager *pMgr = g_pGameApp->m_pObjectManager;
        uint32_t param38 = pAction->m_param38;
        Creature *pTarget = pMgr->GetCreatureById(&oid);
        if (pTarget) {
            oid = pTarget->GetArea();
            if (oid == GetArea()) {
                Vector3 targetPos = pTarget->GetPosition();
                const Vector3 &myPos = GetPosition();
                Vector3 delta;
                SetVec3(delta, targetPos.x - myPos.x, targetPos.y - myPos.y, 0.0f);

                if (Vec3Length(&delta) < 0.01f) {
                    return g_nActionComplete;
                }

                if (firstRun != 0) {
                    if (!StartOrient(Vec3Normalize(&delta), 0, param38, 15.0f)) {
                        if (!GetAnimController() || !GetAnimController()->GetLayer(0xff)) {
                            return g_nActionComplete;
                        }
                        GetAnimController()->GetLayer(0xff)->StopLayer();
                    }
                    pAction->m_nFirstRun = 0;
                    return g_nActionInProgress;
                } else {
                    if (!HasState(0x2c)) {
                        return g_nActionComplete;
                    }
                    if (m_wAnimState == 0xffff) {
                        return g_nActionInProgress;
                    }
                    if (!GetAnimController() || !GetAnimController()->GetLayer(0xff)) {
                        return g_nActionComplete;
                    }
                    GetAnimController()->GetLayer(0xff)->StopLayer();
                    return g_nActionInProgress;
                }
            }
        }
    }
    return g_nActionFailed;
}
