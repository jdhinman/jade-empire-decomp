// Function: je_game_00498630
// Address:  0x00498630 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:37:48.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498630
/*
 * Notes:
 * Semantics: RunBufferedDispatch is a free __stdcall function cleaning two stack arguments (ret 0x8) that ignores both arguments and the entry ECX register entirely; it is not a real thiscall method despite the callee-cleanup epilogue. It zero-initializes a 12-byte triple of ints (ActionVec) laid out above an uninitialized int local in a 16-byte frame. A manager pointer is loaded from the first global's field at offset +0x9c and kept in callee-saved esi across two thiscall queries: QueryA(ActionVec*) fills the triple, QueryB(int*) fills the second local; a zero return from either query takes the shared failure path returning -100 (0xffffff9c). On success it loads a second global's object pointer from offset +0xa0 into ecx and tests its unsigned counter at +0x1ec; when the counter is zero (cmp/jbe) the dispatch is skipped and the function returns 0. Otherwise it calls Dispatch(ActionVec, int) as thiscall on that object: MSVC pushes the int argument first, reserves 12 bytes, and copies the triple field-wise (edx loads/stores), matching a by-value 12-byte struct parameter. The returned object's Notify() thiscall runs with its result discarded, then the function returns 0.
 */

#include "je_common.h"

struct ActionVec {
    int x;
    int y;
    int z;
};

class GameManager {
public:
    int QueryA(ActionVec* out);
    int QueryB(int* out);
};

class DispatchResult {
public:
    void Notify();
};

class DispatchObj {
public:
    char m_pad00[0x1ec];
    unsigned int m_count;   // +0x1ec
    DispatchResult* Dispatch(ActionVec v, int a);
};

struct ManagerGlobal {
    char m_pad00[0x9c];
    GameManager* m_pManager;   // +0x9c
};

struct DispatchGlobal {
    char m_pad00[0xa0];
    DispatchObj* m_pObject;    // +0xa0
};

extern ManagerGlobal* g_managerGlobal;
extern DispatchGlobal* g_dispatchGlobal;

int __stdcall RunBufferedDispatch(int arg1, int arg2)
{
    (void)arg1;
    (void)arg2;

    int a;
    ActionVec v = { 0, 0, 0 };
    GameManager* mgr = g_managerGlobal->m_pManager;

    if (mgr->QueryA(&v) && mgr->QueryB(&a)) {
        DispatchObj* obj = g_dispatchGlobal->m_pObject;
        if (obj->m_count > 0) {
            DispatchResult* result = obj->Dispatch(v, a);
            result->Notify();
        }
        return 0;
    }
    return -100;
}
