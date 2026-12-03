// Function: je_game_004d2ff0
// Address:  0x004d2ff0 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:48.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d2ff0
/*
 * Notes:
 * CNWSCreature::sub_004d2ff0 (__thiscall, 1 stack arg, ret 0x4, 0x1c-byte local frame) is a Jade Empire AI action handler (BioWare_GameLogic.cpp) that resolves a target object from a queued action node and schedules follow-up movement and interaction actions on the creature.
 * 
 * Struct Offsets & Vtable Layout:
 * - CActionNode (param 1): +0x34 uint32_t m_nTargetId (param 0, object ID), +0x38 int32_t m_bRun (param 1, run flag), +0x3c float m_fRange (optional param 2, default 0.0f when m_nParamCount < 3), +0x40 int32_t m_nExtra (optional param 3, default 0 when m_nParamCount < 4), +0x66 uint16_t m_nParamCount.
 * - CAppManager (global pointer): +0xa0 CServerExoApp* m_pServerExoApp.
 * - CServerExoApp: +0x1ec uint32_t m_nCutsceneCount (checked unsigned <= 0); member je_game_00461950 looks up CGameObject* by const CObjectId*.
 * - CGameObject vtable +0x18: AsNWSObject() returning CNWSObject* (m_vPosition Vector3 at +0x44).
 * - CNWSCreature vtable +0x28: AsCreature() check; vtable +0x7c: GetActionQueue() returning the object owning je_ai_004da670 (AddAction, 26 stack args: actionId, groupId, and 12 (type, ptr) pairs).
 * 
 * Behavior & Queued Actions:
 * After validating pObj and pObj->AsNWSObject() (returning the failure status global otherwise), the function reads target position vPos (+0x44). If AsCreature() is non-null and either AsCreature() fails or m_nCutsceneCount == 0, it returns success early without queuing actions. Otherwise it guards each GetActionQueue()->AddAction call with a null check and queues: (1) action 0x1e, group 0xffff with (OBJ targetId, INT bRun, FLOAT fRange, INT nExtra); (2) action 0x0e, group 0xfffe with (FLOAT 1.0f, INT 0x7fffffff); (3) action 0x08, group 0xfffe with (OBJ targetId, INT bRun, FLOAT fMoveRange, FLOAT fRange, INT 1). Finally it calls je_game_004d1090 (AddMoveToPointAction) with group 0xfffe, vPos by value, targetId, bRun, fMoveRange, timeout 15.0f, -1, -1.
 * 
 * ABI & Codegen Notes:
 * Using out-reference parameter extraction helpers on CActionNode matches MSVC .NET 2003 stack coloring so bRun reuses the dead pNode parameter slot (+0x8) while fRange lands at -0x1c. Passing a 4-byte CObjectId by value into CServerExoApp::GetGameObject(CObjectId) places the temporary at -0xc (reused by nMaxVal = 0x7fffffff inside the pObj/AsNWSObject block) and reproduces the exact load/store interleaving before je_game_00461950.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

struct CActionNode {
    uint8_t m_pad00[0x34];
    uint32_t m_nTargetId;
    int32_t m_bRun;
    float m_fRange;
    int32_t m_nExtra;
    uint8_t m_pad44[0x22];
    uint16_t m_nParamCount;

    void GetParam0(uint32_t& out) { out = m_nTargetId; }
    void GetParam1(int32_t& out) { out = m_bRun; }
    void GetParam2(float& out) { if (m_nParamCount >= 3) out = m_fRange; }
    void GetParam3(int32_t& out) { if (m_nParamCount >= 4) out = m_nExtra; }
};

struct CNWSObject {
    uint8_t m_pad00[0x44];
    Vector3 m_vPosition;
};

struct CGameObject {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual CNWSObject* AsNWSObject();
};

struct CServerExoApp {
    uint8_t m_pad00[0x1ec];
    uint32_t m_nCutsceneCount;
    CGameObject* GetGameObjectById(const CObjectId* pId);
    CGameObject* GetGameObject(CObjectId id) { return GetGameObjectById(&id); }
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nActionSuccess;
extern uint32_t g_nActionFail;

struct CActionQueue {
    void AddAction(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t t1 = 0, void* p1 = 0,
        uint32_t t2 = 0, void* p2 = 0,
        uint32_t t3 = 0, void* p3 = 0,
        uint32_t t4 = 0, void* p4 = 0,
        uint32_t t5 = 0, void* p5 = 0,
        uint32_t t6 = 0, void* p6 = 0,
        uint32_t t7 = 0, void* p7 = 0,
        uint32_t t8 = 0, void* p8 = 0,
        uint32_t t9 = 0, void* p9 = 0,
        uint32_t t10 = 0, void* p10 = 0,
        uint32_t t11 = 0, void* p11 = 0,
        uint32_t t12 = 0, void* p12 = 0
    );
};

struct CNWSCreature {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void* AsCreature();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3c();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4c();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5c();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68();
    virtual void vfunc_6c();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual CActionQueue* GetActionQueue();

    void AddMoveToPointAction(
        uint16_t nGroupId,
        Vector3 vPos,
        uint32_t nTargetId,
        int32_t bRun,
        float fRange,
        float fTimeout,
        int32_t nArg7,
        int32_t nArg8
    );

    uint32_t sub_004d2ff0(CActionNode* pNode);
};

uint32_t CNWSCreature::sub_004d2ff0(CActionNode* pNode) {
    uint32_t nTargetId;
    int32_t bRun;
    int32_t nOne = 1;
    float fRange = 0.0f;
    int32_t nExtra = 0;
    float fOne = 1.0f;

    pNode->GetParam0(nTargetId);
    pNode->GetParam1(bRun);
    pNode->GetParam2(fRange);
    float fMoveRange = fRange;
    pNode->GetParam3(nExtra);

    CGameObject* pObj = g_pAppManager->m_pServerExoApp->GetGameObject(nTargetId);
    if (pObj && pObj->AsNWSObject()) {
        Vector3 vPos = pObj->AsNWSObject()->m_vPosition;
        int32_t nMaxVal = 0x7fffffff;

        if (AsCreature() != 0 && (!AsCreature() || g_pAppManager->m_pServerExoApp->m_nCutsceneCount <= 0)) {
            return g_nActionSuccess;
        }

        if (GetActionQueue() != 0) {
            GetActionQueue()->AddAction(0x1e, 0xffff, 3, &nTargetId, 1, &bRun, 2, &fRange, 1, &nExtra);
        }
        if (GetActionQueue() != 0) {
            GetActionQueue()->AddAction(0xe, 0xfffe, 2, &fOne, 1, &nMaxVal);
        }
        if (GetActionQueue() != 0) {
            GetActionQueue()->AddAction(0x8, 0xfffe, 3, &nTargetId, 1, &bRun, 2, &fMoveRange, 2, &fRange, 1, &nOne);
        }

        AddMoveToPointAction(0xfffe, vPos, nTargetId, bRun, fMoveRange, 15.0f, -1, -1);
        return g_nActionSuccess;
    }
    return g_nActionFail;
}
