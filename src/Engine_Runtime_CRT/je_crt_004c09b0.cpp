// Function: je_crt_004c09b0
// Address:  0x004c09b0 (4584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:12:44.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c09b0
/*
 * Notes:
 * CCreature::EventHandler (Server Creature Event Dispatcher)
 * 
 * Role & Subsystem:
 * Central server-side event dispatcher for CCreature (derived from CGameObject) in the Aurora server loop. Validates that the creature's area matches the module's active area before processing queued engine events.
 * 
 * Parameters & Key Offsets:
 * - this (CCreature*): CGameObject fields (+0x04 m_nFlags, +0x08 m_oid, +0x20 m_sTag, +0x2c m_oidKiller, +0x30 m_oidDamager, +0x44 m_vPosition, +0x50 m_vOrientation) and CCreature fields (+0x37c m_pEffect, +0x3fc m_oidPerceived, +0x4d0 m_nDeathState, +0x520 m_pModel, +0x528 m_animController, +0x550 m_pCollision, +0x678 m_statusEffects, +0x704 m_nCustomParam, +0x74c..+0x754 fade state/timestamps, +0x794 m_bDecayable, +0x7d0 m_nVOPrimeAttempts, +0x7d4 m_bHasAnimState).
 * - nEventId, oidCaller, eventData (CEventData), nCalendarDay, nTimeOfDay.
 * 
 * Behavior & Modding Hooks:
 * Handles TimedEvent (RunScriptSituation), Destroy (blocked on PCs, otherwise RemoveFromArea + DestroyObject), ForcedAction (AI CheckArea + ExecuteForcedAction for type 5), BodyBag (replaces model, plays anim 0xdc if animated, applies area tint, disables collision, frees effect), and ScriptEvent switch on CScriptEvent::m_nType: scripts (cases 1, 2, 4, 8, 11, 19, 30, 31, 38), conversation/bark VO priming up to 300 retries with default script "W_G0_Conversat" (cases 7, 44), death/killer tracking with non-PC CBodyBag drop and appearance.2da DeathType fade timing (case 10), and OnDead decay/headless fade + 6000ms BodyBagModel scheduling (case 39). Exact codegen relies on inline subsystem getters, forceinline CSoundBank::IsPrimed, implicit CEventData conversions, and CObjectId::operator=.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nStringId;

    CExoString();
    CExoString(const char* szSource);
    CExoString(int nValue);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* szOther);
    CExoString operator+(const CExoString& sOther) const;
    int operator!=(const char* szOther) const;
    int IsEmpty() const;
    const char* CStr() const;
};

class CResRef {
public:
    int m_nData[4]; // 16 bytes

    CResRef(const CExoString& sStr);
    CResRef(const char* szStr);

    void GetResRefStr(CExoString* pOut) const;
    const char* GetResRefStrSimple() const;
    int IsValid() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
    void __cdecl WriteToLogFile(const char* szFormat, ...);
};

class CExoBase {
public:
    int m_pad00[2];
    CExoDebug* m_pDebug; // +0x08

    CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

class C2DA {
public:
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
    int GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
};

class C2DAManager {
public:
    C2DA* GetAppearance2DA(); // 0x40ab00
};

class CRules {
public:
    C2DAManager* m_p2DAManager; // +0x00

    C2DAManager* Get2DAManager() { return m_p2DAManager; }
};

extern CRules* g_pRules;

extern void __cdecl DebugPrint(const char* szFormat, ...);

struct CObjectId {
    unsigned long m_nId;

    CObjectId& operator=(const CObjectId& other) {
        m_nId = other.m_nId;
        return *this;
    }
    CObjectId& operator=(unsigned long nId) {
        m_nId = nId;
        return *this;
    }
};

struct CVector {
    float x;
    float y;
    float z;
};

class CForcedAction {
public:
    int m_nType;              // +0x00
    unsigned short m_nAreaId; // +0x04
};

class CScriptEvent {
public:
    unsigned short m_nType; // +0x00
    ~CScriptEvent();

    int GetInteger(int nIndex);
    CExoString GetString(int nIndex);
};

class CEventData {
public:
    int m_nType;
    void* m_pData;

    CEventData(CScriptEvent* pEvent);
    CEventData(CResRef* pResRef);
    ~CEventData();

    void Clear();
    void Cleanup();
    void* GetTimedEventData();
    CScriptEvent* GetScriptEvent();
    CResRef* GetResRef();
    CForcedAction* GetForcedAction();
};

class CVirtualMachine {
public:
    void RunScript(const CExoString& sScript, unsigned long oidTarget, int bFlag);
    void RunScriptSituation(void* pSituation, unsigned long oidTarget, int bFlag);
};

class CSoundStream {
public:
    int m_pad00[8];
    int m_bPrimed; // +0x20
};

class CSoundBank {
public:
    int m_pad00;
    CSoundStream* m_pStream; // +0x04

    __forceinline int IsPrimed() {
        return m_pStream && m_pStream->m_bPrimed;
    }
};

class CCreatureAI {
public:
    int m_pad00[3];
    int m_bAlertFlag;              // +0x0c
    int m_pad10[19];
    unsigned long m_oidConvTarget; // +0x5c
    int m_pad60[4];
    int m_bConvPrivate;            // +0x70
    int m_pad74[37];
    int m_nUserDefined;            // +0x108
    int m_pad10c[3];
    CSoundBank* m_pSoundBank;      // +0x118

    int CheckArea(unsigned short nAreaId);
    void SetDialogResRef(const CResRef& resDialog);
    void SetConvTarget(unsigned long oid) { m_oidConvTarget = oid; }
};

class CInventory {
public:
    int m_pad00;
    int m_nItemCount; // +0x04
};

class CBodyBag {
public:
    int m_pad00[34]; // 0x88 bytes

    CBodyBag();
    void Init(CInventory* pInv, CVector* pPos, CVector* pOrient);
    void Spawn();
};

class CVisualObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void SetTint(int nTint); // +0x08
};

class CModel {
public:
    int m_pad00[37]; // 0x98 bytes with vtable (4 + 37*4 = 152)

    CModel();
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void LoadModel(CResRef resModel, int nFlags); // +0x18
};

class CAnimController {
public:
    void PlayAnim(int nAnimId, float fSpeed, int a, int b, int c);
};

class CCollisionObject {
public:
    void SetEnabled(int bEnabled);
};

class CCreatureEffect {
public:
    virtual ~CCreatureEffect();
};

class CStatusEffectList {
public:
    int HasEffect(int nEffectId);
};

class CArea {
public:
    int m_pad00[2];
    unsigned long m_oid; // +0x08
    int m_pad0c[111];
    int m_nTint;         // +0x1c8
    int GetTint() { return m_nTint; }
};

class CPlayerCreature {
public:
    int CheckPerception(unsigned long oidTarget, int a, int b, int c);
};

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual CPlayerCreature* AsPC(); // +0x28 (slot 10)
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual CInventory* GetInventory(); // +0x78 (slot 30)
    virtual CCreatureAI* GetAI();       // +0x7c (slot 31)
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void RemoveFromArea(int bFlag); // +0xb0 (slot 44)
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual CResRef* GetEventScript(int nEventIndex); // +0xc0 (slot 48)
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual CVisualObject* GetVisualObject(); // +0xcc (slot 51)

    unsigned int m_nFlags;     // +0x04
    unsigned long m_oid;       // +0x08
    int m_pad0c[5];
    CExoString m_sTag;         // +0x20..+0x2b
    CObjectId m_oidKiller;     // +0x2c
    CObjectId m_oidDamager;    // +0x30
    int m_pad34[4];
    CVector m_vPosition;       // +0x44..+0x4f
    CVector m_vOrientation;    // +0x50..+0x5b

    void SetVOFlag(int bFlag);
    unsigned long GetObjectId() { return m_oid; }
};

class CEventQueue {
public:
    void AddEvent(unsigned long nDay, unsigned long nTime, const unsigned long* pCaller, const unsigned long* pTarget, unsigned long nEventId, CEventData eventData);
};

class CModule {
public:
    CArea* GetCurrentArea();
    CGameObject* GetPC();
    void DestroyObject(const unsigned long& oid);
    CGameObject* GetGameObject(const unsigned long* pOid);
};

class CServerTimer {
public:
    unsigned __int64 GetTime();
};

struct CDeathTypeEntry {
    int m_bNoFade;      // +0x00
    int m_nDelay;       // +0x04
    int m_nDuration;    // +0x08
    int m_pad0c[2];
    int m_bFadeOnDeath; // +0x14
};

class CDeathTypeTable {
public:
    CDeathTypeEntry* GetEntry(int nDeathType);
};

class CServerApp {
public:
    int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CModule* m_pModule;                 // +0xa0
    int m_padA4;
    CEventQueue* m_pEventQueue;         // +0xa8
    int m_padAC[9];
    CServerTimer* m_pTimer;             // +0xd0
    int m_padD4[15022];
    CDeathTypeTable m_deathTypes;       // +0xeb8c

    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CModule* GetModule() { return m_pModule; }
    CEventQueue* GetEventQueue() { return m_pEventQueue; }
    CServerTimer* GetTimer() { return m_pTimer; }
};

extern CServerApp* g_pServer;

extern unsigned long g_nEventTimedEvent;
extern unsigned long g_nEventScript;
extern unsigned long g_nEventForcedAction;
extern unsigned long g_nEventDestroy;
extern unsigned long g_nEventBodyBag;

class CCreature : public CGameObject {
public:
    int m_pad5c[200];                   // +0x5c..+0x37b
    CCreatureEffect* m_pEffect;         // +0x37c
    int m_pad380[31];                   // +0x380..+0x3fb
    unsigned long m_oidPerceived;       // +0x3fc
    int m_pad400[52];                   // +0x400..+0x4cf
    int m_nDeathState;                  // +0x4d0
    int m_pad4d4[19];                   // +0x4d4..+0x51f
    CModel* m_pModel;                   // +0x520
    int m_pad524;                       // +0x524
    CAnimController m_animController;   // +0x528
    int m_pad52c[9];                    // +0x52c..+0x54f
    CCollisionObject* m_pCollision;     // +0x550
    int m_pad554[73];                   // +0x554..+0x677
    CStatusEffectList m_statusEffects;  // +0x678
    int m_pad67c[34];                   // +0x67c..+0x703
    int m_nCustomParam;                 // +0x704
    int m_pad708[17];                   // +0x708..+0x74b
    int m_bFadingOut;                   // +0x74c
    unsigned long m_nFadeStartTime;     // +0x750
    unsigned long m_nFadeEndTime;       // +0x754
    int m_pad758[15];                   // +0x758..+0x793
    int m_bDecayable;                   // +0x794
    int m_pad798[14];                   // +0x798..+0x7cf
    int m_nVOPrimeAttempts;             // +0x7d0
    int m_bHasAnimState;                // +0x7d4

    CArea* GetArea();
    int GetAppearanceType();
    void DestroyModel();
    void ExecuteForcedAction(CForcedAction* pAction);
    void StartBark(const CExoString& sBark, unsigned long oidPC, int nFlag);
    void RemoveStatusEffect(int nEffectId, int a, int b, float fDuration);

    void EventHandler(unsigned long nEventId, unsigned long oidCaller, CEventData eventData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
};

void CCreature::EventHandler(unsigned long nEventId, unsigned long oidCaller, CEventData eventData, unsigned long nCalendarDay, unsigned long nTimeOfDay) {
    CArea* pCurrentArea = g_pServer->GetModule()->GetCurrentArea();
    if (GetArea()->m_oid != pCurrentArea->m_oid) {
        eventData.Cleanup();
        return;
    }

    if (nEventId == g_nEventTimedEvent) {
        void* pTimed = eventData.GetTimedEventData();
        if (pTimed) {
            g_pServer->GetVM()->RunScriptSituation(pTimed, GetObjectId(), 1);
            eventData.Clear();
        }
    } else if (nEventId == g_nEventDestroy) {
        if (AsPC()) {
            g_pExoBase->GetDebug()->WriteToLogFile(
                "Creature: %x Tag: %s Received Destroy Event but cannot be destroyed, 'cuz it's a PC!",
                m_oid, m_sTag.CStr());
        } else {
            RemoveFromArea(0);
            g_pServer->GetModule()->DestroyObject(m_oid);
        }
    } else if (nEventId == g_nEventForcedAction) {
        CForcedAction* pAction = eventData.GetForcedAction();
        if (!pAction) {
            g_pExoBase->GetDebug()->Assert(0x1bc6, ".\\ccreature.cpp",
                "CCreature::EventHandler processing an event without a CForcedAction when one is expected.");
        }
        unsigned short nAreaId = pAction->m_nAreaId;
        if (GetAI() && GetAI()->CheckArea(nAreaId)) {
            g_pExoBase->GetDebug()->WriteToLogFile("Force Action: %s\n", m_sTag.CStr());
            if (pAction->m_nType == 5) {
                ExecuteForcedAction(pAction);
            }
        }
        delete pAction;
    } else if (nEventId == g_nEventBodyBag) {
        CResRef* pResRef = eventData.GetResRef();
        if (pResRef && pResRef->IsValid()) {
            DestroyModel();
            m_pModel = new CModel();
            m_pModel->LoadModel(*pResRef, 0xff);
            if (m_bHasAnimState) {
                m_nFlags &= ~0x10;
                m_animController.PlayAnim(0xdc, 1.0f, 0, 0, 0);
            }
            GetVisualObject()->SetTint(GetArea()->GetTint());
            m_pCollision->SetEnabled(0);
            if (m_pEffect) {
                delete m_pEffect;
                m_pEffect = 0;
            }
        }
        delete pResRef;
    } else if (nEventId == g_nEventScript) {
        CExoString sScriptName;
        CVirtualMachine* pVM = g_pServer->GetVM();
        CScriptEvent* pScriptEvent = eventData.GetScriptEvent();
        if (!pScriptEvent) {
            g_pExoBase->GetDebug()->Assert(0x1bf2, ".\\ccreature.cpp",
                "CCreature::EventHandler processing an event without a CScriptEvent when one is expected.");
        }

        switch (pScriptEvent->m_nType) {
        case 8:
            if (!AsPC()) {
                CResRef* pScript = GetEventScript(0x14);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            GetAI()->m_bAlertFlag = 1;
            break;

        case 1:
            if (!AsPC()) {
                CResRef* pScript = GetEventScript(0xf);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 2:
            if (!AsPC()) {
                CResRef* pScript = GetEventScript(0x18);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 30:
            if (!AsPC()) {
                CResRef* pScript = GetEventScript(7);
                CGameObject* pCaller = g_pServer->GetModule()->GetGameObject(&oidCaller);
                if (pCaller && pCaller->AsPC() && pCaller->AsPC()->CheckPerception(GetObjectId(), 0, 0, 0)) {
                    if (pScript) {
                        pScript->GetResRefStr(&sScriptName);
                        g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                    }
                }
            }
            break;

        case 31:
            if (!AsPC()) {
                m_oidPerceived = oidCaller;
                CResRef* pScript = GetEventScript(0x16);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 7: {
            CGameObject* pCaller = g_pServer->GetModule()->GetGameObject(&oidCaller);
            if (!pScriptEvent->GetInteger(0)) {
                if (GetAI()->m_pSoundBank && !GetAI()->m_pSoundBank->IsPrimed()) {
                    if (m_nVOPrimeAttempts < 300) {
                        g_pServer->GetEventQueue()->AddEvent(0, 1, &oidCaller, &m_oid, g_nEventScript, pScriptEvent);
                        m_nVOPrimeAttempts++;
                        return;
                    }
                    g_pExoBase->GetDebug()->Assert(0x1c53, ".\\ccreature.cpp",
                        (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ")
                         + 300 + " attempts, continuing without VO.").CStr());
                }
            } else {
                if (pCaller && pCaller->GetAI()->m_pSoundBank && !pCaller->GetAI()->m_pSoundBank->IsPrimed()) {
                    if (m_nVOPrimeAttempts < 300) {
                        g_pServer->GetEventQueue()->AddEvent(0, 1, &oidCaller, &m_oid, g_nEventScript, pScriptEvent);
                        m_nVOPrimeAttempts++;
                        return;
                    }
                    g_pExoBase->GetDebug()->Assert(0x1c68, ".\\ccreature.cpp",
                        (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ")
                         + 300 + " attempts, continuing without VO.").CStr());
                }
            }
            m_nVOPrimeAttempts = 0;
            SetVOFlag(0);
            if (pCaller) {
                pCaller->SetVOFlag(0);
            }
            GetAI()->SetConvTarget(oidCaller);
            GetAI()->SetDialogResRef(pScriptEvent->GetString(0));
            GetAI()->m_bConvPrivate = pScriptEvent->GetInteger(1);

            CResRef* pConvScript = GetEventScript(0xd);
            CExoString sConvScript;
            if (pConvScript) {
                sConvScript = pConvScript->GetResRefStrSimple();
            }
            if (sConvScript.IsEmpty()) {
                sConvScript = "W_G0_Conversat";
            }
            g_pExoBase->GetDebug()->WriteToLogFile("%x: Conversation Event Received, running script %s\n", m_oid, sConvScript.CStr());
            pVM->RunScript(sConvScript, GetObjectId(), 1);
            break;
        }

        case 44:
            if (GetAI()->m_pSoundBank && !GetAI()->m_pSoundBank->IsPrimed()) {
                if (m_nVOPrimeAttempts < 300) {
                    g_pServer->GetEventQueue()->AddEvent(0, 1, &oidCaller, &m_oid, g_nEventScript, pScriptEvent);
                    m_nVOPrimeAttempts++;
                    return;
                }
                g_pExoBase->GetDebug()->Assert(0x1c9b, ".\\ccreature.cpp",
                    (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ")
                     + 300 + " attempts, continuing without VO.").CStr());
            }
            m_nVOPrimeAttempts = 0;
            SetVOFlag(0);
            StartBark(pScriptEvent->GetString(0), g_pServer->m_pModule->GetPC()->GetObjectId(), pScriptEvent->GetInteger(0));
            break;

        case 4:
            m_oidDamager = oidCaller;
            {
                CResRef* pScript = GetEventScript(4);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 10:
            m_oidKiller = oidCaller;
            if (!AsPC() && GetInventory()->m_nItemCount > 0) {
                CBodyBag* pBag = new CBodyBag();
                pBag->Init(GetInventory(), &m_vPosition, &m_vOrientation);
                pBag->Spawn();
            }
            {
                CResRef* pScript = GetEventScript(5);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            if (m_bDecayable) {
                CExoString sUnused;
                int nDeathType = 0;
                if (g_pRules->Get2DAManager()->GetAppearance2DA()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType)) {
                    CDeathTypeEntry* pEntry = g_pServer->m_deathTypes.GetEntry(nDeathType);
                    if (!pEntry->m_bNoFade && pEntry->m_bFadeOnDeath) {
                        m_bFadingOut = 1;
                        unsigned long nNow = (unsigned long)(g_pServer->GetTimer()->GetTime() / 1000);
                        m_nFadeStartTime = nNow + pEntry->m_nDelay;
                        m_nFadeEndTime = m_nFadeStartTime + pEntry->m_nDuration;
                    }
                }
            }
            break;

        case 39:
            if (m_bDecayable && !m_statusEffects.HasEffect(0x39)) {
                CExoString sBodyBag;
                int nDeathType = 0;
                if (g_pRules->Get2DAManager()->GetAppearance2DA()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType)) {
                    CDeathTypeEntry* pEntry = g_pServer->m_deathTypes.GetEntry(nDeathType);
                    if (!pEntry->m_bNoFade && !pEntry->m_bFadeOnDeath) {
                        m_bFadingOut = 1;
                        unsigned long nNow = (unsigned long)(g_pServer->GetTimer()->GetTime() / 1000);
                        m_nFadeStartTime = nNow + pEntry->m_nDelay;
                        m_nFadeEndTime = m_nFadeStartTime + pEntry->m_nDuration;
                    }
                }
                if (!m_bFadingOut && g_pRules->Get2DAManager()->GetAppearance2DA()->GetCExoStringEntry(GetAppearanceType(), "BodyBagModel", &sBodyBag)) {
                    CResRef* pBagRes = new CResRef(sBodyBag.CStr());
                    g_pServer->GetEventQueue()->AddEvent(0, 6000, &m_oid, &m_oid, g_nEventBodyBag, pBagRes);
                }
            } else {
                RemoveStatusEffect(0x39, 0, -1, 2.0f);
                if (!m_bDecayable && m_nDeathState == 7) {
                    DebugPrint("ON_DEAD: Fading out Headless bodies!\n");
                    CExoString sBodyBag;
                    int nDeathType = 0;
                    if (g_pRules->Get2DAManager()->GetAppearance2DA()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType)) {
                        CDeathTypeEntry* pEntry = g_pServer->m_deathTypes.GetEntry(nDeathType);
                        if (!pEntry->m_bNoFade && !pEntry->m_bFadeOnDeath) {
                            m_bFadingOut = 1;
                            unsigned long nNow = (unsigned long)(g_pServer->GetTimer()->GetTime() / 1000);
                            m_nFadeStartTime = nNow + pEntry->m_nDelay;
                            m_nFadeEndTime = m_nFadeStartTime + pEntry->m_nDuration;
                        }
                    }
                    if (!m_bFadingOut && g_pRules->Get2DAManager()->GetAppearance2DA()->GetCExoStringEntry(GetAppearanceType(), "BodyBagModel", &sBodyBag)) {
                        CResRef* pBagRes = new CResRef(sBodyBag.CStr());
                        g_pServer->GetEventQueue()->AddEvent(0, 6000, &m_oid, &m_oid, g_nEventBodyBag, pBagRes);
                    }
                }
            }
            {
                CResRef* pScript = GetEventScript(0x1a);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 11:
            GetAI()->m_nUserDefined = pScriptEvent->GetInteger(0);
            {
                CResRef* pScript = GetEventScript(3);
                if (pScript) {
                    pScript->GetResRefStr(&sScriptName);
                    g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
                }
            }
            break;

        case 19:
            sScriptName = pScriptEvent->GetString(0);
            m_nCustomParam = pScriptEvent->GetInteger(0);
            if (sScriptName != "") {
                g_pServer->GetVM()->RunScript(sScriptName, GetObjectId(), 1);
            }
            break;

        case 38: {
            CExoString sRun = pScriptEvent->GetString(0);
            g_pServer->GetVM()->RunScript(sRun, GetObjectId(), 1);
            break;
        }

        default:
            break;
        }

        delete pScriptEvent;
    }

    eventData.Cleanup();
}
