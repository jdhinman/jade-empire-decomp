// Function: je_ai_0044b7e0
// Address:  0x0044b7e0 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:13:57.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b7e0
/*
 * Notes:
 * CEventDispatcher::DispatchPlayerEvent constructs a 0x34-byte type-0x0b gameplay event carrying a single integer parameter and dispatches it to the player object through the global event manager.
 * 
 * Parameters & Key Layouts:
 * - `int nParam` (`[esp+0x18]` after SEH/save pushes, cleaned via `ret 4`): integer payload stored into event parameter slot 0 via `CEvent::SetIntParam(0, nParam)`.
 * - `CEvent` (size `0x34` bytes): `unsigned short m_nType` at `+0x00` (set to `0x0b`).
 * - `CEventPtr` (size 8 bytes): reference-counted smart pointer with `CEventPtr(CEvent*)`, user-defined copy constructor `CEventPtr(const CEventPtr&)`, and non-trivial `~CEventPtr()`.
 * - `CClientExoApp` (`g_pApp`): holds `CWorldManager* m_pWorldMgr` at `+0xa0` and `CEventManager* m_pEventMgr` at `+0xa8`.
 * - `CPlayerObject`: stores `CObjectId m_objectId` at `+0x08`, accessed via inline `GetObjectId()`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates `new CEvent()` (`0x34` bytes, SEH state 0 guarding `operator delete` on constructor throw), writes `m_nType = 0x0b`, and calls `SetIntParam(0, nParam)`.
 * 2. Calls `g_pApp->GetEventManager()->AddEvent(0, 0, playerId, playerId, g_nEventPriority, CEventPtr(pEvent))`, evaluating `CEventPtr(pEvent)` directly onto the call stack (`sub esp, 8`, entering SEH state 1) before calling `GetPlayerObject()` twice for source/target IDs, pushing `g_nEventPriority` and zero flags, and dropping SEH state to `-1` as ownership transfers to `AddEvent`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` requires both a user-defined copy constructor and destructor on `CEventPtr` to construct the 8-byte smart-pointer parameter in-place on the outgoing stack frame (`sub esp, 8`) with SEH state 1, and inline `GetEventManager()`/`GetObjectId()` getters to produce the exact argument evaluation and `ecx`/`edx` schedule.
 */

class CEvent {
public:
    unsigned short m_nType;
    unsigned char m_pad02[0x32];

    CEvent();
    void SetIntParam(int nIndex, int nValue);
};

class CEventPtr {
public:
    CEvent* m_pEvent;
    int m_nRefData;

    CEventPtr(CEvent* pEvent);
    CEventPtr(const CEventPtr& rOther);
    ~CEventPtr();
};

class CObjectId {
public:
    int m_nId;
};

class CPlayerObject {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_objectId;

    inline CObjectId& GetObjectId() { return m_objectId; }
};

class CWorldManager {
public:
    CPlayerObject* GetPlayerObject();
};

class CEventManager {
public:
    void AddEvent(int nArg1, int nArg2, const CObjectId& rTarget, const CObjectId& rSource, int nPriority, CEventPtr pEvent);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorldMgr;
    unsigned char m_padA4[0x04];
    CEventManager* m_pEventMgr;

    inline CWorldManager* GetWorldManager() { return m_pWorldMgr; }
    inline CEventManager* GetEventManager() { return m_pEventMgr; }
};

extern CClientExoApp* g_pApp;
extern int g_nEventPriority;

class CEventDispatcher {
public:
    void DispatchPlayerEvent(int nParam);
};

void CEventDispatcher::DispatchPlayerEvent(int nParam) {
    CEvent* pEvent = new CEvent();
    pEvent->m_nType = 0xb;
    pEvent->SetIntParam(0, nParam);
    g_pApp->GetEventManager()->AddEvent(
        0,
        0,
        g_pApp->GetWorldManager()->GetPlayerObject()->GetObjectId(),
        g_pApp->GetWorldManager()->GetPlayerObject()->GetObjectId(),
        g_nEventPriority,
        CEventPtr(pEvent)
    );
}
