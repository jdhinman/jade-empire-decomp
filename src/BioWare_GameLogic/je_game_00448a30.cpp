// Function: je_game_00448a30
// Address:  0x00448a30 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:45:37.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448a30
/*
 * Notes:
 * Allocates and dispatches a type-0x0b gameplay event in BioWare_GameLogic.cpp when a module's trigger state is active and bound to a valid target ID.
 * 
 * Parameters & Struct Layout:
 * - this (ECX, __thiscall): CGameTriggerModule* with CTriggerState* at +0x94.
 * - nCandidateId ([esp+0x4]) and nCustomParam ([esp+0x8], callee-cleaned via ret 0x8): if nCandidateId matches m_pTriggerState->m_nExpectedId (+0x28), passes nCustomParam as event parameter 0; otherwise passes default constant 0x429.
 * - CTriggerState: m_nExpectedId at +0x28 (-1 = unset), m_bEnabled at +0x2c.
 * - CGameEvent (0x34 bytes): m_nEventType (uint16_t) at +0x00 set to 0x0b.
 * - CGameApplication: CObjectManager* at +0xa0, CEventDispatcher* at +0xa8.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately if m_bEnabled == 0 or m_nExpectedId == -1.
 * - Heap-allocates CGameEvent (0x34 bytes, SEH state 0), sets m_nEventType = 0xb and parameter 0, wraps it in an 8-byte CGameEventHandle by value (SEH state 1), fetches the active object ID twice via CObjectManager::GetActiveObject()->GetObjectId(), and posts to CEventDispatcher::PostEvent.
 * 
 * Compiler Codegen:
 * - Passing CObjectId via const reference (GetObjectId()) and accessing m_pEventDispatcher / m_pObjectManager through inline accessors matches MSVC 7.1's exact argument evaluation order, SEH transitions, and all 67/67 instructions.
 */

struct CGameEvent
{
    unsigned short m_nEventType;
    unsigned char m_pad02[0x32];

    CGameEvent();
    void SetIntParam(int nIndex, int nValue);
};

struct CGameEventHandle
{
    int m_nFlags;
    CGameEvent* m_pEvent;

    CGameEventHandle(CGameEvent* pEvent);
    CGameEventHandle(const CGameEventHandle& rhs);
    ~CGameEventHandle();
};

struct CObjectId
{
    int m_nId;
};

struct CGameObject
{
    unsigned char m_pad00[0x08];
    CObjectId m_ObjectId;

    const CObjectId& GetObjectId() const { return m_ObjectId; }
};

struct CObjectManager
{
    CGameObject* GetActiveObject();
};

struct CEventDispatcher
{
    void PostEvent(
        int nDelayDay,
        int nDelayTime,
        const CObjectId& rSenderId,
        const CObjectId& rTargetId,
        int nEventChannel,
        CGameEventHandle hEvent
    );
};

struct CGameApplication
{
    unsigned char m_pad00[0xa0];
    CObjectManager* m_pObjectManager;
    int m_nReservedA4;
    CEventDispatcher* m_pEventDispatcher;

    inline CEventDispatcher* GetEventDispatcher() { return m_pEventDispatcher; }
    inline CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApplication* g_pGameApp;
extern int g_nDefaultEventChannel;

struct CTriggerState
{
    unsigned char m_pad00[0x28];
    int m_nExpectedId;
    int m_bEnabled;
};

struct CGameTriggerModule
{
    unsigned char m_pad00[0x94];
    CTriggerState* m_pTriggerState;

    void DispatchTriggerEvent(int nCandidateId, int nCustomParam);
};

void CGameTriggerModule::DispatchTriggerEvent(int nCandidateId, int nCustomParam)
{
    CTriggerState* pState = m_pTriggerState;
    if (pState->m_bEnabled == 0 || pState->m_nExpectedId == -1)
        return;

    int nParamValue = 0x429;
    if (nCandidateId == pState->m_nExpectedId)
        nParamValue = nCustomParam;

    CGameEvent* pEvent = new CGameEvent();
    pEvent->m_nEventType = 0xb;
    pEvent->SetIntParam(0, nParamValue);

    g_pGameApp->GetEventDispatcher()->PostEvent(
        0,
        0,
        g_pGameApp->GetObjectManager()->GetActiveObject()->GetObjectId(),
        g_pGameApp->GetObjectManager()->GetActiveObject()->GetObjectId(),
        g_nDefaultEventChannel,
        CGameEventHandle(pEvent)
    );
}
