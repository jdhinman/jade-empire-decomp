// Function: je_game_005087c0
// Address:  0x005087c0 (600 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:10:53.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005087c0
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall creature combat/action handler (VA 0x005087C0, 600 bytes, 3 stack arguments with ret 0xC; third argument unused). Validates that arg1 (GameObject*) is non-null and casts via vtable +0x18 (AsCreature). Guard checks require either CheckConditionA() != 0 or ActionPayload::m_nParamEC (+0xEC) != 0, bit 0x20 cleared in Creature::m_bFlags04 (+0x04), Creature::m_nState4C8 (+0x4C8) <= 0, and CheckConditionB() == 0; otherwise returns g_nFailResult (cached in edi). On success, computes a row/action tag from ActionPayload, performs an SEH-guarded 2DA/table 0x34 float lookup using a 12-byte local string key via g_pGameApp->m_pQueryEngine (+0x00), stores the resulting float in ActionPayload::m_fResult (+0x0C), and calls Creature::ApplyAction(m_nParamEC, tag, 0). Next queries g_pGameApp->m_pModule (+0xA0) for the primary target creature; if present, checks faction friendliness via vtable +0x7C (+0x08 faction ID) against g_pFactionManager+0x04, recording attacker ID (from Creature::m_pSub524 +0x524 -> +0x04 or -1) into target+0x1184, dispatching event 0x0D, and notifying Creature::m_pSub550 (+0x550) when target != self. Triggers voice line 0x1A if the resolved action target (&ActionPayload+0x18) matches the target's companion at slot Creature::m_bSlot1144 (+0x1144), and with an x87 float rand() probability check (<= threshold) plays voice line 0x1B on the resolved target's vtable +0x28 voice owner. Finally triggers HUD/feedback (1, 0) if the acting creature has a vtable +0x28 owner and returns g_nSuccessResult. Codegen rationale: initializing the 2DA output as float fOut = 0.0f (rather than int32_t 0) keeps MSVC 7.1 from hoisting integer 0 into ebp, preserving shrink-wrapped push/pop ebx (L19) and push/pop ebp (L76-L123) and stack-slot reuse of arg1 for fOut and arg2 for the fild conversion.
 */

#include "je_common.h"

struct LocalString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    LocalString(const char *s);
    ~LocalString();
};

struct FactionInfo {
    uint32_t pad00;
    uint32_t pad04;
    int32_t m_nFactionId;
};

struct FactionTable {
    bool IsFriendly(int32_t a, int32_t b);
};

struct FactionManager {
    uint32_t pad00;
    FactionTable m_Table;
};

struct CreatureSub524 {
    uint32_t pad00;
    int32_t m_nId;
};

struct Creature;

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual Creature *AsCreature();
};

struct CreatureSub550 {
    void Notify(Creature *pCreature, int32_t flag);
};

struct CreatureSub1184 {
    void RecordAttacker(int32_t id);
};

struct ActionPayload {
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    float m_fResult;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t m_nTargetRef;
    uint8_t pad1c[0xec - 0x1c];
    int32_t m_nParamEC;
};

struct Creature {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual Creature *AsCreature();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual Creature *GetVoiceOwner();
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
    virtual FactionInfo *GetFactionInfo();

    uint8_t m_bFlags04;
    uint8_t pad05[0x4c8 - 0x05];
    int32_t m_nState4C8;
    uint8_t pad4cc[0x524 - 0x4cc];
    CreatureSub524 *m_pSub524;
    uint8_t pad528[0x550 - 0x528];
    CreatureSub550 *m_pSub550;
    uint8_t pad554[0x1144 - 0x554];
    uint8_t m_bSlot1144;
    uint8_t pad1145[0x1184 - 0x1145];
    CreatureSub1184 m_Sub1184;

    int32_t CheckConditionA();
    int32_t CheckConditionB();
    int32_t ComputeActionTag(ActionPayload *pAction);
    void ApplyAction(int32_t paramEC, int32_t tag, int32_t zero);
    int32_t GetCreatureId();
    void SendEvent(int32_t senderId, int32_t eventId);
    Creature *GetCompanion(int32_t slot);
    void PlayVoice(int32_t voiceId);
    int32_t CanSpeak();
};

struct QueryHandle {
    void Execute();
};

struct QueryEngine {
    QueryHandle *Prepare(int32_t code, int32_t tag, const LocalString &key, float *outVal);
};

struct GameModule {
    Creature *GetPrimaryTarget();
    Creature *ResolveTarget(uint32_t *pRef);
};

struct GameApp {
    QueryEngine *m_pQueryEngine;
    uint8_t pad04[0xa0 - 0x04];
    GameModule *m_pModule;
};

struct HudManager {
    void TriggerFeedback(int32_t a, int32_t b);
};

extern GameApp *g_pGameApp;
extern FactionManager *g_pFactionManager;
extern HudManager *g_pHudManager;
extern int32_t g_nFailResult;
extern int32_t g_nSuccessResult;
extern "C" int32_t __cdecl GetRandomInt();

int32_t __stdcall sub_005087c0(GameObject *pObj, ActionPayload *pAction, int32_t nUnused) {
    int32_t nResult = g_nFailResult;
    if (pObj != 0 && pObj->AsCreature() != 0) {
        Creature *pCreature = pObj->AsCreature();
        if ((pCreature->CheckConditionA() != 0 || pAction->m_nParamEC != 0)
            && (pCreature->m_bFlags04 & 0x20) == 0
            && pCreature->m_nState4C8 <= 0
            && pCreature->CheckConditionB() == 0) {
            int32_t nTag = pCreature->ComputeActionTag(pAction);
            float fOut = 0.0f;
            {
                LocalString sKey("key");
                QueryEngine *pEngine = g_pGameApp->m_pQueryEngine;
                pEngine->Prepare(0x34, nTag, sKey, &fOut)->Execute();
            }
            pAction->m_fResult = fOut;
            pCreature->ApplyAction(pAction->m_nParamEC, nTag, 0);

            Creature *pTarget = g_pGameApp->m_pModule->GetPrimaryTarget();
            if (pTarget != 0) {
                int32_t nTargetFaction = pTarget->GetFactionInfo()->m_nFactionId;
                int32_t nSelfFaction = pCreature->GetFactionInfo()->m_nFactionId;
                if (!g_pFactionManager->m_Table.IsFriendly(nSelfFaction, nTargetFaction)) {
                    int32_t nAttacker = -1;
                    if (pCreature->m_pSub524 != 0) {
                        nAttacker = pCreature->m_pSub524->m_nId;
                    }
                    pTarget->m_Sub1184.RecordAttacker(nAttacker);
                    int32_t nId = pCreature->GetCreatureId();
                    pTarget->SendEvent(nId, 0xd);
                    if (pTarget != pCreature) {
                        pCreature->m_pSub550->Notify(pCreature, 1);
                    }
                }
                Creature *pComp = pTarget->GetCompanion(pTarget->m_bSlot1144);
                Creature *pResolved = g_pGameApp->m_pModule->ResolveTarget(&pAction->m_nTargetRef);
                if (pResolved == pComp) {
                    pTarget->PlayVoice(0x1a);
                }
                if (pResolved != 0 && pResolved->GetVoiceOwner() != 0 && pCreature->CanSpeak() != 0) {
                    if ((float)GetRandomInt() * 0.000030518509f <= 0.5f) {
                        pResolved->GetVoiceOwner()->PlayVoice(0x1b);
                    }
                }
            }

            if (pCreature->GetVoiceOwner() != 0) {
                g_pHudManager->TriggerFeedback(1, 0);
            }
            nResult = g_nSuccessResult;
        }
    }
    return nResult;
}
