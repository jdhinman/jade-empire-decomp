// Function: je_game_004cc1b0
// Address:  0x004cc1b0 (2481 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T19:03:25.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004cc1b0
/*
 * Notes:
 * CCreature death handler, __thiscall(int bIsKnockout, int nDeathType, int nUnused), ret 0xc. A prior handoff identifies it as CCreature::DoDying. It notifies the combat component, clears the module target if this is the controlled creature, removes the persistent visual, clears actions and statuses, then applies status 8 (param 0x378 for knockouts). If there is a combat component it resets camera mode/target and focus, otherwise it stops the conversation when this creature is the speaker. It posts event 0xa, then reads the death-type 2DA row nDeathType: Deactivate, StatTransfer, Animation, AreaVisualEffect, CrustEffect, PlayEndOnly, Invisible, UseDefaultDeathType, Effect, EffectParam. Inferred, not recovered: the body of the bFlag branch in AddStatusFlag. The binary only shows, through EH state numbering, that four destructible objects were there; the names CStatusDebugScope and StatusDebugLog and the bFlag condition are placeholders, and the branch never runs from this function.
 */

#include <stddef.h>

struct CObjectID {
    unsigned int m_nId;
    CObjectID() {}
    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    CExoString(const char* szText);
    ~CExoString();
};

extern void StatusDebugLog();
struct CStatusDebugScope {
    CStatusDebugScope();
    ~CStatusDebugScope();
};

struct CStatusEntry {
    unsigned short m_nType;
    unsigned short m_nPad;
    int m_nUnk4;
    int m_nParam;
};

struct CStatusList {
    int m_nCount;
    void ClearAll(int bFlag);
    CStatusEntry* GetStatus(int nStatus);
    int HasStatus(int nStatus);
    int HasStatusParam(int nStatus, int nParam);
    void AddStatus(int nStatus, int nUnk1, int nParam, int nUnk2);
};

struct CCreatureStats {
    unsigned char m_pad00[0xe0];
    int m_bDirty;
};

struct CCombatComponent {
    void OnDeath();
    void SetCombatState(int nState);
};

struct CCameraManager {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void SetMode(int nMode);
    virtual void SetTarget(int nTarget);
};

struct CConversationManager {
    CObjectID GetSpeakerId();
};

struct CConversationClient {
    virtual ~CConversationClient() {}
    void StopConversation(void* pConvData, CObjectID targetId);
};

struct CPlayerLockManager {
    void ClearTarget(unsigned int nObjectId);
};

struct CModule {
    unsigned char m_pad04[0x4];
    CObjectID m_id;
    unsigned char m_pad0c[0x580];
    CConversationManager m_ConvMgr;
    unsigned char m_pad590[0x25c];
    CCameraManager* m_pCameraMgr;
    inline CCameraManager* GetCameraMgr() { return m_pCameraMgr; }
    unsigned char m_pad7f0[0x188];
    void* m_pConvData;
    inline void* GetConvData() { return m_pConvData; }

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual CPlayerLockManager* GetLockManager();

    CObjectID GetControlledCreatureId();
    void ClearTarget(unsigned int nObjectId, int bFlag);
};

struct CGameEffect {
    void SetCreator(int nType, CObjectID* pCreatorId);
};

struct CArea {
    void SpawnVisualEffect(int nVfxId, int nFlag1, int nFlag2, void* pPos, int nFlag3, int nFlag4);
};

struct CGameServer {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nPartyCount;

    CModule* GetModule();
    CArea* GetArea();
    void SetFocus(CObjectID targetId, int nFlag1, int nFlag2, float fParam1, float fParam2, int nFlag3);
    CGameEffect* CreateEffect(int nType, int nParam);
};

struct CGameEvent {
    unsigned short m_nEventType;
    unsigned char m_pad02[0x32];
    CGameEvent();
};

struct CEventPtr {
    int m_nRef;
    CGameEvent* m_pEvent;
    CEventPtr(CGameEvent* pEvent);
    CEventPtr(const CEventPtr& other);
    ~CEventPtr();
};



struct CEventQueue {
    void AddEvent(int nFlag1, int nFlag2, unsigned int* pAreaId, CObjectID* pObjId, int nPriority, CEventPtr eventPtr);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameServer* m_pServer;
    inline CGameServer* GetServer() { return m_pServer; }
    unsigned char m_padA4[0x4];
    CEventQueue* m_pEventQueue;
    inline CEventQueue* GetEventQueue() { return m_pEventQueue; }
};

struct C2DA {
    int GetIntEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

struct C2DAManager {
    C2DA* Get2DA(int nTableId);
};

struct CRules {
    C2DAManager* m_p2DAManager;
};

struct CAssertHandler {
    void Report(int nLine, const char* szFile, const char* szMsg);
};

struct CAssertSystem {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pHandler;
};

struct CVisualLayer {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void SetDead(int bDead);
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual int AddCallback(void (*pfnCallback)(void*, const char*), void* pKey, void* pUserData, float fDelay, int bRepeat);
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void SetVisible(int bVisible);
    virtual void V118();
    virtual void V11C();
    virtual void V120();
    virtual void V124();
    virtual void UpdateVisibility();
};

struct CVisualObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CVisualLayer* GetLayer(int nLayerId);
};

struct CActionQueue {
    void Clear();
};

struct CVisualEffectData {
    void DestroyAll();
};

struct CAnimState {
    int GetState();
    void PlayAnimation(int nAnimId);
};

struct CCombatAI {
    int IsInSpecialMode();
};

struct CSoundEmitter {
    void PlaySound(int nSoundId, float fVolume, int nUnk1, int nUnk2, int nUnk3);
};

struct CCreature;

struct CCreatureDeathSub {
    void OnCreatureDeath(CCreature* pCreature, int bFlag1, int bFlag2);
};

extern CAppManager* g_pAppManager;
extern CRules* g_pRules;
extern CAssertSystem* g_pAssertSystem;
extern CObjectID g_InvalidObjectId;
extern int g_nEventPriority;
extern int g_bSoundModeFlag;
extern int g_nDeathAnimKey;

extern "C" void ApplyCrustVisual(CObjectID objId, int nEffectId, int bParam);
extern "C" void RemoveAllCrustVisuals(CObjectID objId);
extern "C" void FadeAllCrustVisuals(CObjectID objId);
extern "C" void PlayCrustVisualEx(int nEffectId, CObjectID objId, int nMode, int nUnk1, int nUnk2, int nUnk3, int bFlag);
extern "C" void OnDeathAnimCallback(void* pUserData, const char* szEventName);

struct CGameObject {
    unsigned char m_pad04[0x4];
    CObjectID m_id;
    unsigned char m_pad0c[0x24];
    unsigned int m_nAreaId;
    unsigned char m_pad34[0x10];
    float m_vPosition[3];

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual CCombatComponent* GetCombatComponent();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual CVisualEffectData* GetVisualEffectData();
    virtual CActionQueue* GetActionQueue(int nType);
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CVisualObject* GetVisual();

    inline void VisualEffect_DestroyAll() {
        if (!GetVisualEffectData()) {
            g_pAssertSystem->m_pHandler->Report(
                0x136,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::VisualEffect_DestroyAll() Object does not have visual effect data");
        }
        GetVisualEffectData()->DestroyAll();
    }
};

struct CCreature : public CGameObject {
    unsigned char m_pad50[0x308];
    CAnimState* m_pAnimState;         // 0x358
    unsigned char m_pad35c[0x40];
    CCreatureDeathSub m_DeathSub;     // 0x39c
    unsigned char m_pad3a0[0x17c];
    int m_bHasDeathVisual;            // 0x51c
    unsigned char m_pad520[0x8];
    CSoundEmitter m_SoundEmitter;     // 0x528
    unsigned char m_pad52c[0x48];
    CCombatAI* m_pCombatAI;           // 0x574
    unsigned char m_pad578[0x10];
    int m_bIsPlayerControlled;        // 0x588
    inline int IsPlayerControlled() { return m_bIsPlayerControlled; }
    unsigned char m_pad58c[0x94];
    CCreatureStats* m_pStats;         // 0x620
    inline CCreatureStats* GetStats() { return m_pStats; }
    unsigned char m_pad624[0x54];
    CStatusList m_StatusList;         // 0x678
    unsigned char m_pad67c[0xc];
    CStatusList m_StatusList2;        // 0x688
    unsigned char m_pad68c[0xb4];
    int m_nDeathTimerHandle;          // 0x740
    unsigned char m_pad744[0x50];
    int m_nUseDefaultDeathType;       // 0x794

    int GetDeathVisualId();
    void ClearActiveActions();
    void StopMovement(int nParam1, int nParam2);
    void ApplyEffect(CGameEffect* pEffect, int nParam1, int nParam2);
    void DeactivateCreature();

    __forceinline void AddStatusFlag(int nState, int nDuration, int nParam, int bFlag) {
        if (!m_StatusList.HasStatus(nState) || (nParam != -1 && !m_StatusList.HasStatusParam(nState, nParam))) {
            m_StatusList.AddStatus(nState, nDuration, nParam, bFlag);
            GetStats()->m_bDirty = 1;
        }
        if (bFlag) {
            CStatusDebugScope s0, s1, s2, s3;
            StatusDebugLog();
        }
    }

    void OnCreatureDeath(int bIsKnockout, int nDeathType, int nUnused);
};

void CCreature::OnCreatureDeath(int bIsKnockout, int nDeathType, int nUnused) {
    if (GetCombatComponent()) {
        GetCombatComponent()->OnDeath();
        if (m_bIsPlayerControlled) {
            GetCombatComponent()->SetCombatState(0x18);
        }
    }

    if (CModule* pModule = g_pAppManager->m_pServer->GetModule()) {
        if (pModule->GetControlledCreatureId().m_nId == m_id.m_nId) {
            CGameServer* pServer = g_pAppManager->m_pServer;
            pServer->GetModule()->ClearTarget(m_id.m_nId, 0);
        }
    }

    if (m_bHasDeathVisual) {
        ApplyCrustVisual(m_id, GetDeathVisualId(), 0);
        m_bHasDeathVisual = 0;
    }

    ClearActiveActions();
    m_StatusList2.ClearAll(0);

    if (bIsKnockout) {
        AddStatusFlag(8, -1, 0x378, 0);
    } else {
        AddStatusFlag(8, -1, -1, 0);
    }

    StopMovement(0, 0);

    if (GetCombatComponent()) {
        g_pAppManager->m_pServer->GetModule()->GetCameraMgr()->SetMode(0);
        g_pAppManager->m_pServer->GetModule()->GetCameraMgr()->SetTarget(0);
        g_pAppManager->m_pServer->SetFocus(g_InvalidObjectId, 1, 0, -1.0f, -1.0f, 0);
    } else {
        CModule* pMod = g_pAppManager->GetServer()->GetModule();
        CObjectID convObjId = pMod->m_ConvMgr.GetSpeakerId();
        if (m_id.m_nId == convObjId.m_nId) {
            CConversationClient convClient;
            convClient.StopConversation(pMod->GetConvData(), g_InvalidObjectId);
        }
    }

    if (GetVisual()) {
        GetVisual()->GetLayer(0xff)->SetDead(1);
        if (GetVisual()->GetLayer(0xfe)) {
            GetVisual()->GetLayer(0xfe)->SetDead(1);
        }
    }

    GetActionQueue(3)->Clear();

    {
        CGameEvent* pEvent = new CGameEvent();
        pEvent->m_nEventType = 0xa;
        unsigned int nAreaId = m_nAreaId;
        g_pAppManager->GetEventQueue()->AddEvent(0, 0, &nAreaId, &m_id, g_nEventPriority, CEventPtr(pEvent));
    }

    C2DA* pDeathTypes = g_pRules->m_p2DAManager->Get2DA(0x34);

    int nDeactivate = 0;
    pDeathTypes->GetIntEntry(nDeathType, "Deactivate", &nDeactivate);

    int nStatTransfer = 0;
    pDeathTypes->GetIntEntry(nDeathType, "StatTransfer", &nStatTransfer);
    if (nStatTransfer > 0) {
        CGameEffect* pEffect = g_pAppManager->m_pServer->CreateEffect(0x2a, nStatTransfer);
        ApplyEffect(pEffect, 0, 0);
    }

    if (IsPlayerControlled()) {
        CStatusEntry* pStatus;
        if ((m_pCombatAI->IsInSpecialMode() && g_pAppManager->GetServer()->m_nPartyCount <= 0) ||
            (m_pAnimState->GetState() != 5 && m_pAnimState->GetState() != 6) ||
            ((pStatus = m_StatusList.GetStatus(7)) != 0 && (pStatus->m_nParam == 0x10 || pStatus->m_nParam == 1)))
        {
            int nAnimation = 0;
            pDeathTypes->GetIntEntry(nDeathType, "Animation", &nAnimation);
            m_pAnimState->PlayAnimation(nAnimation);
        }
    } else {
        if (!g_bSoundModeFlag) {
            m_SoundEmitter.PlaySound(0x12c, 1.0f, 0, 0, 0);
            CVisualLayer* pLayer = GetVisual()->GetLayer(0xff);
            if (nDeactivate <= 0 && pLayer != 0) {
                m_nDeathTimerHandle = pLayer->AddCallback(OnDeathAnimCallback, &g_nDeathAnimKey, this, 10.0f, 1);
            } else {
                DeactivateCreature();
            }
        } else {
            m_SoundEmitter.PlaySound(0x62, 1.0f, 0, 0, 0);
        }
    }

    int nAreaVisualEffect = 0;
    pDeathTypes->GetIntEntry(nDeathType, "AreaVisualEffect", &nAreaVisualEffect);
    if (nAreaVisualEffect > 0) {
        CArea* pArea = g_pAppManager->m_pServer->GetArea();
        if (pArea) {
            pArea->SpawnVisualEffect(nAreaVisualEffect, 1, 0, m_vPosition, 0, 0);
        }
    }

    if (nDeactivate > 0) {
        VisualEffect_DestroyAll();
        RemoveAllCrustVisuals(m_id);
    } else {
        FadeAllCrustVisuals(m_id);
    }

    int nCrustEffect = 0;
    pDeathTypes->GetIntEntry(nDeathType, "CrustEffect", &nCrustEffect);
    if (nCrustEffect > 0) {
        int nPlayEndOnly = 0;
        pDeathTypes->GetIntEntry(nDeathType, "PlayEndOnly", &nPlayEndOnly);
        if (nPlayEndOnly != 0) {
            ApplyCrustVisual(m_id, nCrustEffect, 0);
        } else {
            PlayCrustVisualEx(nCrustEffect, m_id, 3, -1, 0, 0, 1);
        }
    }

    int nInvisible = 0;
    pDeathTypes->GetIntEntry(nDeathType, "Invisible", &nInvisible);
    if (nInvisible > 0) {
        if (GetVisual()) {
            GetVisual()->GetLayer(0xff)->SetVisible(0);
            GetVisual()->GetLayer(0xff)->UpdateVisibility();
            if (GetVisual()->GetLayer(0xfe)) {
                GetVisual()->GetLayer(0xfe)->SetVisible(0);
                GetVisual()->GetLayer(0xfe)->UpdateVisibility();
            }
            AddStatusFlag(0x38, -1, -1, 0);
        }
    }

    if (m_nUseDefaultDeathType != 0) {
        pDeathTypes->GetIntEntry(nDeathType, "UseDefaultDeathType", &m_nUseDefaultDeathType);
    }

    int nEffect = 0;
    pDeathTypes->GetIntEntry(nDeathType, "Effect", &nEffect);
    if (nEffect > 0) {
        int nEffectParam = 0;
        pDeathTypes->GetIntEntry(nDeathType, "EffectParam", &nEffectParam);
        CGameEffect* pEff = g_pAppManager->GetServer()->CreateEffect(nEffect, nEffectParam);
        pEff->SetCreator(1, &g_pAppManager->GetServer()->GetModule()->m_id);
        ApplyEffect(pEff, 0, 0);
    }

    m_DeathSub.OnCreatureDeath(this, 1, 0);

    if (m_StatusList.HasStatus(0x35)) {
        CModule* pMod = g_pAppManager->GetServer()->GetModule();
        if (pMod && pMod->GetControlledCreatureId().m_nId == m_id.m_nId) {
            CModule* pMod2 = g_pAppManager->GetServer()->GetModule();
            if (pMod2) {
                unsigned int nObjId = m_id.m_nId;
                pMod2->GetLockManager()->ClearTarget(nObjId);
                ApplyCrustVisual(m_id, 0xa, 1);
            }
        }
    }
}
