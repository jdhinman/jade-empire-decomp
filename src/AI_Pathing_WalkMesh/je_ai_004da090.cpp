// Function: je_ai_004da090
// Address:  0x004da090 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T03:36:58.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da090
/*
 * Notes:
 * CGameObjectAI::HandleFirstResponse is the walk-mesh AI gate that consumes the first reply of an active conversation. this is the creature AI object. m_nSelf at +0x00 is the object id passed into the conversation. m_pConv at +0x74 is the live CConversation. m_nField90 at +0x90 is an unsigned busy counter: if it is already above zero, or if CheckReady returns nonzero, the reply arrived while a previous first-response was still pending. In that case, if m_nField88 at +0x88 is already set, the function logs through g_pErrorMgr->m_pSub8->Error at source line 0xd98 of cgameobject_ai.cpp with the text about another conversation response arriving while waiting to handle the first one, then sets m_nField88 to 1 and m_nField8C at +0x8c to -1 and returns 1. If the object is idle, it asks m_pConv->CheckFirst(m_nSelf). A nonzero result means the conversation still owns the first response, so the function returns 1 and leaves the pointer in place. A null conversation after that check also returns 1. Otherwise it calls ResetFirst with the same self id, clears m_nField7C and m_nField80, sets m_nField84 to -1 and m_nField88 to 0, virtually Close(1) on the conversation when the pointer is still live, then stores null to m_pConv and returns 1. A null m_pConv on entry returns 0, which is the only failure return. Modders replacing dialogue start should treat a 1 return as the first response having been accepted or cleared, and should not call Close again on m_pConv after this returns because the pointer is already dropped on the reset path.
 */

#include "je_common.h"

class CConversation {
public:
    virtual void Close(int mode);
    int CheckFirst(int self);
    void ResetFirst(int self);
};

class CErrorSub {
public:
    void Error(int line, const char* file, const char* msg);
};

class CErrorMgr {
public:
    char m_pad0[8];
    CErrorSub* m_pSub8; // +0x08
};

class CGameObjectAI {
public:
    int m_nSelf;              // +0x00
    char m_pad004[0x70];
    CConversation* m_pConv;   // +0x74
    char m_pad078[4];
    int m_nField7C;           // +0x7c
    int m_nField80;           // +0x80
    int m_nField84;           // +0x84
    int m_nField88;           // +0x88
    int m_nField8C;           // +0x8c
    unsigned int m_nField90;  // +0x90

    int CheckReady();
    int HandleFirstResponse();
};

extern CErrorMgr* g_pErrorMgr;

int CGameObjectAI::HandleFirstResponse()
{
    if (m_pConv == 0)
        return 0;

    if (m_nField90 > 0 || CheckReady() != 0) {
        if (m_nField88 != 0)
            g_pErrorMgr->m_pSub8->Error(0xd98, ".\\cgameobject_ai.cpp", "Another conversation response received while waiting to handle first conversation response");
        m_nField88 = 1;
        m_nField8C = -1;
        return 1;
    }

    if (m_pConv->CheckFirst(m_nSelf) != 0)
        return 1;
    if (m_pConv == 0)
        return 1;

    int nSelf = m_nSelf ? m_nSelf : m_nSelf;
    m_pConv->ResetFirst(nSelf);
    m_nField7C = 0;
    m_nField80 = 0;
    m_nField84 = -1;
    m_nField88 = 0;
    if (m_pConv != 0)
        m_pConv->Close(1);
    m_pConv = 0;
    return 1;
}
