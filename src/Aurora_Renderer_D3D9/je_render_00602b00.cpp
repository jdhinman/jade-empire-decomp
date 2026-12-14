// Function: je_render_00602b00
// Address:  0x00602b00 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:05:36.834Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602b00
/*
 * Notes:
 * CAuroraRenderArrayList::CountMatches counts how many 32-bit entries in a D3D9 renderer dynamic array container match the value referenced by `rValue`.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`const CAuroraRenderArrayList*`, passed in ECX): Aurora renderer dynamic array (`CExoArrayList` layout) with:
 *   - `this + 0x00` (`uint32_t* m_pElements`): pointer to contiguous array of 32-bit handles/pointers/IDs.
 *   - `this + 0x04` (`int m_nNum`): number of active elements currently stored.
 *   - `this + 0x08` (`int m_nArraySize`): allocated capacity.
 * - `rValue` (`const uint32_t&`, `[esp + 0x04]`): reference to the 32-bit target value to count.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_nNum` from `[ecx + 0x04]` into `edx` and clears the match counter `eax = 0`.
 * 2. If `m_nNum <= 0`, returns `0` immediately (`ret 0x4`) without saving `esi` or dereferencing `rValue`.
 * 3. Otherwise loads `m_pElements` from `[ecx]` into `ecx`, preserves `esi`, hoists `*rValue` into `esi`, and loops `edx` times comparing `[ecx]` to `esi`, incrementing `eax` on each match and advancing `ecx` by 4 bytes.
 * 4. Restores `esi` and returns the match count in `eax`. Read-only; no state is mutated.
 * 
 * Edge cases and invariants:
 * - Safe on empty arrays (`m_nNum <= 0`) even if `m_pElements` is null.
 * - `rValue` must be valid whenever `m_nNum > 0`.
 * 
 * Compiler codegen details:
 * - Under MSVC 7.1 `/O2 /G7`, the loop is strength-reduced to a pointer stride (`add ecx, 4`) and down-counter (`sub edx, 1; jne`), with `push esi` sunk past the `jle` empty-array guard (37 bytes, 16 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CAuroraRenderArrayList {
public:
    uint32_t* m_pElements;
    int m_nNum;
    int m_nArraySize;

    int CountMatches(const uint32_t& rValue) const;
};

int CAuroraRenderArrayList::CountMatches(const uint32_t& rValue) const {
    int nMatches = 0;
    for (int i = 0; i < m_nNum; ++i) {
        if (m_pElements[i] == rValue) {
            ++nMatches;
        }
    }
    return nMatches;
}
