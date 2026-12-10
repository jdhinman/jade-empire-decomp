// Function: je_anim_004aba50
// Address:  0x004aba50 (1741 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:32:42.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aba50
/*
 * Notes:
 * CArtPlaceable::EventHandler (artplaceable.cpp) dispatches server AI and script events targeted at interactive art placeables in the Jade Empire Aurora Engine.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`CArtPlaceable*`): inherits `CGameObject` with flags at +0x04 (`0x20` = invulnerable/immortal), self `CObjectHandle` at +0x08, parent `CArea*` at +0x1c (`+0x14c` damage suppression, `+0x150` cutscene/area pause flag), tag `CExoString` at +0x20, `m_oidLastKiller` at +0x2c, `m_oidLastDamager` at +0x30, destruction state `m_nState28C` at +0x28c (`2` = destroyed), `m_oidLastClickedBy` at +0x3c4, hit points `m_nHitPoints` at +0x43c, and animation flag `m_nFlag46C` at +0x46c. Virtual methods: `AsCreature` (+0x28), `GetDialogComponent` (+0x7c), `OnDestroy` (+0xb0), `GetEventScript` (+0xc0).
 * - Arguments (`__thiscall`, `ret 0x18`): `(unsigned long nEventId, CObjectHandle oidCaller, CEventData eventData, unsigned long nCalendarDay, unsigned long nTimeOfDay)`.
 * 
 * Algorithm & Side Effects:
 * 1. If `nEventId == g_nEventRunScript`, extracts a direct script string from `eventData`, executes it via `CVirtualMachine::RunScriptDirect`, and clears the script payload.
 * 2. If `nEventId == g_nEventDestroy`, invokes `OnDestroy(0)`.
 * 3. If `nEventId == g_nEventScriptEvent`, extracts the `CScriptEvent*` (asserting at `artplaceable.cpp:0x33e` if null) and dispatches its 16-bit `m_nType` via a 45-entry indirect jump table covering 17 active event types (`0, 4, 7, 8, 10, 11, 18, 22, 23, 24, 25, 26, 29, 30, 34, 40, 44`):
 *    - Event 4 (damaged): records `m_oidLastDamager`, fetches script slot 4, decrements `m_nHitPoints` unless invulnerable or area-suppressed, and on reaching `<= 0` while not destroyed (`m_nState28C != 2`) plays `"destroyed"` and queues a type-10 death `CScriptEvent`.
 *    - Event 7 & 44 (conversation / player conversation): requeues the event with delay `1` if the active conversation node is not ready; otherwise resets dialog state, configures speaker/resref/flags (for event 7, running slot 13 or fallback `"W_G0_Conversat"` and logging via `CExoDebug::Log`), or starts a player conversation (event 44).
 *    - Event 8 (spawn/init), 25 (heartbeat/update, guarded by `m_nFlag46C` and `IsAreaCutsceneActive()`), 30 (clicked/used, falling back to `HandleDefaultClick()`), and 10 other script-slot lookups (`0, 3, 5, 6, 8, 9, 10, 11, 12, 14, 27`).
 * 4. Post-switch, if `pScriptResRef` is non-null, verifies caller creature range for click events (event 30), logging diagnostics on failure, otherwise converts the resref to `sScript` and runs it via `CVirtualMachine::RunScript`. Finally deletes `pEvent` and calls `eventData.Clear()`.
 * 
 * Compiler Codegen Notes:
 * - 6 SEH unwind states (`0x44` stack frame): by-value `eventData` (+0x10), `sScript` (-0x4c), `new CScriptEvent()` guard (-0x50), `GetString(0)` temp in case 7 (-0x34), `sConvScript` (-0x40), and `GetString(0)` temp in case 44 (-0x28).
 * - Non-trivial copy constructor on `CEventData` constructs outgoing `CEventData(pEvent)` arguments in-place on the stack (`sub esp, 8; mov ecx, esp`).
 * - Defining `CArtPlaceable::IsAreaCutsceneActive()` out-of-line in the same TU preserves `ecx` across the call before `UpdatePostEvent()`.
 * - Inline helpers `IsNotDestroyed()`, `CGameEngine::GetAIMaster()` / `GetObjectTable()`, `StartPlayerConversation()`, and `CObjectHandle::Assign()` reproduce exact constant-zero enregistration (`xor ebp, ebp`), tail-merging across switch cases, and instruction scheduling for a 484/484 exact match.
 */

#pragma inline_depth(255)
struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nHash;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szStr);
    const char* CStr() const;
    int IsEmpty() const;
};

struct CExoResRef {
    int m_nData[4];

    CExoResRef(const CExoString& sStr);
    void ToString(CExoString& sOut) const;
    const char* GetStringCopy() const;
};

struct CObjectHandle {
    unsigned long m_nId;
    __forceinline CObjectHandle& Assign(const CObjectHandle& r) { m_nId = r.m_nId; return *this; }
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void __cdecl Log(const char* szFmt, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern void __cdecl LogPrintf(const char* szFmt, ...);

struct CScriptEvent {
    unsigned short m_nType;
    unsigned char m_pad02[0x32];

    CScriptEvent();
    ~CScriptEvent();
    int GetInteger(int nIndex);
    CExoString GetString(int nIndex);
    void SetObject(int nIndex, CObjectHandle oidObj);
};

struct CEventData {
    int m_nType;
    void* m_pData;

    CEventData(CScriptEvent* pEvent);
    CEventData(const CEventData& rOther);
    ~CEventData();
    void ClearScript();
    void Clear();
    CExoString* GetScriptString();
    CScriptEvent* ExtractScriptEvent();
};

struct CConvNode {
    unsigned char m_pad00[0x20];
    int m_bActive;
};

struct CConversation {
    unsigned char m_pad00[0x04];
    CConvNode* m_pNode;

    __forceinline int IsActive() const {
        return m_pNode && m_pNode->m_bActive;
    }
};

struct CDialogComponent {
    unsigned char m_pad00[0x0c];
    int m_nState0C;
    unsigned char m_pad10[0x4c];
    CObjectHandle m_oidSpeaker;         // +0x5c
    unsigned char m_pad60[0x10];
    int m_nConvFlag;                    // +0x70
    unsigned char m_pad74[0xa4];
    CConversation* m_pConv;             // +0x118

    void SetConvResRef(const CExoResRef& rResRef);
};

struct CCreature {
    int IsInRange(CObjectHandle oidTarget, int nA, int nB, int nC);
};

struct CGameObject {
    unsigned long m_nFlags04;           // +0x04
    CObjectHandle m_oidSelf;            // +0x08

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CCreature* AsCreature();    // +0x28
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CDialogComponent* GetDialogComponent(); // +0x7c

    void SetDialogState(int nState);
};

struct CArea {
    unsigned char m_pad00[0x14c];
    int m_nFlag14C;                     // +0x14c
    int m_nFlag150;                     // +0x150
};

struct CVirtualMachine {
    void RunScript(const CExoString* pScript, CObjectHandle oidTarget, int bFlag);
    void RunScriptDirect(const CExoString* pScript, CObjectHandle oidTarget, int bFlag);
};

struct CObjectTable {
    CGameObject* GetObject(const CObjectHandle& rOid);
    CGameObject* GetPlayer();
};

struct CAIMaster {
    void AddEvent(unsigned long nCalendarDay, unsigned long nTimeOfDay,
                  const CObjectHandle& rCaller, const CObjectHandle& rTarget,
                  unsigned long nEventId, CEventData data);
};

struct CGameEngine {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CObjectTable* m_pObjectTable;       // +0xa0
    unsigned char m_padA4[0x04];
    CAIMaster* m_pAIMaster;             // +0xa8
    __forceinline CAIMaster* GetAIMaster() { return m_pAIMaster; }
    __forceinline CObjectTable* GetObjectTable() { return m_pObjectTable; }
};

extern CGameEngine* g_pGameEngine;
extern unsigned long g_nEventRunScript;
extern unsigned long g_nEventScriptEvent;
extern unsigned long g_nEventDestroy;
extern int g_nDefaultAnimParam;

struct CArtPlaceable : CGameObject {
    unsigned char m_pad0C[0x10];
    CArea* m_pArea;                     // +0x1c
    CExoString m_sTag;                  // +0x20
    CObjectHandle m_oidLastKiller;      // +0x2c
    CObjectHandle m_oidLastDamager;     // +0x30
    unsigned char m_pad34[0x258];
    int m_nState28C;                    // +0x28c
    unsigned char m_pad290[0x134];
    CObjectHandle m_oidLastClickedBy;   // +0x3c4
    unsigned char m_pad3C8[0x74];
    int m_nHitPoints;                   // +0x43c
    unsigned char m_pad440[0x2c];
    int m_nFlag46C;                     // +0x46c

    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void OnDestroy(int nFlag);              // +0xb0
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual CExoResRef* GetEventScript(int nSlot);  // +0xc0

    void HandleDefaultClick();
    int IsAreaCutsceneActive();
    void UpdatePostEvent();
    void PlayAnimation(const char* szAnim, int nParam, int bFlag);
    __forceinline int IsNotDestroyed() const { return m_nState28C != 2; }
    __forceinline CObjectHandle GetObjectId() const { return m_oidSelf; }
    void StartConversation(const CExoString& sConv, CObjectHandle oidTarget, int bFlag);
    __forceinline void StartPlayerConversation(const CExoString& sConv, CScriptEvent* pEvent) {
        CObjectHandle oidPlayer = g_pGameEngine->m_pObjectTable->GetPlayer()->m_oidSelf;
        StartConversation(sConv, oidPlayer, pEvent->GetInteger(0));
    }
    void EventHandler(unsigned long nEventId, CObjectHandle oidCaller,
                      CEventData eventData, unsigned long nCalendarDay,
                      unsigned long nTimeOfDay);
};

__declspec(noinline) int CArtPlaceable::IsAreaCutsceneActive() {
    if (m_pArea) {
        return m_pArea->m_nFlag150;
    }
    return 0;
}

void CArtPlaceable::EventHandler(unsigned long nEventId, CObjectHandle oidCaller,
                                 CEventData eventData, unsigned long nCalendarDay,
                                 unsigned long nTimeOfDay) {
    CExoString sScript;

    if (nEventId == g_nEventRunScript) {
        CExoString* pScript = eventData.GetScriptString();
        if (pScript) {
            CObjectHandle oidSelf = m_oidSelf;
            CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
            pVM->RunScriptDirect(pScript, oidSelf, 1);
            eventData.ClearScript();
        }
    }

    if (nEventId == g_nEventDestroy) {
        OnDestroy(0);
    }

    if (nEventId == g_nEventScriptEvent) {
        CScriptEvent* pEvent = eventData.ExtractScriptEvent();
        if (!pEvent) {
            g_pExoBase->m_pDebug->Assert(0x33e, ".\\artplaceable.cpp",
                "CArtPlaceable::EventHandler processing an event without a CScriptEvent when one was expected.");
        }

        CExoResRef* pScriptResRef = 0;
        unsigned short nSubEvent = pEvent->m_nType;
        switch (nSubEvent) {
        case 8:
            pScriptResRef = GetEventScript(0x14);
            if (pScriptResRef) {
                pScriptResRef->ToString(sScript);
                CObjectHandle oidSelf = m_oidSelf;
                CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
                pVM->RunScript(&sScript, oidSelf, 1);
            }
            GetDialogComponent()->m_nState0C = 1;
            break;

        case 30:
            m_oidLastClickedBy = oidCaller;
            pScriptResRef = GetEventScript(7);
            if (!pScriptResRef) {
                HandleDefaultClick();
            }
            break;

        case 25:
            pScriptResRef = GetEventScript(0x19);
            if (!m_nFlag46C && !IsAreaCutsceneActive()) {
                UpdatePostEvent();
            }
            break;

        case 4:
            m_oidLastDamager.Assign(oidCaller);
            pScriptResRef = GetEventScript(4);
            if (!(m_nFlags04 & 0x20) && !m_pArea->m_nFlag14C) {
                m_nHitPoints--;
                if (m_nHitPoints <= 0 && IsNotDestroyed()) {
                    PlayAnimation("destroyed", g_nDefaultAnimParam, 0);
                    CScriptEvent* pDeathEvent = new CScriptEvent();
                    pDeathEvent->m_nType = 10;
                    pDeathEvent->SetObject(0, oidCaller);
                    g_pGameEngine->GetAIMaster()->AddEvent(0, 0, oidCaller, m_oidSelf,
                        g_nEventScriptEvent, CEventData(pDeathEvent));
                }
            }
            break;

        case 10:
            m_oidLastKiller = oidCaller;
            pScriptResRef = GetEventScript(5);
            break;

        case 24:
            pScriptResRef = GetEventScript(6);
            break;

        case 0:
            pScriptResRef = GetEventScript(0);
            break;

        case 11:
            pScriptResRef = GetEventScript(3);
            break;

        case 18:
            pScriptResRef = GetEventScript(0xe);
            break;

        case 22:
            pScriptResRef = GetEventScript(9);
            break;

        case 23:
            pScriptResRef = GetEventScript(0xa);
            break;

        case 7: {
            CGameObject* pCaller = g_pGameEngine->GetObjectTable()->GetObject(oidCaller);
            if (!pEvent->GetInteger(0)) {
                if (GetDialogComponent()->m_pConv &&
                    !GetDialogComponent()->m_pConv->IsActive()) {
                    g_pGameEngine->GetAIMaster()->AddEvent(0, 1, oidCaller, m_oidSelf,
                        g_nEventScriptEvent, CEventData(pEvent));
                    return;
                }
            } else {
                if (pCaller && pCaller->GetDialogComponent()->m_pConv &&
                    !pCaller->GetDialogComponent()->m_pConv->IsActive()) {
                    g_pGameEngine->GetAIMaster()->AddEvent(0, 1, oidCaller, m_oidSelf,
                        g_nEventScriptEvent, CEventData(pEvent));
                    return;
                }
            }

            SetDialogState(0);
            if (pCaller) {
                pCaller->SetDialogState(0);
            }
            CObjectHandle oidSpk = oidCaller;
            GetDialogComponent()->m_oidSpeaker = oidSpk;
            GetDialogComponent()->SetConvResRef(pEvent->GetString(0));
            GetDialogComponent()->m_nConvFlag = pEvent->GetInteger(1);

            CExoResRef* pConvScript = GetEventScript(0xd);
            CExoString sConvScript;
            if (pConvScript) {
                sConvScript = pConvScript->GetStringCopy();
            }
            if (sConvScript.IsEmpty()) {
                sConvScript = "W_G0_Conversat";
            }
            CExoDebug* pDbg = g_pExoBase->m_pDebug;
            pDbg->Log(
                "%x: Conversation Event Received, running script %s\n",
                m_oidSelf.m_nId, sConvScript.CStr());
            CObjectHandle oidSelf = m_oidSelf;
            CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
            pVM->RunScript(&sConvScript, oidSelf, 1);
            delete pEvent;
            return;
        }

        case 44:
            if (GetDialogComponent()->m_pConv &&
                !GetDialogComponent()->m_pConv->IsActive()) {
                g_pGameEngine->GetAIMaster()->AddEvent(0, 1, oidCaller, m_oidSelf,
                    g_nEventScriptEvent, CEventData(pEvent));
                return;
            }
            SetDialogState(0);
            StartPlayerConversation(pEvent->GetString(0), pEvent);
            break;

        case 26:
            pScriptResRef = GetEventScript(8);
            break;

        case 29:
            pScriptResRef = GetEventScript(0xb);
            break;

        case 34:
            pScriptResRef = GetEventScript(0xc);
            break;

        case 40:
            pScriptResRef = GetEventScript(0x1b);
            break;
        }

        if (pScriptResRef) {
            CObjectTable* pOT = g_pGameEngine->m_pObjectTable;
            CGameObject* pCaller = pOT->GetObject(oidCaller);
            if ((pCaller && pCaller->AsCreature() &&
                 pCaller->AsCreature()->IsInRange(GetObjectId(), 0, 0, 0)) ||
                nSubEvent != 30) {
                pScriptResRef->ToString(sScript);
                CObjectHandle oidSelf = m_oidSelf;
                CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
                pVM->RunScript(&sScript, oidSelf, 1);
            } else {
                if (pCaller) {
                    LogPrintf("ArtPlaceable(%s): OnClicked - Not in range or User not CPlayerCreature(%08X).\n",
                        m_sTag.CStr(), pCaller->AsCreature());
                } else {
                    LogPrintf("ArtPlaceable(%s): OnClicked - Caller Object ID not found.\n",
                        m_sTag.CStr());
                }
            }
        }

        delete pEvent;
    }

    eventData.Clear();
}
