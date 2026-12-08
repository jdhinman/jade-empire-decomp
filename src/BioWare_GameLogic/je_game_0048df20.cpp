// Function: je_game_0048df20
// Address:  0x0048df20 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:09:58.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048df20
/*
 * Notes:
 * Sub0048df20 is the compact variant of the two 96-byte helpers next to it in BioWare_GameLogic: 67 bytes, one 4-byte local (plain push ecx frame, no sub esp), ret 0x8 so two dead stack arguments. Flow: the manager global's id producer at +0x9c is asked to fill an int through its pointer argument; a zero result means nothing is queued and the helper returns the -100 (0xffffff9c) sentinel. On success the action queue at manager +0xa0 is pulled and its parameterless pick method (je_game_00424700, a tiny thunk that forwards fixed constants to a 4-argument helper) returns a target object. That object's apply method is then called with the id by value (je_crt_004f1140, which validates the index against the 0..12 range before touching tables); the call is direct, so the target class is concrete, not a vtable interface. The helper always returns 0 on this path. Register mapping: EAX holds the manager global and both callee results, ECX is the thiscall receiver of every call, EDX carries the id argument and is pushed exactly once. The interesting codegen detail is that the id push is emitted before the pick call, so the apply callee's ret 4 balances it; a two-statement source pushes it after the call instead and never matches. For porting: pad the manager to 0x9c, note the +0xa0 action queue, keep the -100 sentinel, and preserve the 0..12 index guard when reimplementing the apply step.
 */

// BioWare_GameLogic: id fetch, then a queued action on the id's target.

struct CIdSource {                 // manager sub-object at +0x9c
    int GetId(int* out);
};

struct CTarget {                   // receiver returned by the action queue
    void Apply(int id);
};

struct CActionQueue {              // manager sub-object at +0xa0
    CTarget* Pick();
};

struct CLogicMgr {
    char pad000[0x9c];
    CIdSource* m_pIdSource;
    CActionQueue* m_pActionQueue;
};

extern CLogicMgr* g_pLogicMgr;

int __stdcall Sub0048df20(int a, int b)
{
    int id;
    CIdSource* pIdSource = g_pLogicMgr->m_pIdSource;
    if (!pIdSource->GetId(&id))
        return -100;

    CActionQueue* pQueue = g_pLogicMgr->m_pActionQueue;
    pQueue->Pick()->Apply(id);

    return 0;
}
