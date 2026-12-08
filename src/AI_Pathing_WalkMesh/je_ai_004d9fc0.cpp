// Function: je_ai_004d9fc0
// Address:  0x004d9fc0 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:38:21.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004d9fc0
/*
 * Notes:
 * CAI::HandleResponse feeds a response into the AI conversation state machine of Jade Empire. +0x74 holds the active conversation/manager object; when it is null the function returns 0 and does nothing. +0x90 is an unsigned priority/countdown and +0x88 a pending-conversation flag: if the counter is still positive, or CheckReady() succeeds, an already-pending flag is reported through the global log sink at 0x76c588 (chain +8 -> Error with code 0xd6f and source '.\\cgameobject_ai.cpp'), then +0x88 is set to 1 and the response is saved into +0x8c (the int and float paths write the same 32-bit slot). Otherwise the manager's Init(owner, response, mode) is dispatched; when it refuses and the manager is still alive, the conversation link is torn down: Cleanup(owner), +0x7c/+0x80/+0x88 = 0, +0x84 = -1, the manager object's first vtable slot is invoked with 1 (close/release) and +0x74 is nulled. Returns 1 on every path except the no-conversation guard. Callers are the AI update/path code that reacts to conversation events.
 */

#include "je_common.h"

struct CErrorSink {
    void Error(int code, const char* file, const char* msg);
};

struct CLog {
    char m_pad0[8];
    CErrorSink* m_pSink; // +0x08
};

extern CLog* g_pLog;

struct CMgr {
    virtual void Close(int mode);
    int Init(int* pOwner, float response, int mode);
    void Cleanup(int* pOwner);
};

struct CAI {
    int* m_pOwner;           // +0x00
    char m_pad04[0x70];      // +0x04
    CMgr* m_pMgr;            // +0x74
    char m_pad78[0x04];      // +0x78
    int m_nField7C;          // +0x7c
    int m_nField80;          // +0x80
    int m_nField84;          // +0x84
    int m_nField88;          // +0x88
    float m_fField8C;        // +0x8c
    unsigned int m_nField90; // +0x90

    int HandleResponse(float response, int mode);
    int CheckReady();
};

int CAI::HandleResponse(float response, int mode)
{
    if (m_pMgr == 0)
        return 0;
    if (m_nField90 > 0 || CheckReady() != 0) {
        if (m_nField88 != 0) {
            CErrorSink* pSink = g_pLog->m_pSink;
            pSink->Error(0xd6f, ".\\cgameobject_ai.cpp",
                         "Another conversation received while waiting to handle first conversation");
        }
        m_nField88 = 1;
        m_fField8C = response;
    } else {
        int* pOwner = m_pOwner;
        if (m_pMgr->Init(pOwner, response, mode) == 0 && m_pMgr != 0) {
            m_pMgr->Cleanup(m_pOwner);
            CMgr* pMgr = m_pMgr;
            m_nField7C = 0;
            m_nField80 = 0;
            m_nField84 = -1;
            m_nField88 = 0;
            if (pMgr != 0)
                pMgr->Close(1);
            m_pMgr = 0;
            return 1;
        }
    }
    return 1;
}
