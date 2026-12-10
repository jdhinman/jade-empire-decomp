// Function: je_game_006881d0
// Address:  0x006881d0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:17:37.417Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006881d0
/*
 * Notes:
 * Initializes target tracking fields on a steering/pathing agent (`CSteeringAgent`) after delegating base initialization to `InitializeBase`.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CSteeringAgent*`): Agent instance being configured for a new navigation/steering target.
 * - `nArg1`, `pTargetPos`, `nArg3`, `nArg4`: Four stack arguments (`ret 0x10`) forwarded verbatim to `InitializeBase`; `pTargetPos` (`const Vector3*`) points to the 3D destination vector.
 * - `g_pSimClock` (`+0x434`): Global simulation clock supplying the current tick (`m_nCurrentTick`).
 * - Agent fields updated on success: `m_nResetFlag` (`+0xF4`), `m_nStateA` (`+0xF8`), `m_nStartTick` (`+0xFC`), `m_nStateB` (`+0x100`), `m_vTargetPos` (`+0x104..+0x10F`), and `m_nStateC` (`+0x110`).
 * 
 * Algorithm & Codegen Notes:
 * Calls `InitializeBase(nArg1, pTargetPos, nArg3, nArg4)` and checks truthiness in the positive branch (`if (InitializeBase(...)) { ... return 1; } return 0;`). Using the positive `if` places the `return 1` epilogue inline and routes the failure branch via `je` to the `xor eax, eax` tail. On success, zeroes the four state counters, timestamps `m_nStartTick`, and copies `*pTargetPos` by value into `m_vTargetPos`.
 */

#include "je_common.h"

struct CSimulationClock {
    unsigned char m_pad00[0x434];
    unsigned int m_nCurrentTick;
};

extern CSimulationClock* g_pSimClock;

class CSteeringAgent {
public:
    unsigned char m_pad00[0xf4];
    int m_nResetFlag;
    int m_nStateA;
    unsigned int m_nStartTick;
    int m_nStateB;
    Vector3 m_vTargetPos;
    int m_nStateC;

    int InitializeBase(int nArg1, const Vector3* pTargetPos, int nArg3, int nArg4);
    int InitializeTarget(int nArg1, const Vector3* pTargetPos, int nArg3, int nArg4);
};

int CSteeringAgent::InitializeTarget(int nArg1, const Vector3* pTargetPos, int nArg3, int nArg4) {
    if (InitializeBase(nArg1, pTargetPos, nArg3, nArg4)) {
        m_nStateA = 0;
        m_nStartTick = g_pSimClock->m_nCurrentTick;
        m_nStateB = 0;
        m_vTargetPos = *pTargetPos;
        m_nResetFlag = 0;
        m_nStateC = 0;
        return 1;
    }
    return 0;
}
