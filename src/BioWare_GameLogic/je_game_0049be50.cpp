// Function: je_game_0049be50
// Address:  0x0049be50 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:37:36.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049be50
/*
 * Notes:
 * Game-logic status query in BioWare_GameLogic.cpp (sub_0049be50, 0x0049be50, 41 bytes). A global GameManager pointer is loaded once (ds:<addr>) and two sub-objects are read from it: the source object at +0xac contributes an int state at +0x2c, and the consumer object at +0x9c supplies the this pointer. The function is itself a member (ret 0x8: this in ECX plus two unused dword stack args), so the callee cleans the two parameters; the body ignores both args, which suggests an interface stub or a legacy ABI slot. The state is pushed as the single argument of the consumer's __thiscall method. After the call EAX holds the result and is folded: neg sets CF for non-zero, sbb materializes 0/-1, and `and 0x63` + `add -0x63` yields 0 for a non-zero result and -0x63 (0xFFFFFF9D) for zero - the source shape is `return call(...) ? 0 : -0x63;`. Modding relevance: the two manager offsets identify the state producer and consumer components, and the status pair tells callers whether the query failed. Edge cases: both pointer fields are assumed non-null and the callee must return a plain int in EAX. Codegen notes: the argument chain is materialized first into ECX (base) and EDX (value), the receiver last into EAX; naming both as temporaries in that source order keeps ECX live as the argument base and forces the EAX->ECX copy for the this pointer.
 */

#include "je_common.h"

// BioWare_GameLogic.cpp - sub_0049be50 (0x0049be50, 41 bytes).
// A global game manager owns two sub-objects. The state field of the source
// object (manager+0xac) is handed to a member call on the consumer object
// (manager+0x9c); the call result is folded into a status pair - 0 when the
// call reports non-zero, -0x63 when it reports zero.

class IStateConsumer {
public:
    int Consume(int state);
};

struct StateSource {
    char m_pad00[0x2c];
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
    int QueryStatus(int a, int b);
};

int GameLogic::QueryStatus(int a, int b) {
    GameManager* mgr = g_pGameManager;
    int state = mgr->m_pSource->m_nState;
    IStateConsumer* consumer = mgr->m_pConsumer;
    return consumer->Consume(state) ? 0 : -0x63;
}
