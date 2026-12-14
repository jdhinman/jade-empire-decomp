// Function: je_crt_004015f0
// Address:  0x004015f0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:56:07.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004015f0
/*
 * Notes:
 * CExoArrayListUInt32::CountMatches counts how many elements in a dynamic 32-bit integer/handle array list equal the value referenced by `rValue`.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`const CExoArrayListUInt32*`, passed in ECX): BioWare Aurora dynamic array container with layout:
 *   - `this + 0x00` (`int m_nNum`): number of active elements currently stored.
 *   - `this + 0x04` (`int m_nArraySize`): allocated element capacity.
 *   - `this + 0x08` (`uint32_t* m_pElements`): pointer to contiguous 32-bit element buffer.
 * - `rValue` (`const uint32_t&`, `[esp + 0x04]` at entry): reference/pointer to the 32-bit value to match against each element.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_nNum` into `edx` and initializes match count `eax = 0`.
 * 2. If `m_nNum <= 0`, returns `0` immediately (`ret 0x4`) without pushing any callee-saved registers or dereferencing `rValue`.
 * 3. Otherwise loads `m_pElements` into `ecx`, preserves `esi`, hoists `*rValue` into `esi`, and iterates `edx` times comparing `[ecx]` against `esi`, incrementing `eax` on each match and advancing `ecx` by 4 bytes per element.
 * 4. Restores `esi` and returns the total match count in `eax`. No state is modified.
 * 
 * Edge cases and invariants:
 * - Safe when `m_nNum <= 0` even if `m_pElements` is null, since `m_pElements` is only loaded after the `m_nNum <= 0` guard.
 * - `rValue` must be a valid non-null reference whenever `m_nNum > 0`.
 * 
 * Compiler codegen details:
 * - Under MSVC 7.1 `/O2 /G7`, the loop is strength-reduced into a pointer walk (`add ecx, 4`) with a down-counter (`sub edx, 1; jne`), and `push esi` is sunk inside the `m_nNum > 0` path so the empty-list fast path avoids saving/restoring `esi` (37 bytes, 16 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CExoArrayListUInt32 {
public:
    int m_nNum;
    int m_nArraySize;
    uint32_t* m_pElements;

    int CountMatches(const uint32_t& rValue) const;
};

int CExoArrayListUInt32::CountMatches(const uint32_t& rValue) const {
    int nMatches = 0;
    for (int i = 0; i < m_nNum; ++i) {
        if (m_pElements[i] == rValue) {
            ++nMatches;
        }
    }
    return nMatches;
}
