// Function: je_game_0068c030
// Address:  0x0068c030 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:25:20.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c030
/*
 * Notes:
 * CGameLogicController::HandleAction wraps the base controller's action-processing routine and updates the associated state object's counters upon success.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CGameLogicController*` instance deriving from `CGameLogicControllerBase`. Offset `0x150` stores `CGameLogicState* m_pState`.
 * - `nActionParam` (`[esp+0x4]`, callee-cleaned `ret 0x4`): 32-bit action parameter forwarded directly to `CGameLogicControllerBase::ProcessAction`.
 * - `CGameLogicState`: offset `0x194` holds `uint32_t m_nCurrentState` (cleared to `0` on completion) and offset `0x198` holds `int32_t m_nActiveCount` (decremented by `1` on completion).
 * 
 * Algorithm & Side Effects:
 * - Calls `ProcessAction(nActionParam)` on `this` and tests the `bool` result in `AL`.
 * - If `ProcessAction` returns `false`, leaves `m_pState` untouched and returns `false`.
 * - If `ProcessAction` returns `true`, loads `m_pState` once into a local pointer, decrements `m_pState->m_nActiveCount`, resets `m_pState->m_nCurrentState` to `0`, and returns `true` (preserving `AL` across the state update).
 * 
 * Codegen Details:
 * - Caching `m_pState` in a local pointer (or calling an inline helper on `CGameLogicState`) prevents MSVC 7.1 from conservatively reloading `[esi+0x150]` between the two stores due to pointer-aliasing rules.
 * - Compiled under `/O2 /G7`, the decrement emits `add DWORD PTR [ecx+0x198], 0xffffffff` rather than `dec DWORD PTR [ecx+0x198]` to avoid partial-flags stalls on Pentium 4 pipelines.
 */

#include "je_common.h"

struct CGameLogicState {
    uint8_t m_pad00[0x194];
    uint32_t m_nCurrentState;
    int32_t m_nActiveCount;
};

class CGameLogicControllerBase {
public:
    bool ProcessAction(uint32_t nActionParam);
};

class CGameLogicController : public CGameLogicControllerBase {
public:
    uint8_t m_pad00[0x150];
    CGameLogicState* m_pState;

    bool HandleAction(uint32_t nActionParam);
};

bool CGameLogicController::HandleAction(uint32_t nActionParam) {
    bool bResult = ProcessAction(nActionParam);
    if (bResult) {
        CGameLogicState* pState = m_pState;
        pState->m_nActiveCount--;
        pState->m_nCurrentState = 0;
    }
    return bResult;
}
