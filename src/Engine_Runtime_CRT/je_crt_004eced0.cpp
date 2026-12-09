// Function: je_crt_004eced0
// Address:  0x004eced0 (781 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:07:16.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eced0
/*
 * Notes:
 * CCreature::PlayLevelUpAnimation selects and dispatches the appropriate combat or ambient level-up/victory animation for a creature based on its dominant primary attribute (Body, Spirit, or Mind) and current combat state.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX, CCreature*):
 *   vtable: +0xcc GetModel(), +0x11c GetCurrentStyle(), +0x124 GetGenderFlag()
 *   +0x358: CAnimController* m_pAnimController
 *   +0x588: int m_bInCombat
 *   +0x93c / +0x940 / +0x944: int m_nBodyStat, m_nSpiritStat, m_nMindStat (each clamped >= 1 as unsigned int via inline getters)
 *   +0x1144: unsigned char m_nActiveStyleSlot
 *   +0x12e4: int m_bField12e4 (animation suppression guard)
 * - Local CCombatAnimRequest (0x40 bytes, default-constructed via 0x435aa0): +0x00 m_nAnimId, +0x08 m_nStyleId, +0x0c m_nFlag0c, +0x10 m_fSpeed, +0x20 m_nPriority (0x12), +0x34 m_fBlendTime (1.5f).
 * 
 * Algorithm & Side Effects:
 * Returns immediately if a camera override is active (g_pGameApp->m_pObjectMgr->m_nCameraOverrideCount > 0) or m_bField12e4 != 0. When in combat (m_bInCombat != 0), picks animation ID 0xbc (Body highest), 0xbd (Spirit highest), or 0xbe (Mind/default), clears combat state and timers, builds CCombatAnimRequest, and scales playback speed to min(fAnimLen / GetActionDuration(), 1.8f) when GetActionDuration() > 0 and model part 0xff supplies the clip length. Submits the request, updates/refreshes g_pHudManager, and re-activates the active style if it has flag 0x35. Outside combat, if GetCurrentAnimState() < 0, queues ambient animation 0x117 (Spirit highest), 0x116 (Mind highest), or 0x118 (Body/default) followed by idle reset animation 8 (speed 1.0f, flags 0x2000).
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /G7). Avoiding byte-array fields inside CCombatAnimRequest suppresses /GS cookie generation (exact 0x4c frame). Declaring GetMindStat before GetSpiritStat reproduces SymCmp evaluation order on out-of-line stat calls, 1.8f < fSpeed produces fld 1.8f / fcomp st(1) / test ah,5 / jp, and repeating PlayAmbientAnim(8, ...) in all three else-branches causes tail-merging with exact mov ecx,esi scheduling before push 8.
 */

#include "je_common.h"

struct CCombatAnimRequest {
    int m_nAnimId;              // +0x00
    int m_field04;              // +0x04
    int m_nStyleId;             // +0x08
    unsigned char m_nFlag0c;    // +0x0c
    unsigned char m_pad0d;
    unsigned short m_pad0e;
    float m_fSpeed;             // +0x10
    int m_field14;
    int m_field18;
    int m_field1c;
    int m_nPriority;            // +0x20
    int m_field24;
    int m_field28;
    int m_field2c;
    int m_field30;
    float m_fBlendTime;         // +0x34
    int m_field38;
    int m_field3c;              // total = 0x40

    CCombatAnimRequest();
};

struct CAnimController {
    void PlayRequest(CCombatAnimRequest* pReq, int nFlag);
};

struct CAnimManager {
    int LookupAnim(int nAnimId, int nStyleId);
};

struct CGameObjectManager {
    unsigned char m_pad000[0x1ec];
    unsigned int m_nCameraOverrideCount; // +0x1ec
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjectMgr; // +0xa0
    unsigned char m_padA4[0x8];
    CAnimManager* m_pAnimMgr;         // +0xac
};

extern CGameApp* g_pGameApp;

struct CHudManager {
    void SetState(int nState);
    void Refresh();
};

extern CHudManager* g_pHudManager;

struct CStyleEntry {
    int HasFlag(int nFlag);
};

struct CModelPart {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual bool GetAnimLength(int nAnimKey, float* pOutLen, int nFlag); // +0x1c (slot 7)
};

struct CModel {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CModelPart* GetPart(int nPartId); // +0x0c (slot 3)
};

struct CCreature {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual CModel* GetModel();             // +0xcc (slot 51)
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual int GetCurrentStyle();          // +0x11c (slot 71)
    virtual void VFunc72();
    virtual unsigned char GetGenderFlag();  // +0x124 (slot 73)

    unsigned char m_pad0004[0x354];
    CAnimController* m_pAnimController;     // +0x358
    unsigned char m_pad035c[0x22c];
    int m_bInCombat;                        // +0x588
    unsigned char m_pad058c[0x3b0];
    int m_nBodyStat;                        // +0x93c
    int m_nSpiritStat;                      // +0x940
    int m_nMindStat;                        // +0x944
    unsigned char m_pad0948[0x7fc];
    unsigned char m_nActiveStyleSlot;       // +0x1144
    unsigned char m_pad1145[0x19f];
    int m_bField12e4;                       // +0x12e4

    unsigned int GetBodyStat() const { return (m_nBodyStat < 1) ? 1 : m_nBodyStat; }
    unsigned int GetMindStat() const { return (m_nMindStat < 1) ? 1 : m_nMindStat; }
    unsigned int GetSpiritStat() const { return (m_nSpiritStat < 1) ? 1 : m_nSpiritStat; }

    void ClearCombatState();
    void ResetCombatTimers();
    float GetActionDuration();
    CStyleEntry* GetStyleBySlot(int nSlot);
    void ActivateStyle(int nFlag, CStyleEntry* pStyle);
    int GetCurrentAnimState();
    void PlayAmbientAnim(int nAnimId, float fSpeed, int nFlags, int nParam4, int nParam5);

    void PlayLevelUpAnimation();
};

void CCreature::PlayLevelUpAnimation() {
    if (g_pGameApp->m_pObjectMgr->m_nCameraOverrideCount > 0) {
        return;
    }
    if (m_bField12e4 != 0) {
        return;
    }

    if (m_bInCombat != 0) {
        int nAnimId = 0xbe;
        if (GetBodyStat() >= GetSpiritStat() && GetBodyStat() >= GetMindStat()) {
            nAnimId = 0xbc;
        }
        if (GetSpiritStat() >= GetBodyStat() && GetSpiritStat() >= GetMindStat()) {
            nAnimId = 0xbd;
        }

        ClearCombatState();
        ResetCombatTimers();

        CCombatAnimRequest req;
        req.m_nAnimId = nAnimId;
        req.m_nStyleId = GetCurrentStyle();
        req.m_nFlag0c = GetGenderFlag();
        req.m_nPriority = 0x12;
        req.m_fBlendTime = 1.5f;

        float fDuration = GetActionDuration();
        float fSpeed = 1.8f;
        if (fDuration > 0.0f) {
            CAnimManager* pAnimMgr = g_pGameApp->m_pAnimMgr;
            int nAnimKey = pAnimMgr->LookupAnim(nAnimId, GetCurrentStyle());
            if (GetModel() != 0 && GetModel()->GetPart(0xff) != 0) {
                float fAnimLen;
                if (GetModel()->GetPart(0xff)->GetAnimLength(nAnimKey, &fAnimLen, 0)) {
                    fSpeed = fAnimLen / fDuration;
                    if (1.8f < fSpeed) {
                        fSpeed = 1.8f;
                    }
                }
            }
        }
        req.m_fSpeed = fSpeed;
        m_pAnimController->PlayRequest(&req, 0);

        g_pHudManager->SetState(1);
        g_pHudManager->Refresh();

        CStyleEntry* pStyle = GetStyleBySlot(m_nActiveStyleSlot);
        if (pStyle != 0 && pStyle->HasFlag(0x35) != 0) {
            ActivateStyle(0, pStyle);
        }
    } else {
        if (GetCurrentAnimState() < 0) {
            if (GetSpiritStat() > GetBodyStat() && GetSpiritStat() > GetMindStat()) {
                PlayAmbientAnim(0x117, 0.0f, 1, 0, 0);
                PlayAmbientAnim(8, 1.0f, 0x2000, 0, 0);
            } else if (GetMindStat() > GetBodyStat() && GetMindStat() > GetSpiritStat()) {
                PlayAmbientAnim(0x116, 0.0f, 1, 0, 0);
                PlayAmbientAnim(8, 1.0f, 0x2000, 0, 0);
            } else {
                PlayAmbientAnim(0x118, 0.0f, 1, 0, 0);
                PlayAmbientAnim(8, 1.0f, 0x2000, 0, 0);
            }
        }
    }
}
