// Function: je_game_00482510
// Address:  0x00482510 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:35:12.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482510
/*
 * Notes:
 * The function is a __stdcall helper (two unused stack arguments, ret 8) in BioWare_GameLogic.cpp that guards access to the global object manager with a lock object. It loads g_pGlobal (a struct with a lock pointer at +0x9c and manager pointer at +0xa0), calls LockObj::Acquire(int* out) on the lock, and returns -100 if acquisition fails. On success it copies the acquired index into a local value, fetches the manager from the global, calls Manager::Find(int* index) to obtain a VThing pointer, tests it for null, then calls virtual method v6 (vtable slot +0x18) twice: once as a null check and again to read the unsigned 16-bit field at offset +0x4f2. Finally it calls LockObj::Release(id); the neg/sbb/and 0x63/add -99 idiom encodes 'Release(nId) ? 0 : -99'. Keeping the manager in a separate local before Find reproduces the exact instruction scheduling and register use, and leaving nIndex uninitialized avoids a dead zero store; both default and /G7 passes match 100%.
 */

#include "je_common.h"

struct VThing;

struct LockObj {
    int Acquire(int* pOut);
    int Release(int nId);
};

struct Manager {
    VThing* Find(int* pIndex);
};

struct VThing {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual VThing* v6();
    char m_pad[0x4f2 - 4];
    unsigned short m_w4f2;
};

struct G {
    char m_pad[0x9c];
    LockObj* m_pLock;
    Manager* m_pMgr;
};

extern G* g_pGlobal;

int __stdcall Sub_482510(int nArg0, int nArg1) {
    LockObj* pLock = g_pGlobal->m_pLock;
    int nIndex;
    int nId = 0;
    if (!pLock->Acquire(&nIndex))
        return -100;
    int nValue = nIndex;
    Manager* pMgr = g_pGlobal->m_pMgr;
    VThing* pThing = pMgr->Find(&nValue);
    if (pThing) {
        if (pThing->v6())
            nId = pThing->v6()->m_w4f2;
    }
    return pLock->Release(nId) ? 0 : -99;
}
