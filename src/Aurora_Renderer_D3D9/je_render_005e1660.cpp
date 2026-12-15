// Function: je_render_005e1660
// Address:  0x005e1660 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:58:48.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1660
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderState::SetRenderModeFlag (Aurora_Renderer_D3D9.cpp, VA 0x005e1660, 56 bytes, called from VA 0x00453e50) updates a single-byte render mode state field at offset +0x5c based on a requested signed-byte mode selector (`1` or `2`), preserving combined state `3` whenever the current mode is already `2`.
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking one signed 8-bit parameter (`char nMode` at `[esp+0x4]`, sign-extended via `movsx edx, BYTE PTR [esp+0x4]`; callee cleans 4 bytes via `ret 0x4`).
 * - `CAuroraRenderState::m_nRenderMode` at offset `+0x5c` (`unsigned char`): current render mode / state value (`1`, `2`, or `3`).
 * - Return value (`int` in `EAX`): `1` if `nMode` was handled (`1` or `2`), `0` for any other value.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bResult = 1`.
 * 2. Switches on `nMode`:
 *    - `case 1`: sets `m_nRenderMode` to `3` if it was previously `2`, otherwise sets it to `1`.
 *    - `case 2`: sets `m_nRenderMode` to `3` if it was previously `2`, otherwise sets it to `2`.
 *    - `default`: sets `bResult = 0` without modifying `m_nRenderMode`.
 * 3. Returns `bResult`.
 * 
 * Codegen Notes:
 * Pre-initializing `int bResult = 1;` before the `switch` causes MSVC 7.1 (`/O2`) to hold `1` in `EAX` across the entire switch dispatch, reusing `EAX` as the subtrahend in `sub edx, eax` for both cases and returning `EAX` directly in the case epilogues. Both conditional assignments lower branchlessly using `cmp BYTE PTR [ecx+0x5c], 2; sete dl` followed by `add dl, 2` (case 2) and `lea edx, [edx+edx+1]` (case 1).
 */

#include "je_common.h"

class CAuroraRenderState {
public:
    unsigned char m_pad00[0x5c];
    unsigned char m_nRenderMode;

    int SetRenderModeFlag(char nMode);
};

int CAuroraRenderState::SetRenderModeFlag(char nMode) {
    int bResult = 1;
    switch (nMode) {
    case 1:
        if (m_nRenderMode == 2) {
            m_nRenderMode = 3;
        } else {
            m_nRenderMode = 1;
        }
        break;
    case 2:
        if (m_nRenderMode == 2) {
            m_nRenderMode = 3;
        } else {
            m_nRenderMode = 2;
        }
        break;
    default:
        bResult = 0;
        break;
    }
    return bResult;
}
