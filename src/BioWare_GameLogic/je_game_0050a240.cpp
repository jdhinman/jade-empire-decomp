// Function: je_game_0050a240
// Address:  0x0050a240 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:29:30.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050a240
/*
 * Notes:
 * Purpose: post a queued engine event. CEventDispatcher::PostEvent takes two stack arguments (this is implicit, ret 0x8): pObject (CGameObject*) and pData (CEventData*), and returns the current global event status on failure or the status read after dispatch on success. Control flow: (1) 'int nStatus = g_nEventStatus;' snapshots the status into a callee-saved register before any test; (2) the guard rejects a null object and an object whose event-target interface query fails - CGameObject exposes AsEventTarget at vtable slot 0x18, and the call is made through the object's own vtable with ecx = this; (3) with a valid payload the target interface is queried a second time; (4) a message is created through g_pAppManager->m_pServerExoApp (CAppManager holds the server ExoApp pointer at +0xa0) with CServerExoApp::CreateMessage(type 0x3f, pData->m_nTarget); (5) the message source is set to &pData->m_Payload; (6) two message parameters are set, index 0 = &pTarget->m_Identity (the event-target interface's inline CEventPayload at +0x8), index 1 = &pData->m_Payload again; (7) CEventTarget::Dispatch(pMessage, 0, 0) runs the actual delivery; (8) the status global is reloaded and returned. Data layout used: CEventData = 0x18 bytes of header, CEventPayload at +0x18, message-target id at +0xd8 (the code reads [ebx+0xd8] and then passes ebx+0x18 as the payload address, i.e. the payload sits at the start of the post-header block); CEventTarget starts with 8 bytes of vtable-adjacent state and then its identity payload. Compiler quirks worth remembering: MSVC 2003 pushes ebx only after the third test (the register only becomes live on the payload path), reads the status global twice on the success path (a snapshot plus a reload after Dispatch - the reload must not be folded into the local), and lays out the two out-of-line epilogues in the order the failure paths are merged: a single compound condition with one shared return yields guard-epilogue-then-payload-epilogue, whereas early returns invert that order and cost one instruction position (98.28% vs 100%).
 */

#include "je_common.h"

#define PAD1(a) virtual void Pad##a();

struct CEventPayload { int m_nValue; };

struct CNWMessage
{
    void SetSource(CEventPayload* pSource);
    void SetParam(int nIndex, CEventPayload* pParam);
};

struct CEventTarget
{
    char          m_aData[0x8];
    CEventPayload m_Identity;

    void Dispatch(CNWMessage* pMessage, int nDelay, int nFlags);
};

struct CGameObject
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3) PAD1(a4) PAD1(a5)
    virtual CEventTarget* AsEventTarget();
};

struct CEventData
{
    char          m_aHeader[0x18];
    CEventPayload m_Payload;
    char          m_aData[0xd8 - 0x1c];
    int           m_nTarget;
};

struct CServerExoApp
{
    CNWMessage* CreateMessage(int nType, int nTarget);
};

struct CAppManager
{
    char           m_aData[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;
extern int          g_nEventStatus;

inline CServerExoApp* GetServerExoApp() { return g_pAppManager->m_pServerExoApp; }

struct CEventDispatcher
{
    int PostEvent(CGameObject* pObject, CEventData* pData);
};

int CEventDispatcher::PostEvent(CGameObject* pObject, CEventData* pData)
{
    int nStatus = g_nEventStatus;
    if (pObject != 0 && pObject->AsEventTarget() != 0 && pData != 0) {
        CEventTarget* pTarget = pObject->AsEventTarget();
        CNWMessage* pMessage = g_pAppManager->m_pServerExoApp->CreateMessage(0x3f, pData->m_nTarget);
        pMessage->SetSource(&pData->m_Payload);
        pMessage->SetParam(0, &pTarget->m_Identity);
        pMessage->SetParam(1, &pData->m_Payload);
        pTarget->Dispatch(pMessage, 0, 0);
        nStatus = g_nEventStatus;
    }
    return nStatus;
}
