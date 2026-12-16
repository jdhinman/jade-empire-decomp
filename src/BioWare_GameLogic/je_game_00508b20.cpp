// Function: je_game_00508b20
// Address:  0x00508b20 (1076 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:37:30.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508b20
/*
 * Notes:
 * Subsystem & Role:
 * CEffectListHandler::OnApplyEffectDeath (VA 0x00508b20, 1,076 bytes, 329 instructions, BioWare_GameLogic.cpp) is the Aurora/Odyssey engine effect-application handler invoked when a Death game effect is applied to a creature. It validates eligibility, removes the creature from active combat trigger areas, halts animations on primary (0xff) and secondary/head (0xfe) models, dispatches an AI death CScriptEvent (type 0x27) through CAIMaster::AddEventDeltaTime, updates player-death timers or NPC death animations/camera refresh state, sets death emotion (6), marks the active henchman slot dead on CPlayerCreature when applicable, and applies status 0x5a.
 * 
 * Calling Convention & Registers:
 * __thiscall member function (this in ECX, unused; 3 stack arguments cleaned via ret 0xc: pObject at [esp+0x20], pEffect at [esp+0x24], bLoadingGame at [esp+0x28] after prologue). Returns int32_t in EAX (cached in EBX across the frame: initialized to g_nEffectResultFail at entry, overwritten with g_nEffectResultSuccess on completion). Sets up an /EHsc SEH frame (fs:0x0) guarding operator new + CScriptEvent::CScriptEvent (0x34 bytes, EH state 0 -> -1).
 * 
 * Struct Layouts, Offsets & Callees:
 * - CGameObject: vtable +0x18 AsCreature(), +0x28 AsPlayerCreature(), +0x94 CanApplyEffect().
 * - CCreature: +0x04 m_bCreatureFlags (bit 0x20 blocks re-application), +0x08 m_oidSelf, +0x30 m_oidArea, +0x550 m_pTriggerList (CTriggerList::RemoveFromCombatAreas(0) at 0x004fd830); vtable +0x80 GetEffectSlot(4, -1)->HasBlockingEffect() (0x004e01b0), +0xa4 IsSpecialDeathState(), +0xcc GetModelContainer(). Direct calls: IsStatChangeAllowed (0x004b6c20), SetStatus (0x004be030: status 0x39 on load, 0x09 on death, 0x5a at finish), SetEmotion(6, 0, 0) (0x004b8550), GetIsSelectedHenchman (0x004b8920).
 * - CModelContainer (+0x0c GetModel) & CAurModel (+0x18 PlayAnimation, +0x24 GetAnimFloatParam, +0x40 SetChannelEnabled, +0x128 StopAnimation) handle slots 0xff and 0xfe.
 * - CGameEffect: +0xec m_bBypassStatCheck.
 * - CGameApp: +0xa0 m_pCampaign (CCampaign: StartPlayerIsDeadTimer 0x0042b750, GetPlayerCreature 0x00424700, GetGameObject 0x00461950), +0xa8 m_pAIMaster (CAIMaster::AddEventDeltaTime 0x00402b20 taking by-value CAIVariantData constructed at 0x004012c0 from CScriptEvent* 0x00478f90), +0xac m_pCameraState (+0x24 m_bNeedsTargetRefresh = 1).
 * - CPlayerData (+0x58c CTargetingSystem::SetMainCombatTarget 0x0046ff70) clears combat target with g_oidInvalid.
 * - CPlayerCreature (+0x1144 uint8_t m_nSelectedHenchman, GetSelectedObjectId 0x00408b00, SetHenchmanDead 0x00505a00).
 * 
 * Edge Cases & Invariants:
 * Skips execution and returns g_nEffectResultFail if pObject is null, not a creature, cannot apply effects, has a blocking effect in slot 4, disallows stat changes without bypass/bLoadingGame, or already has flag 0x20 set. Safely checks null for model containers, 0xff/0xfe models, player creature, and resolved camera targets.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * 1) Giving CAIVariantData its inline destructor (m_nType = 6; m_nValue = 0xabacadab;) together with inline CGameApp::GetAIMaster() reproduces the exact AddEventDeltaTime argument and ECX scheduling without spilling into EBX.
 * 2) Accessing m_nSelectedHenchman via inline uint8_t CPlayerCreature::GetSelectedHenchmanIndex() and CGameApp::GetCampaign() into SetHenchmanDead(int32_t) prevents MSVC 7.1 from fusing movzx into the byte load, yielding the exact mov al,[eax+0x1144] followed by movzx edx,al; push edx sequence.
 * 3) Returning nResult early on the outer pObject guard suppresses MSVC 7.1 epilogue tail-duplication, preserving the single shared epilogue with mov ebx, g_nEffectResultSuccess falling directly into mov eax, ebx; ret 0xc.
 */

#include "je_common.h"

struct CGameObjectEffects {
    int32_t HasBlockingEffect();
};

struct CTriggerList {
    void RemoveFromCombatAreas(int32_t bImmediate);
};

struct CAurModel {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0c();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void PlayAnimation(const char *szAnimName, float fSpeed, float fBlendIn, float fStartOffset, float fDuration, int32_t nFlags);
    virtual void VSlot1c();
    virtual void VSlot20();
    virtual void GetAnimFloatParam(const char *szParamName, float *pfOutVal, int32_t nFlags);
    virtual void VSlot28();
    virtual void VSlot2c();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3c();
    virtual void SetChannelEnabled(int32_t bEnable);
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4c();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5c();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6c();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual void VSlot7c();
    virtual void VSlot80();
    virtual void VSlot84();
    virtual void VSlot88();
    virtual void VSlot8c();
    virtual void VSlot90();
    virtual void VSlot94();
    virtual void VSlot98();
    virtual void VSlot9c();
    virtual void VSlotA0();
    virtual void VSlotA4();
    virtual void VSlotA8();
    virtual void VSlotAc();
    virtual void VSlotB0();
    virtual void VSlotB4();
    virtual void VSlotB8();
    virtual void VSlotBc();
    virtual void VSlotC0();
    virtual void VSlotC4();
    virtual void VSlotC8();
    virtual void VSlotCc();
    virtual void VSlotD0();
    virtual void VSlotD4();
    virtual void VSlotD8();
    virtual void VSlotDc();
    virtual void VSlotE0();
    virtual void VSlotE4();
    virtual void VSlotE8();
    virtual void VSlotEc();
    virtual void VSlotF0();
    virtual void VSlotF4();
    virtual void VSlotF8();
    virtual void VSlotFc();
    virtual void VSlot100();
    virtual void VSlot104();
    virtual void VSlot108();
    virtual void VSlot10c();
    virtual void VSlot110();
    virtual void VSlot114();
    virtual void VSlot118();
    virtual void VSlot11c();
    virtual void VSlot120();
    virtual void VSlot124();
    virtual void StopAnimation();
};

struct CModelContainer {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual CAurModel *GetModel(int32_t nSlot);
};

struct CCreature {
    uint8_t m_bCreatureFlags;
    uint8_t m_pad05[3];
    uint32_t m_oidSelf;
    uint8_t m_pad0c[0x24];
    uint32_t m_oidArea;
    uint8_t m_pad34[0x51c];
    CTriggerList *m_pTriggerList;

    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0c();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1c();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2c();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3c();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4c();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5c();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6c();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual void VSlot7c();
    virtual CGameObjectEffects *GetEffectSlot(int32_t nEffectType, int32_t nSubType);
    virtual void VSlot84();
    virtual void VSlot88();
    virtual void VSlot8c();
    virtual void VSlot90();
    virtual void VSlot94();
    virtual void VSlot98();
    virtual void VSlot9c();
    virtual void VSlotA0();
    virtual int32_t IsSpecialDeathState();
    virtual void VSlotA8();
    virtual void VSlotAc();
    virtual void VSlotB0();
    virtual void VSlotB4();
    virtual void VSlotB8();
    virtual void VSlotBc();
    virtual void VSlotC0();
    virtual void VSlotC4();
    virtual void VSlotC8();
    virtual CModelContainer *GetModelContainer();

    uint32_t GetAreaId() const { return m_oidArea; }
    int32_t IsStatChangeAllowed();
    void SetStatus(int32_t nStatusId, int32_t bEnable, int32_t nSourceId, float fDuration);
    void SetEmotion(int32_t nEmotion, int32_t nParam, int32_t fDurationBits);
    int32_t GetIsSelectedHenchman();
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId(const CObjectId &other) : m_nId(other.m_nId) {}
};

struct CTargetingSystem {
    void SetMainCombatTarget(CObjectId oidTarget, int32_t bForce);
};

struct CPlayerData {
    uint8_t m_pad00[0x58c];
    CTargetingSystem m_cTargetingSystem;
    CTargetingSystem *GetTargetingSystem() { return &m_cTargetingSystem; }
};

struct CGameObject {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0c();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual CCreature *AsCreature();
    virtual void VSlot1c();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual CPlayerData *AsPlayerCreature();
    virtual void VSlot2c();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3c();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4c();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5c();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6c();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual void VSlot7c();
    virtual void VSlot80();
    virtual void VSlot84();
    virtual void VSlot88();
    virtual void VSlot8c();
    virtual void VSlot90();
    virtual int32_t CanApplyEffect();
};

struct CGameEffect {
    uint8_t m_pad00[0xec];
    int32_t m_bBypassStatCheck;
};

struct CScriptEvent {
    uint16_t m_nEventType;
    uint8_t m_pad02[0x32];
    CScriptEvent();
};

struct CAIVariantData {
    uint32_t m_nType;
    uint32_t m_nValue;
    CAIVariantData(CScriptEvent *pEvent);
    CAIVariantData(const CAIVariantData &other);
    ~CAIVariantData() {
        m_nType = 6;
        m_nValue = 0xabacadab;
    }
};

struct CAIMaster {
    int32_t AddEventDeltaTime(int32_t nDeltaDay, int32_t nDeltaTime, const uint32_t &oidCaller, const uint32_t &oidTarget, uint32_t nEventId, CAIVariantData cData);
};

struct CResolvedTarget {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0c();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1c();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2c();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual int32_t IsValidTarget();
};

struct CPlayerCreature {
    uint8_t m_pad00[0x1144];
    uint8_t m_nSelectedHenchman;

    uint8_t GetSelectedHenchmanIndex() const { return m_nSelectedHenchman; }
    CObjectId GetSelectedObjectId();
    void SetHenchmanDead(int32_t nSlotIndex);
};

struct CCampaign {
    void StartPlayerIsDeadTimer();
    CPlayerCreature *GetPlayerCreature();
    CResolvedTarget *GetGameObject(const CObjectId &oidObject);
};

struct CCameraState {
    uint8_t m_pad00[0x24];
    int32_t m_bNeedsTargetRefresh;
};

struct CGameApp {
    uint8_t m_pad00[0xa0];
    CCampaign *m_pCampaign;
    uint32_t m_nPadA4;
    CAIMaster *m_pAIMaster;
    CCameraState *m_pCameraState;

    CCampaign *GetCampaign() { return m_pCampaign; }
    CAIMaster *GetAIMaster() { return m_pAIMaster; }
};

extern CGameApp *g_pGameApp;
extern int32_t g_nEffectResultFail;
extern int32_t g_nEffectResultSuccess;
extern uint32_t g_nDeathEventId;
extern CObjectId g_oidInvalid;
extern const char g_szDeathAnimParam[];
extern const char g_szDeathAnimPrimary[];
extern const char g_szDeathAnimSecondary[];

class CEffectListHandler {
public:
    int32_t OnApplyEffectDeath(CGameObject *pObject, CGameEffect *pEffect, int32_t bLoadingGame);
};

int32_t CEffectListHandler::OnApplyEffectDeath(CGameObject *pObject, CGameEffect *pEffect, int32_t bLoadingGame) {
    int32_t nResult = g_nEffectResultFail;
    if (pObject == 0 || pObject->AsCreature() == 0 || pObject->CanApplyEffect() == 0) {
        return nResult;
    }

    CCreature *pCreature = pObject->AsCreature();
    if (pCreature->GetEffectSlot(4, -1)->HasBlockingEffect() == 0) {
        if (pCreature->IsStatChangeAllowed() != 0 || pEffect->m_bBypassStatCheck != 0 || bLoadingGame != 0) {
            if ((pCreature->m_bCreatureFlags & 0x20) == 0) {
                pCreature->m_pTriggerList->RemoveFromCombatAreas(0);
                if (pCreature->GetModelContainer() != 0 && pCreature->GetModelContainer()->GetModel(0xff) != 0) {
                    pCreature->GetModelContainer()->GetModel(0xff)->StopAnimation();
                    if (pCreature->GetModelContainer()->GetModel(0xfe) != 0) {
                        pCreature->GetModelContainer()->GetModel(0xfe)->StopAnimation();
                    }
                }

                if (bLoadingGame) {
                    pCreature->SetStatus(0x39, 1, -1, 2.0f);
                }

                CScriptEvent *pEvent = new CScriptEvent();
                pEvent->m_nEventType = 0x27;
                g_pGameApp->GetAIMaster()->AddEventDeltaTime(0, 0, pCreature->GetAreaId(), pCreature->m_oidSelf, g_nDeathEventId, CAIVariantData(pEvent));

                if (pObject->AsPlayerCreature() != 0) {
                    pObject->AsPlayerCreature()->GetTargetingSystem()->SetMainCombatTarget(g_oidInvalid, 0);
                    g_pGameApp->m_pCampaign->StartPlayerIsDeadTimer();
                } else if (bLoadingGame) {
                    pCreature->SetStatus(9, 1, -1, 2.0f);
                    if (pCreature->GetModelContainer() != 0 && pCreature->GetModelContainer()->GetModel(0xff) != 0) {
                        float fAnimVal = 0.0f;
                        pCreature->GetModelContainer()->GetModel(0xff)->GetAnimFloatParam(g_szDeathAnimParam, &fAnimVal, 0);
                        if (fAnimVal < 0.0f) {
                            pCreature->GetModelContainer()->GetModel(0xff)->SetChannelEnabled(1);
                            pCreature->GetModelContainer()->GetModel(0xff)->PlayAnimation(g_szDeathAnimPrimary, 1.0f, 0.0f, 0.0f, -1.0f, 0);
                            if (pCreature->GetModelContainer()->GetModel(0xfe) != 0) {
                                pCreature->GetModelContainer()->GetModel(0xfe)->SetChannelEnabled(1);
                                pCreature->GetModelContainer()->GetModel(0xfe)->PlayAnimation(g_szDeathAnimSecondary, 1.0f, 0.0f, 0.0f, -1.0f, 0);
                            }
                        }
                    }
                } else {
                    if (!pCreature->IsSpecialDeathState()) {
                        pCreature->SetStatus(9, 1, -1, 2.0f);
                    }
                    CPlayerCreature *pPlayer = g_pGameApp->m_pCampaign->GetPlayerCreature();
                    if (pPlayer != 0) {
                        CCampaign *pCampaign = g_pGameApp->m_pCampaign;
                        CResolvedTarget *pTarget = pCampaign->GetGameObject(pPlayer->GetSelectedObjectId());
                        if (pTarget != 0 && pTarget->IsValidTarget() != 0) {
                            g_pGameApp->m_pCameraState->m_bNeedsTargetRefresh = 1;
                        }
                    }
                }

                pCreature->SetEmotion(6, 0, 0);
                if (pCreature->GetIsSelectedHenchman() != 0) {
                    g_pGameApp->GetCampaign()->GetPlayerCreature()->SetHenchmanDead(g_pGameApp->GetCampaign()->GetPlayerCreature()->GetSelectedHenchmanIndex());
                }
                pCreature->SetStatus(0x5a, 0, -1, 2.0f);
                nResult = g_nEffectResultSuccess;
            }
        }
    }
    return nResult;
}
