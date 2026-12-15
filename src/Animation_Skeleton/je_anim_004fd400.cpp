// Function: je_anim_004fd400
// Address:  0x004fd400 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:02:48.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd400
/*
 * Notes:
 * CCombatGroup::AddParticipant(const unsigned int& oidParticipant) registers a new creature object ID into a combat/encounter participant group in Jade Empire's BioWare Aurora engine. It first scans m_aParticipants (a CExoArrayList<uint32_t> at +0x28: count at +0x28, elements at +0x30) for duplicates and returns immediately if oidParticipant is already present. Otherwise, it appends oidParticipant (0x004016e0), resolves the CNWSCreature via g_pClientExoApp->m_pModule->GetCreatureById (0x004611b0), and logs "PARTICIPANT ADDED" (0x005e4e30, category 5, level 4, duration 3.0f).
 * 
 * If pCreature is non-null and IsCombatCapable() (vtable +0x28) returns true, it clears m_nPendingReset (+0x14), returns early if the group is inactive (m_bActive at +0x00 == 0), and when HasCombatants(0) (0x004fbb60) is true and pCreature->m_nStateFlag (+0x588) is 0, allocates a 0x34-byte CCombatEvent (0x00478f90), sets m_nEventType (+0x00) to 0x29, and queues it on g_pClientExoApp->GetEventQueue()->AddEvent (0x00402b20) with a 500 ms delay via a ref-counted 8-byte smart pointer (0x004012c0).
 * 
 * Finally, if the group is active and HasCombatants(0) is true, it clears m_nTimerState (+0x0c) and—when no event was scheduled—triggers UpdateCombatState (0x004fcf60) unless pCreature is alive, no cutscene is active (m_pModule+0x1ec == 0), m_nStateFlag (+0x04) == 0, the player creature (0x00424700) exists with +0x588 == 0, and HasValidTargets (0x004fba80) is false.
 * 
 * Codegen note: Giving CCombatEventPtr a non-trivial copy constructor and destructor causes MSVC 7.1 to construct it in-place on the outgoing stack (sub esp, 8; mov ecx, esp) with zero local stack frame, and inline GetEventQueue() matches the exact L78-80 load schedule.
 */

struct CCombatEvent {
    unsigned short m_nEventType;
    unsigned char m_pad02[0x32];

    CCombatEvent();
};

struct CCombatEventPtr {
    CCombatEvent* m_pEvent;
    void* m_pRefCount;

    CCombatEventPtr(CCombatEvent* pEvent);
    CCombatEventPtr(const CCombatEventPtr& other);
    ~CCombatEventPtr();
};

class CEventQueue {
public:
    void AddEvent(int nType, int nDelayMs, const unsigned int& oidSender, const unsigned int& oidTarget, int nPriority, CCombatEventPtr pEvent);
};

class CNWSCreature {
public:
    unsigned char m_pad04[0x584];
    int m_nStateFlag;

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
    virtual int IsCombatCapable();

    int IsAlive();
};

class CGameModule {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nCutsceneCount;

    CNWSCreature* GetCreatureById(const unsigned int& oidCreature);
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CGameModule* m_pModule;
    unsigned char m_padA4[0x4];
    CEventQueue* m_pEventQueue;

    CEventQueue* GetEventQueue() { return m_pEventQueue; }
};

extern CClientExoApp* g_pClientExoApp;
extern int g_nDefaultEventPriority;

extern "C" void DebugLog(const char* pszMsg, int nCategory, int nLevel, float fDuration);
extern "C" CNWSCreature* GetPlayerCreature();

class CParticipantArray {
public:
    int m_nCount;
    int m_nAllocSize;
    unsigned int* m_pElements;

    int CountMatches(const unsigned int& oidTarget) const {
        int nFound = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == oidTarget) {
                ++nFound;
            }
        }
        return nFound;
    }

    void Add(const unsigned int& oidParticipant);
};

class CCombatGroup {
public:
    int m_bActive;
    int m_nStateFlag;
    int m_nField08;
    int m_nTimerState;
    int m_nField10;
    int m_nPendingReset;
    unsigned int m_oidOwner;
    unsigned char m_pad1C[0xc];
    CParticipantArray m_aParticipants;

    int HasCombatants(int nFlag);
    int HasValidTargets();
    void UpdateCombatState();

    void AddParticipant(const unsigned int& oidParticipant);
};

void CCombatGroup::AddParticipant(const unsigned int& oidParticipant)
{
    if (m_aParticipants.CountMatches(oidParticipant) != 0) {
        return;
    }

    m_aParticipants.Add(oidParticipant);

    CNWSCreature* pCreature = g_pClientExoApp->m_pModule->GetCreatureById(oidParticipant);
    int bScheduledEvent = 0;
    DebugLog("PARTICIPANT ADDED", 5, 4, 3.0f);

    if (pCreature != 0 && pCreature->IsCombatCapable()) {
        m_nPendingReset = 0;
        if (m_bActive == 0) {
            return;
        }
        if (HasCombatants(0) && pCreature->m_nStateFlag == 0) {
            CCombatEvent* pEvent = new CCombatEvent();
            pEvent->m_nEventType = 0x29;
            g_pClientExoApp->GetEventQueue()->AddEvent(0, 500, m_oidOwner, m_oidOwner, g_nDefaultEventPriority, CCombatEventPtr(pEvent));
            bScheduledEvent = 1;
        }
    }

    if (m_bActive != 0 && HasCombatants(0)) {
        m_nTimerState = 0;
        if (bScheduledEvent == 0) {
            CNWSCreature* pPlayer;
            if (pCreature == 0
                || !pCreature->IsAlive()
                || g_pClientExoApp->m_pModule->m_nCutsceneCount > 0
                || m_nStateFlag != 0
                || (pPlayer = GetPlayerCreature()) == 0
                || pPlayer->m_nStateFlag != 0
                || HasValidTargets())
            {
                UpdateCombatState();
            }
        }
    }
}
