// Function: je_game_0049be10
// Address:  0x0049be10 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:42:19.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049be10
/*
 * Notes:
 * Behaviour: synchronises one 32-bit game-logic state word between two sub-objects of the global game manager. Inputs a and b are ignored - they exist only to give the function its 8-byte stack-argument shape (ret 0x8 callee cleanup). The consumer object at manager+0x9c is invoked through a direct call with ECX=consumer and one pushed out-pointer; the callee writes the state into the caller's 4-byte local at [esp]. A zero return value means failure, so the function returns -100 (0xffffff9c) without touching the source. On success it reloads the manager global (the call clobbers EAX), walks to the source object at manager+0xac, stores the state at source+0x28 and returns 0. Codegen notes: frameless except push ecx for the local; the incoming this in ECX is dead and ECX is reused as the consumer this pointer; the global is reloaded after the call instead of being kept in a callee-saved register because the function has no callee-saved pushes. Struct layout used: GameManager { pad 0x9c; IStateConsumer* m_pConsumer; pad 0x0c; StateSource* m_pSource; } and StateSource { pad 0x28; int m_nState; }.
 */

#include "je_common.h"

// BioWare_GameLogic.cpp - sub_0049be10 (0x0049be10, 64 bytes).
// The global game manager owns a consumer object (+0x9c) and a state source
// (+0xac). The consumer fills a local state word through an out-pointer; a
// falsy result aborts with -100, otherwise the state is published into the
// source object's field at +0x28 and 0 is returned.

class IStateConsumer {
public:
    int Query(int* out);
};

struct StateSource {
    char m_pad00[0x28];
    int m_nState;
};

struct GameManager {
    char m_pad00[0x9c];
    IStateConsumer* m_pConsumer;
    char m_padA0[0x0c];
    StateSource* m_pSource;
};

extern GameManager* g_pGameManager;

struct GameLogic {
    int SyncStatus(int a, int b);
};

int GameLogic::SyncStatus(int a, int b) {
    int v = 0;
    IStateConsumer* c = g_pGameManager->m_pConsumer;
    if (!c->Query(&v))
        return -100;
    g_pGameManager->m_pSource->m_nState = v;
    return 0;
}
