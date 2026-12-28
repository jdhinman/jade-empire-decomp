// Function: je_crt_004431b0
// Address:  0x004431b0 (1532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T20:19:07.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004431b0
/*
 * Notes:
 * CCombatController::Update is the per-frame update of one creature's combat state. It first runs a pending action, then a queued action if effect 0x10 is active and 0x1f is not, then refreshes the active state. While in combat (actions queued, or an active state with combat enabled) it waits until the timer reaches 0.05 s, then checks whether the current move's animation is still playing. When it has ended it sends a done<anim> event; transition moves use the name with tran appended. If a block animation (blkl1 or blkr1) is playing without effect 0x11, or for a player whose input state is not 0x10, animation is reset and state 2 is entered. Out of combat, LeaveCombat picks an idle animation, clears the queue, removes the creature from the encounter by object id, hides combat weapons, updates the stance, and clears the party slot flags. Helper and field names are inferred; effect numbers are not decoded.
 */

extern "C" int sprintf(char* szBuf, const char* szFmt, ...);

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

struct CGameObjectId {
    unsigned int m_nId;

    CGameObjectId() {}
    CGameObjectId(const CGameObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
    CGameObjectId& operator=(const CGameObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

struct CAnimController {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual void VF0C();
    virtual void VF10();
    virtual void VF14();
    virtual void SetAnimState(int a1, float f1, int a3, int a4, float f2, int a6); // +0x18
    virtual void VF1C();
    virtual void VF20();
    virtual int IsAnimPlaying(const char* szName, int* pOut1, int* pOut2); // +0x24
    virtual void VF28();
    virtual void VF2C();
    virtual void VF30();
    virtual void VF34();
    virtual void VF38();
    virtual void VF3C();
    virtual void VF40();
    virtual void VF44();
    virtual void VF48();
    virtual void VF4C();
    virtual void VF50();
    virtual void VF54();
    virtual void VF58();
    virtual void VF5C();
    virtual void VF60();
    virtual void VF64();
    virtual void SetWeaponVisibility(int nState); // +0x68
};

struct CCreatureModel {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual CAnimController* GetAnimController(int nLayer); // +0x0c

    int IsSubAnimPlaying(int nSubType);
};

struct CCreature {
    virtual void VF00();
    virtual void VF04();
    virtual void VF08();
    virtual void VF0C();
    virtual void VF10();
    virtual void VF14();
    virtual void VF18();
    virtual void VF1C();
    virtual void VF20();
    virtual void VF24();
    virtual int IsPlayerControlled(); // +0x28
    virtual void VF2C();
    virtual void VF30();
    virtual void VF34();
    virtual void VF38();
    virtual void VF3C();
    virtual void VF40();
    virtual void VF44();
    virtual void VF48();
    virtual void VF4C();
    virtual void VF50();
    virtual void VF54();
    virtual void VF58();
    virtual void VF5C();
    virtual void VF60();
    virtual void VF64();
    virtual void VF68();
    virtual void VF6C();
    virtual void VF70();
    virtual void VF74();
    virtual void VF78();
    virtual void VF7C();
    virtual void VF80();
    virtual void VF84();
    virtual void VF88();
    virtual void VF8C();
    virtual void VF90();
    virtual void VF94();
    virtual void VF98();
    virtual void VF9C();
    virtual void VFA0();
    virtual void VFA4();
    virtual void VFA8();
    virtual void VFAC();
    virtual void VFB0();
    virtual void VFB4();
    virtual void VFB8();
    virtual void VFBC();
    virtual void VFC0();
    virtual void VFC4();
    virtual void VFC8();
    virtual CCreatureModel* GetModel(); // +0xcc
    virtual void VFD0();
    virtual void VFD4();
    virtual void VFD8();
    virtual void VFDC();
    virtual void VFE0();
    virtual void VFE4();
    virtual void VFE8();
    virtual void VFEC();
    virtual void VFF0();
    virtual void VFF4();
    virtual void VFF8();
    virtual void VFFC();
    virtual void VF100();
    virtual void VF104();
    virtual void VF108();
    virtual void VF10C();
    virtual void VF110();
    virtual void VF114();
    virtual void VF118();
    virtual int GetCurrentStance(); // +0x11c

    unsigned char m_pad04[0x04];
    CGameObjectId m_idObject;          // +0x08
    unsigned char m_pad0C[0x350];
    int m_nWeaponState;                // +0x35c
    unsigned char m_pad360[0x1cc];
    int m_nCurrentAnim;                // +0x52c
    unsigned char m_pad530[0x58];
    int m_nDisableCombat;              // +0x588
    unsigned char m_pad58C[0xb4];
    int m_bInCombatStance;             // +0x640

    int HasEffect(int nEffect);
    void SetCombatFlag(int bFlag);
    void ApplyEffect(int nEffect, int a2, int a3, float fDuration);
    int IsMoving();
    void SetIdleMode(int bIdle);
    void PlayAnimation(int nAnim, float fSpeed, int a3, int a4, int a5);
    int IsInParty();
    const CGameObjectId& GetObjectId() const { return m_idObject; }
};

struct CCombatInputState {
    int m_nState;
};

struct CEncounterManager {
    void RemoveParticipant(CGameObjectId idObject);
};

struct CCombatManager {
    unsigned char m_pad00[0x08];
    CCombatInputState* m_pInputState;    // +0x08
    unsigned char m_pad0C[0x04];
    CEncounterManager* m_pEncounterMgr;  // +0x10

    const char* GetMoveAnimName(int nStyleId, int nMoveId);
};

struct CPartyManager {
    int GetMemberSlot(CCreature* pCreature);
    int IsSlotActive(int nSlot);
    void UpdateMemberCombatState(int nSlot, CCreature* pCreature, int bFlag);
    void SetSlotFlag(int nSlot, int bFlag);
};

struct CGameObjectArray {
    CPartyManager* GetPartyManager();
};

struct CGameApp {
    unsigned char m_pad00[0x20];
    float m_fDeltaTime;                  // +0x20
    unsigned char m_pad24[0x7c];
    CGameObjectArray* m_pObjectArray;    // +0xa0
    unsigned char m_padA4[0x08];
    CCombatManager* m_pCombatManager;    // +0xac

    CCombatManager* GetCombatManager() { return m_pCombatManager; }
};
extern CGameApp* g_pGameApp;

struct CCombatAction {
    int m_nStyleId;          // +0x00
    int m_nSubType;          // +0x04
    int m_nMoveId;           // +0x08
    unsigned char m_pad0C[0x14];
    int m_nCategory;         // +0x20
    unsigned char m_pad24[0x04];
    int m_bIsTransition;     // +0x28
    unsigned char m_pad2C[0x14];
};

struct CCombatActionQueue {
    CCombatAction m_aActions[11]; // +0x00 .. +0x2bf
    int m_nCount;                 // +0x2c0
    int m_nCurrentIndex;          // +0x2c4

    int GetCount();
    void Clear();
    void PopCurrent();
    CCombatAction& GetCurrent() { return m_aActions[m_nCurrentIndex]; }
    int GetCurrentStyle() const { return m_aActions[m_nCurrentIndex].m_nStyleId; }
    int GetCurrentMove() const { return m_aActions[m_nCurrentIndex].m_nMoveId; }
    int GetCurrentCategory() const { return m_aActions[m_nCurrentIndex].m_nCategory; }
    int GetCurrentTransition() const { return m_aActions[m_nCurrentIndex].m_bIsTransition; }
    int GetCurrentSubType() const { return m_aActions[m_nCurrentIndex].m_nSubType; }
};

struct CCombatController {
    CCreature* m_pCreature;           // +0x00
    int m_bCombatActive;              // +0x04
    unsigned char m_pad08[0x04];
    int m_nActiveState1;              // +0x0c
    int m_nActiveState2;              // +0x10
    CCombatActionQueue m_ActionQueue; // +0x14 .. +0x2db
    unsigned char m_pad2DC[0x40];
    float m_fTimer;                   // +0x31c
    unsigned char m_pad320[0x04];
    int m_nQueuedAction;              // +0x324
    unsigned char m_bQueuedFlag;      // +0x328
    unsigned char m_pad329[0x13];
    int m_bPendingAction;             // +0x33c
    unsigned char m_pad340[0x0c];
    int m_bCombatFinished;            // +0x34c

    void ExecuteNextAction(int a1, int a2);
    int CanExecutePendingAction();
    void ExecuteQueuedAction(int nAction, unsigned char bFlag);
    void UpdateActiveState(int a1);
    void HandleAnimEvent(const char* szEvent, int a2);
    void TransitionState(int nState, int bFlag);
    void StartIdleAction(int nStyleId, int a2, int a3);
    void OnExitCombat();
    void UpdateStanceVisual(int nStance);

    void Update();

    bool IsInCombat() {
        return m_ActionQueue.GetCount() > 0 ||
               ((m_nActiveState1 != 0 || m_nActiveState2 != 0) && m_bCombatActive != 0);
    }

    __forceinline void LeaveCombat() {
        if (!m_pCreature->IsMoving()) {
            if (m_pCreature->HasEffect(7) || m_pCreature->HasEffect(0x18)) {
                m_pCreature->PlayAnimation(0x17e, 1.0f, 0, 0, 0);
                m_pCreature->PlayAnimation(0x20, 1.0f, 0x20, 0, 0);
            } else if (m_pCreature->m_nCurrentAnim != 0x104) {
                m_pCreature->SetIdleMode(1);
            }
        }
        CCreature* pCreature = m_pCreature;
        m_bCombatFinished = 1;
        if (!pCreature->HasEffect(9) && !pCreature->HasEffect(8)) {
            m_ActionQueue.Clear();
            CGameObjectId id = m_pCreature->GetObjectId();
            CCombatManager* pCombatMgr = g_pGameApp->m_pCombatManager;
            pCombatMgr->m_pEncounterMgr->RemoveParticipant(id);
            OnExitCombat();
        }
        CCreatureModel* pModel = m_pCreature->GetModel();
        if (pModel) {
            CAnimController* pCtrl = pModel->GetAnimController(0xff);
            if (pCtrl && m_pCreature->m_bInCombatStance) {
                pCtrl->SetWeaponVisibility(m_pCreature->m_nWeaponState);
                m_pCreature->m_bInCombatStance = 0;
            }
            UpdateStanceVisual(m_pCreature->GetCurrentStance());
        }
        if (m_pCreature->IsInParty()) {
            CPartyManager* pParty = g_pGameApp->m_pObjectArray->GetPartyManager();
            int nSlot = pParty->GetMemberSlot(m_pCreature);
            if (pParty->IsSlotActive(nSlot)) {
                pParty->UpdateMemberCombatState(nSlot, m_pCreature, 1);
                pParty->SetSlotFlag(nSlot, 0);
            }
        }
    }
};

void CCombatController::Update() {
    int nOut1;
    int nOut2;

    if (m_bPendingAction) {
        m_bPendingAction = 0;
        ExecuteNextAction(0, 0);
    }

    if (m_pCreature->HasEffect(0x10) && CanExecutePendingAction() && !m_pCreature->HasEffect(0x1f)) {
        ExecuteQueuedAction(m_nQueuedAction, m_bQueuedFlag);
    }

    if (m_nActiveState1 != 0 || m_nActiveState2 != 0) {
        UpdateActiveState(0);
    }

    if (IsInCombat()) {
        if (m_fTimer >= 0.05f) {
            if (m_ActionQueue.GetCurrentStyle() != -1 &&
                m_ActionQueue.GetCurrentCategory() != 0xe) {
                const char* szAnimName = g_pGameApp->GetCombatManager()->GetMoveAnimName(
                    m_ActionQueue.GetCurrentStyle(),
                    m_ActionQueue.GetCurrentMove());
                char szEvent[256];
                if (m_ActionQueue.GetCurrentTransition()) {
                    CExoString sTranAnim;
                    sTranAnim.Format("%s%s", szAnimName, "tran");
                    int bPlaying = 0;
                    if (m_pCreature->GetModel()) {
                        bPlaying = m_pCreature->GetModel()->GetAnimController(0xff)->IsAnimPlaying(sTranAnim.CStr(), &nOut1, &nOut2);
                    }
                    if (bPlaying == 0) {
                        sprintf(szEvent, "done%s", sTranAnim.CStr());
                        HandleAnimEvent(szEvent, 0);
                    }
                } else {
                    if (!m_pCreature->GetModel()->GetAnimController(0xff)->IsAnimPlaying(szAnimName, &nOut1, &nOut2)) {
                        sprintf(szEvent, "done%s", szAnimName);
                        HandleAnimEvent(szEvent, 0);
                    } else {
                        int bBlocking = m_pCreature->GetModel()->GetAnimController(0xff)->IsAnimPlaying("blkl1", &nOut1, &nOut2);
                        if (bBlocking == 0) {
                            bBlocking = m_pCreature->GetModel()->GetAnimController(0xff)->IsAnimPlaying("blkr1", &nOut1, &nOut2);
                        }
                        if (bBlocking != 0 && (!m_pCreature->HasEffect(0x11) ||
                            (m_pCreature->IsPlayerControlled() && g_pGameApp->m_pCombatManager->m_pInputState->m_nState != 0x10))) {
                            m_pCreature->GetModel()->GetAnimController(0xff)->SetAnimState(0, 1.0f, 0, 0, -1.0f, 0);
                            if (m_pCreature->GetModel()->GetAnimController(0xfe)) {
                                m_pCreature->GetModel()->GetAnimController(0xfe)->SetAnimState(0, 1.0f, 0, 0, -1.0f, 0);
                            }
                            m_pCreature->SetCombatFlag(1);
                            TransitionState(2, 1);
                            m_bPendingAction = 1;
                        }
                    }
                }
            } else if (m_ActionQueue.GetCurrentCategory() == 0xe) {
                if (m_ActionQueue.GetCurrentStyle() == 3 &&
                    !m_pCreature->GetModel()->IsSubAnimPlaying(m_ActionQueue.GetCurrentSubType())) {
                    m_ActionQueue.PopCurrent();
                    if (m_ActionQueue.GetCount() == 0) {
                        StartIdleAction(m_ActionQueue.GetCurrentStyle(), 0, 0);
                    } else {
                        ExecuteNextAction(0, 0);
                    }
                } else if (m_ActionQueue.GetCurrentStyle() == 2 && !m_pCreature->HasEffect(0x10)) {
                    m_pCreature->ApplyEffect(0x10, 1, -1, 2.0f);
                }
            } else {
                m_ActionQueue.Clear();
                m_fTimer = 0.0f;
            }
        } else {
            m_fTimer += g_pGameApp->m_fDeltaTime;
        }
    } else if (m_pCreature->m_nDisableCombat == 0 && m_pCreature->m_bInCombatStance != 0 && !m_pCreature->HasEffect(8)) {
        LeaveCombat();
    }
}
