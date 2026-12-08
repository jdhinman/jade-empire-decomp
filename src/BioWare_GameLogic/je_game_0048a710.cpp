// Function: je_game_0048a710
// Address:  0x0048a710 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:46:11.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a710
/*
 * Notes:
 * BioWare GameLogic helper (__stdcall, two unused stack args, ret 8). It pulls an action node from the queue service stored at manager+0xa0, reaches the command object through node+0x1c8, and asks it for a 12-byte payload via the virtual method in vtable slot 3, passing a caller-owned output buffer. The returned triple is copied by value into the stack service at manager+0x9c (a 3-dword push helper), whose success flag is converted into the return code: 0 on success, -99 on failure via the neg/sbb/and 0x63/add -99 mask idiom. The two incoming arguments are ignored. Relevant offsets: manager+0x9c stack service, manager+0xa0 queue service, node+0x1c8 command pointer, 12-byte Triple payload, virtual slot 0xc.
 */

// BioWare_GameLogic: dequeue an action payload and push its id triple.

struct Triple {
    int a, b, c;
};

struct CSource {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual Triple* Fetch(Triple* out);
};

struct CNode {
    char pad000[0x1c8];
    CSource* m_pSource;
};

struct CQueue {
    CNode* Pick();
};

struct CStack {
    int Push(Triple t);
};

struct CLogicMgr {
    char pad000[0x9c];
    CStack* m_pStack;
    CQueue* m_pQueue;
};

extern CLogicMgr* g_pLogicMgr;

int __stdcall Sub0048a710(int a, int b)
{
    Triple out;
    CStack* pStack = g_pLogicMgr->m_pStack;
    CNode* pNode = g_pLogicMgr->m_pQueue->Pick();
    CSource* pSource = pNode->m_pSource;
    Triple* pTriple = pSource->Fetch(&out);
    return pStack->Push(*pTriple) ? 0 : -99;
}
