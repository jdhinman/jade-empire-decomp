// Function: je_game_004912d0
// Address:  0x004912d0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:37:55.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004912d0
/*
 * Notes:
 * BioWare_GameLogic helper in the manager/id/queue family (global manager reached through one ds:<addr> pointer). The sub-object at +0x9c is an id source: GetId(int*) is a thiscall returning int (test eax,eax), filling the stack id slot that is initialized from result=0. Failure of GetId yields -100 as the only non-zero outcome. On success the sub-object at +0xa0 is a queue whose no-arg Pick() returns a queued-action pointer; when non-null, Pick() is fetched a second time and the fetched id is stamped into that action's field at +0x11c0. The two stack parameters are unused and the function is written __stdcall (ret 8), the same local convention as the matched twin functions in this TU. A named local for the id source puts the manager global in EAX (mov eax,ds:<addr> then mov ecx,[eax+0x9c]), while the Pick calls use direct chains so the manager is reloaded for each fetch. The important codegen idiom is the single merged return: result must be assigned -100 on the failure branch, otherwise c2 constant-folds the always-zero success value and the esi zero register disappears.
 */

// BioWare_GameLogic: fetch the current id and stamp it onto the queued action.

struct CIdSource {
    int GetId(int* out);
};

struct CQueuedAction {
    char pad000[0x11c0];
    int m_nPendingId;
};

struct CActionQueue {
    CQueuedAction* Pick();
};

struct CLogicMgr {
    char pad000[0x9c];
    CIdSource* m_pIdSource;
    CActionQueue* m_pActionQueue;
};

extern CLogicMgr* g_pLogicMgr;

int __stdcall Sub004912d0(int a, int b)
{
    int result = 0;
    int id = result;

    CIdSource* pIdSource = g_pLogicMgr->m_pIdSource;
    if (pIdSource->GetId(&id))
    {
        if (g_pLogicMgr->m_pActionQueue->Pick())
            g_pLogicMgr->m_pActionQueue->Pick()->m_nPendingId = id;
    }
    else
    {
        result = -100;
    }

    return result;
}
