// Function: je_ui_0043fa80
// Address:  0x0043fa80 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:01:40.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043fa80
/*
 * Notes:
 * Transitions a creature combat state controller into a knockdown animation state, applying temporary combat effects and notifying the server combat coordinator (CCombatStateController::EnterKnockdownState, __thiscall, parameters int bForceAltAnim, int nOverrideAnimId). Initializes a 64-byte SCombatAnimRequest on the stack (m_nAnimId=-1, m_nSecondaryId=-1, m_fSpeed=1.0f, m_bLoopFlag=1, remaining fields zero). Applies three 2.0f-second effects (IDs 6, 7, and 24) to m_pOwner (+0x0), queries m_cTargetTracker (+0x14).FindByType(2), and updates SetCombatFlag(nTargetId != -1, 0). Selects m_nAnimId from nOverrideAnimId if positive; else randomized 0x3b/0x3c when bForceAltAnim is non-zero; else randomized 0x30/0x31 when m_pOwner->m_pStats (+0x524)->m_bIsHeavy (+0x54) == 0 and GetSizeScale() (vtable +0xdc) < 1.0f; else 0x30. Populates m_nOwnerToken (vtable +0x11c), m_bOwnerFlag (vtable +0x124), m_nPriority=10, m_bBlend=1, m_fBlendTime=0.4f, queues via QueueAnimRequest(&cReq, 0), and notifies g_pAppManager->m_pServerExoApp (+0xac)->m_pCombatCoordinator (+0xc)->NotifyKnockdown when nTargetId != -1.
 */

extern "C" int __cdecl rand();

struct SCombatAnimRequest {
    int m_nAnimId;
    int m_nSecondaryId;
    int m_nOwnerToken;
    unsigned char m_bOwnerFlag;
    float m_fSpeed;
    int m_nParam14;
    int m_nParam18;
    int m_bLoopFlag;
    int m_nPriority;
    int m_nParam24;
    int m_nParam28;
    int m_nParam2C;
    int m_bBlend;
    float m_fBlendTime;
    int m_nParam38;
    int m_nParam3C;

    SCombatAnimRequest() {
        m_nAnimId = -1;
        m_nSecondaryId = -1;
        m_nOwnerToken = 0;
        m_bOwnerFlag = 0;
        m_fSpeed = 1.0f;
        m_nParam14 = 0;
        m_nParam18 = 0;
        m_bLoopFlag = 1;
        m_nPriority = 0;
        m_nParam24 = 0;
        m_nParam28 = 0;
        m_nParam2C = 0;
        m_bBlend = 0;
        m_fBlendTime = 0.0f;
        m_nParam38 = 0;
        m_nParam3C = 0;
    }
};

struct CCreatureCombatStats {
    int m_nPad00[21];
    int m_bIsHeavy;
};

class CCreatureObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual float GetSizeScale();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual int GetAnimToken();
    virtual void Slot72();
    virtual unsigned char GetAnimFlag();

    int m_nPad04[328];
    CCreatureCombatStats* m_pStats;

    void ApplyEffect(int nEffectType, int nSubType, int nDurationFlag, float fDuration);
};

class CCombatTargetTracker {
public:
    int FindByType(int nType);
};

class CCombatCoordinator {
public:
    void NotifyKnockdown(int nTargetId, CCreatureObject* pOwner);
};

class CServerExoApp {
public:
    int m_nPad00[3];
    CCombatCoordinator* m_pCombatCoordinator;
};

class CAppManager {
public:
    int m_nPad00[43];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CCombatStateController {
public:
    CCreatureObject* m_pOwner;
    int m_nPad04[4];
    CCombatTargetTracker m_cTargetTracker;

    void SetCombatFlag(int bHasTarget, int nMode);
    void QueueAnimRequest(SCombatAnimRequest* pReq, int nFlags);
    void EnterKnockdownState(int bForceAltAnim, int nOverrideAnimId);
};

void CCombatStateController::EnterKnockdownState(int bForceAltAnim, int nOverrideAnimId) {
    SCombatAnimRequest cReq;
    m_pOwner->ApplyEffect(6, 0, -1, 2.0f);
    m_pOwner->ApplyEffect(7, 0, -1, 2.0f);
    m_pOwner->ApplyEffect(24, 1, -1, 2.0f);
    int nTargetId = m_cTargetTracker.FindByType(2);
    if (nTargetId != -1) {
        SetCombatFlag(1, 0);
    } else {
        SetCombatFlag(0, 0);
    }
    if (nOverrideAnimId > 0) {
        cReq.m_nAnimId = nOverrideAnimId;
    } else if (bForceAltAnim != 0) {
        cReq.m_nAnimId = (rand() % 2 != 0) ? 0x3c : 0x3b;
    } else if (m_pOwner->m_pStats->m_bIsHeavy != 0 || m_pOwner->GetSizeScale() >= 1.0f) {
        cReq.m_nAnimId = 0x30;
    } else {
        cReq.m_nAnimId = (rand() % 2 != 0) ? 0x31 : 0x30;
    }
    cReq.m_nOwnerToken = m_pOwner->GetAnimToken();
    cReq.m_bOwnerFlag = m_pOwner->GetAnimFlag();
    cReq.m_bBlend = 1;
    cReq.m_nPriority = 10;
    cReq.m_fBlendTime = 0.4f;
    QueueAnimRequest(&cReq, 0);
    if (nTargetId != -1) {
        g_pAppManager->m_pServerExoApp->m_pCombatCoordinator->NotifyKnockdown(nTargetId, m_pOwner);
    }
}
