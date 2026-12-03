// Function: je_crt_004cd0e0
// Address:  0x004cd0e0 (537 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:34.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cd0e0
/*
 * Notes:
 * Jade Empire Special Edition ActorObject::sub_004cd0e0 (VA 0x004CD0E0, 537 bytes, 165 instructions, __thiscall, ret 0x10) dispatches either a world/combat action or a status effect based on a 2DA table lookup in table 0xD (13). It takes (int32_t rowIndex, ObjectId targetId, int32_t arg3, int32_t arg4) and immediately returns if arg3 == -1 or arg4 == -1. Next it queries 2DA table 0xD via g_pRules->GetTwoDA()->GetTable(0xd)->GetIntEntry(arg1, col1, &entryType) using a 12-byte block-scoped ExoString local, which establishes MSVC 2003 /EHsc SEH (fs:0x0) unwind states 0 and 1. When entryType == 0, if targetId matches g_nInvalidObjectId it performs a second table 0xD lookup; if that integer is non-zero, targetId is replaced with this->GetDefaultTarget() (returned via hidden sret pointer because ObjectId has user-defined constructors). It then constructs a zero Vector3 (0,0,0) and invokes __cdecl g_DispatchAction(&m_oidSelf, &targetId, arg3, arg4, -1, 1, &zeroPos, 0, 0, 0, 0, 1). When entryType == 1 and this->IsBusy() == 0, it creates an EffectObj via g_pEngine->GetEffectMgr()->CreateEffect(arg3, arg4) ([g_pEngine+0xA0]); if non-null, it sets creator (&this->m_oidSelf at +0x08), writes arg4 to EffectObj+0x1C, computes a boolean flag from g_pEngine->GetRuleChecker()->Check(arg3, arg4) ([g_pEngine+0xAC]) || m_stateTracker.CheckFlag(0x3D) ([this+0x678]), assigns object slots 0 (&targetId) and 1 (&m_oidSelf), calls ApplyEffect(pEffect, 0, 0), and notifies via NotifyApplied(&targetId, arg3, arg4). ABI/codegen rationale: the 0x1C-byte frame holds the 4-byte ObjectId sret temp (-0x28), 12-byte Vector3 (-0x24), and overlapped 12-byte ExoString locals (-0x18) below the 12-byte SEH record (-0x0C). VC7.1 /O2 reuses dead stack parameter homes for entryType (+0x14, arg4 enregistered in ebx) and useDefaultTarget (+0x08, arg1 enregistered in esi). Block-scoped ExoString locals plus inline getters on RulesHolder/EngineGlobal match the exact register allocation and receiver-before-argument evaluation order. Edge cases: sentinel -1 in arg3/arg4, entryType outside {0,1}, busy actor, and null effect allocation all exit cleanly without side effects.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t m_nId;
    ObjectId();
    ObjectId(uint32_t id);
    bool operator==(const ObjectId &other) const { return m_nId == other.m_nId; }
};

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    ExoString(const char *s);
    ~ExoString();
};

struct TwoDATable {
    int32_t GetIntEntry(int32_t row, const ExoString &col, int32_t *outVal);
};

struct TwoDAManager {
    TwoDATable *GetTable(int32_t tableId);
};

struct RulesHolder {
    TwoDAManager *m_pTwoDA;
    TwoDAManager *GetTwoDA() { return m_pTwoDA; }
};

struct EffectObj {
    uint8_t m_pad00[0x1c];
    int32_t m_nParam;

    void SetCreator(const ObjectId *creator);
    void SetFlag(int32_t flag);
    void SetObject(int32_t slot, const ObjectId *objId);
};

struct EffectManager {
    EffectObj *CreateEffect(int32_t arg3, int32_t arg4);
};

struct RuleChecker {
    int32_t Check(int32_t arg3, int32_t arg4);
};

struct EngineGlobal {
    uint8_t m_pad00[0xa0];
    EffectManager *m_pEffectMgr;
    uint8_t m_padA4[0x08];
    RuleChecker *m_pRuleChecker;

    EffectManager *GetEffectMgr() { return m_pEffectMgr; }
    RuleChecker *GetRuleChecker() { return m_pRuleChecker; }
};

struct StateTracker {
    int32_t CheckFlag(int32_t flagId);
};

extern RulesHolder *g_pRules;
extern ObjectId g_nInvalidObjectId;
extern EngineGlobal *g_pEngine;

static inline RulesHolder *GetRules() { return g_pRules; }
static inline EngineGlobal *GetEngine() { return g_pEngine; }



void __cdecl g_DispatchAction(
    const ObjectId *selfId,
    const ObjectId *targetId,
    int32_t arg3,
    int32_t arg4,
    int32_t param5,
    int32_t param6,
    const Vector3 *pos,
    int32_t param8,
    int32_t param9,
    int32_t param10,
    int32_t param11,
    int32_t param12
);

struct ActorObject {
    uint8_t m_pad00[0x08];
    ObjectId m_oidSelf;
    uint8_t m_pad0C[0x66c];
    StateTracker m_stateTracker;

    ObjectId GetDefaultTarget();
    int32_t IsBusy();
    void ApplyEffect(EffectObj *effect, int32_t p2, int32_t p3);
    void NotifyApplied(const ObjectId *targetId, int32_t arg3, int32_t arg4);

    void sub_004cd0e0(int32_t arg1, ObjectId arg2, int32_t arg3, int32_t arg4);
};

void ActorObject::sub_004cd0e0(int32_t arg1, ObjectId arg2, int32_t arg3, int32_t arg4) {
    if (arg3 == -1) {
        return;
    }
    if (arg4 == -1) {
        return;
    }
    int32_t entryType = 0;
    {
        ExoString col1("col1");
        g_pRules->GetTwoDA()->GetTable(0xd)->GetIntEntry(arg1, col1, &entryType);
    }
    if (entryType == 0) {
        if (arg2.m_nId == g_nInvalidObjectId.m_nId) {
            int32_t useDefaultTarget = 0;
            {
                ExoString col2("col2");
                g_pRules->GetTwoDA()->GetTable(0xd)->GetIntEntry(arg1, col2, &useDefaultTarget);
            }
            if (useDefaultTarget != 0) {
                arg2 = GetDefaultTarget();
            }
        }
        Vector3 zeroPos;
        zeroPos.x = 0.0f;
        zeroPos.y = 0.0f;
        zeroPos.z = 0.0f;
        g_DispatchAction(&m_oidSelf, &arg2, arg3, arg4, -1, 1, &zeroPos, 0, 0, 0, 0, 1);
    } else if (entryType == 1) {
        if (IsBusy() == 0) {
            EffectObj *pEffect = g_pEngine->GetEffectMgr()->CreateEffect(arg3, arg4);
            if (pEffect != 0) {
                pEffect->SetCreator(&m_oidSelf);
                pEffect->m_nParam = arg4;
                pEffect->SetFlag(g_pEngine->GetRuleChecker()->Check(arg3, arg4) || m_stateTracker.CheckFlag(0x3d));
                pEffect->SetObject(0, &arg2);
                pEffect->SetObject(1, &m_oidSelf);
                ApplyEffect(pEffect, 0, 0);
                NotifyApplied(&arg2, arg3, arg4);
            }
        }
    }
}
