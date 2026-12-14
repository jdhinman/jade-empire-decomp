// Function: je_crt_00456dd0
// Address:  0x00456dd0 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:22:55.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456dd0
/*
 * Notes:
 * CObjectStateController::SetSubState (0x00456dd0, 52 bytes, Engine_Runtime_CRT.cpp) is a __thiscall state-transition mutator that updates an object's secondary state channel while coordinating with its primary state channel and preserving the previous sub-state when clamping occurs.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): state controller object with paired shadow/active state fields:
 *   - `+0x28`: `int m_nPreviousSubState` (shadow/backup of the secondary state, paired with `+0x24` for the primary state).
 *   - `+0xb0`: `int m_nPrimaryState` (active primary state).
 *   - `+0xb8`: `int m_nSubState` (active secondary state).
 * - `nNewState` (`[esp+0x4]`): requested new secondary state value.
 * 
 * Algorithm & Side Effects:
 * - If `nNewState == 3`:
 *   - When `m_nPrimaryState != 3`, saves the current `m_nSubState` into `m_nPreviousSubState`, clamps `m_nSubState` to `2`, and returns `2`.
 *   - When `m_nPrimaryState == 3`, leaves `m_nPreviousSubState` unchanged, stores `3` into `m_nSubState`, and returns `3`.
 * - If `nNewState != 3`, writes `nNewState` to both `m_nPreviousSubState` and `m_nSubState` and returns `nNewState`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), returning the assigned integer value (`2` vs `nNewState`) causes the compiler to materialize `mov eax, 0x2` before `mov [ecx+0xb8], eax; ret 0x4` on the clamped early-return path, and to share the `mov [ecx+0xb8], eax; ret 0x4` epilogue between the `m_nPrimaryState == 3` and `nNewState != 3` paths.
 */

#include "je_common.h"

class CObjectStateController {
public:
    unsigned char m_pad00[0x28];
    int m_nPreviousSubState;
    unsigned char m_pad2C[0x84];
    int m_nPrimaryState;
    unsigned char m_padB4[0x4];
    int m_nSubState;

    int SetSubState(int nNewState);
};

int CObjectStateController::SetSubState(int nNewState) {
    if (nNewState == 3) {
        if (m_nPrimaryState != 3) {
            m_nPreviousSubState = m_nSubState;
            m_nSubState = 2;
            return 2;
        }
    } else {
        m_nPreviousSubState = nNewState;
    }
    m_nSubState = nNewState;
    return nNewState;
}
