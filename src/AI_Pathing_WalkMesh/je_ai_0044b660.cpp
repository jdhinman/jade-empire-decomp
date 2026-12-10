// Function: je_ai_0044b660
// Address:  0x0044b660 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:43:22.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b660
/*
 * Notes:
 * CCombatStyles::ActivateBlocking (AI_Pathing_WalkMesh.cpp, 0x0044b660, 297 bytes) initiates a defensive blocking stance for a creature under the given combat style, guarding against recursive re-entry, verifying blocking eligibility, cancelling active combat movement if necessary, and submitting a 64-byte SCombatBlockAction descriptor to the creature's combat state.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCombatStyles* manager with re-entrancy guard m_bActivatingBlock at +0x78.
 * - nStyleId (int32_t): active combat style identifier.
 * - pCreature (CCreatureActor*): target creature; triggers assert at .\ccombatstyles.cpp line 0x74D ("Activate Blocking on a NULL creature") if NULL.
 *   - vtable +0x11C: virtual uint32_t GetBlockAnimId().
 *   - vtable +0x124: virtual uint8_t GetWeaponType().
 *   - +0x358: m_pCombatState (CCombatState*) with m_nField0C (+0x0C), m_nField10 (+0x10), CancelActiveMove(1), and EnqueueBlockAction(&action).
 * - SCombatBlockAction (0x40 bytes): default-initialized with style/type = -1, speedScale = 1.0f, field1C = 1, rest 0; populated with m_nStyleId = nStyleId, m_nActionType = 0, m_nAnimId, m_nWeaponType, m_nBlockMode (+0x20) = 2, m_nField24 (+0x24) = 1, m_nField2C (+0x2C) = 0, m_nField30 (+0x30) = 1, and m_fBlendTime (+0x34) = 0.5f.
 * 
 * Algorithm & Side Effects:
 * Returns immediately if m_bActivatingBlock is non-zero. Sets m_bActivatingBlock = 1, constructs action, asserts pCreature != NULL, skips if creature has conditions 0x1B, 7, or 0x32, cancels any active combat move if m_nField0C or m_nField10 is set, populates and enqueues the block action, and clears m_bActivatingBlock = 0 before returning.
 * 
 * Compiler Codegen Notes:
 * Inlining SCombatBlockAction's default constructor lets MSVC 7.1 (/O2) cache 0 in ebx and 1 in ebp across the entire 0x40-byte stack initialization and subsequent action setup, matching all 86 instructions with zero stack delta.
 */

#include "je_common.h"

struct SCombatBlockAction {
    int32_t m_nStyleId;
    int32_t m_nActionType;
    uint32_t m_nAnimId;
    uint8_t m_nWeaponType;
    float m_fSpeedScale;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nBlockMode;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2C;
    uint32_t m_nField30;
    float m_fBlendTime;
    uint32_t m_nField38;
    uint32_t m_nField3C;

    SCombatBlockAction() {
        m_nStyleId = -1;
        m_nActionType = -1;
        m_nAnimId = 0;
        m_nWeaponType = 0;
        m_fSpeedScale = 1.0f;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 1;
        m_nBlockMode = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2C = 0;
        m_nField30 = 0;
        m_fBlendTime = 0.0f;
        m_nField38 = 0;
        m_nField3C = 0;
    }
};

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CCombatState {
public:
    uint8_t m_pad00[0x0C];
    int32_t m_nField0C;
    int32_t m_nField10;

    void CancelActiveMove(int32_t bImmediate);
    void EnqueueBlockAction(SCombatBlockAction* pAction);
};

class CCreatureActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual void V38() {} virtual void V39() {} virtual void V3A() {} virtual void V3B() {}
    virtual void V3C() {} virtual void V3D() {} virtual void V3E() {} virtual void V3F() {}
    virtual void V40() {} virtual void V41() {} virtual void V42() {} virtual void V43() {}
    virtual void V44() {} virtual void V45() {} virtual void V46() {}
    virtual uint32_t GetBlockAnimId() { return 0; }
    virtual void V48() {}
    virtual uint8_t GetWeaponType() { return 0; }

    uint8_t m_pad04[0x354];
    CCombatState* m_pCombatState;

    int32_t HasCondition(int32_t nConditionId);
};

class CCombatStyles {
public:
    uint8_t m_pad00[0x78];
    int32_t m_bActivatingBlock;

    void ActivateBlocking(int32_t nStyleId, CCreatureActor* pCreature);
};

void CCombatStyles::ActivateBlocking(int32_t nStyleId, CCreatureActor* pCreature) {
    if (m_bActivatingBlock) {
        return;
    }

    m_bActivatingBlock = 1;
    SCombatBlockAction action;

    if (!pCreature) {
        g_pExoBase->m_pDebug->AssertFailed(0x74D, ".\\ccombatstyles.cpp", "Activate Blocking on a NULL creature");
    }

    if (!pCreature->HasCondition(0x1B) && !pCreature->HasCondition(7) && !pCreature->HasCondition(0x32)) {
        if (pCreature->m_pCombatState->m_nField0C || pCreature->m_pCombatState->m_nField10) {
            pCreature->m_pCombatState->CancelActiveMove(1);
        }

        action.m_nStyleId = nStyleId;
        action.m_nActionType = 0;
        action.m_nAnimId = pCreature->GetBlockAnimId();
        action.m_nWeaponType = pCreature->GetWeaponType();
        action.m_nField2C = 0;
        action.m_nField24 = 1;
        action.m_nField30 = 1;
        action.m_nBlockMode = 2;
        action.m_fBlendTime = 0.5f;
        pCreature->m_pCombatState->EnqueueBlockAction(&action);
    }

    m_bActivatingBlock = 0;
}
