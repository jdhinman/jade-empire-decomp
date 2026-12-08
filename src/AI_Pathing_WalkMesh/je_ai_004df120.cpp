// Function: je_ai_004df120
// Address:  0x004df120 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:16:27.086Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004df120
/*
 * Notes:
 * CAI::IsCurrent (sub_004df120, 175 B, AI_Pathing_WalkMesh.cpp) is a frameless __thiscall predicate with no stack arguments (plain ret); ECX this is saved into ESI and one address-taken int local occupies the push ecx slot. It returns 1 when the current conversation id at +0x78 still matches the attached node id at m_pNode+0x08 and the response is in flight (field +0x90 > 0, CheckReady() sub_004d9e50 true, or field +0x88 already cleared); it returns 0 after Cleanup() (sub_004dcfb0) when no node is picked or the picked node's GetId() (sub_004d8180) differs from this node's. The Pick path (manager queue at global 0x76c924+0xa0, sub_00461950) copies m_nCurId into a stack int and passes its address, so Pick receives an int* out/in param and callee-cleans 4 bytes. On the matched-id path field +0x88 is cleared before dispatch: field +0x8c == -1 selects HandleFirstResponse (sub_004da090), otherwise HandleResponse(field8c, 0) (sub_004d9fc0, ret 8). Edge cases: m_nCurId == -1 returns 0 immediately without touching the queue, and a null Pick result short-circuits to Cleanup.
 */

#include "je_common.h"

struct CNode {
    char m_pad0[8];
    int m_nId; // +0x08
    int GetId();
};

struct CQueue {
    CNode* Pick(int* pId);
};

struct CLogicMgr {
    char m_pad0[0xa0];
    CQueue* m_pQueue; // +0xa0
};

extern CLogicMgr* g_pLogicMgr;

struct CAI {
    CNode* m_pNode;          // +0x00
    char m_pad04[0x74];
    int m_nCurId;            // +0x78
    char m_pad7C[0x0c];
    int m_nField88;          // +0x88
    int m_nField8C;          // +0x8c
    unsigned int m_nField90; // +0x90

    int CheckReady();
    void Cleanup();
    int HandleFirstResponse();
    int HandleResponse(int response, int mode);
    int IsCurrent();
};

int CAI::IsCurrent()
{
    int id = m_nCurId;
    if (id == -1)
        return 0;

    if (id != m_pNode->m_nId) {
        CLogicMgr* pMgr = g_pLogicMgr;
        int tmp = id;
        CQueue* pQueue = pMgr->m_pQueue;
        CNode* pNode = pQueue->Pick(&tmp);
        if (pNode == 0) {
            Cleanup();
            return 0;
        }
        int first = m_pNode->GetId();
        if (pNode->GetId() == first)
            return 1;
        Cleanup();
        return 0;
    }

    if (m_nField90 > 0 || CheckReady() != 0 || m_nField88 == 0)
        return 1;
    m_nField88 = 0;
    if (m_nField8C != -1)
        return HandleResponse(m_nField8C, 0);
    return HandleFirstResponse();
}
