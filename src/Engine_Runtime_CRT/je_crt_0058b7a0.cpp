// Function: je_crt_0058b7a0
// Address:  0x0058b7a0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:37.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b7a0
/*
 * Notes:
 * Role & Subsystem:
 * `CExoItemCollection::ProcessAllItemsReverse` (VA 0x0058b7a0, 36 bytes) in `Engine_Runtime_CRT.cpp`. Iterates backward over all entries in a counted collection from `m_nItemCount - 1` down to `0` and invokes `ProcessItem(i, nParam)` (`0x0058b720`) on each index. Called across engine/game cleanup and update paths (`0x00438320`, `0x004c6890`, `0x004ca0b0`, `0x004cc1b0`, `0x004eef00`, `0x00509690`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CExoItemCollection*`): Collection object; offset `+0x00` holds `int32_t m_nItemCount`.
 * - `nParam` (`[esp+0x4]`, `uint32_t`): Forwarded 32-bit parameter passed as the second argument to `ProcessItem(i, nParam)`.
 * 
 * Algorithm & Side Effects:
 * - Initializes signed loop index `i = m_nItemCount - 1`.
 * - If `i < 0` (i.e., `m_nItemCount <= 0`), skips the loop body without pushing `ebx` and returns immediately (`ret 0x4`).
 * - Otherwise saves `ebx`, caches `nParam` in `ebx`, and calls `this->ProcessItem(i, nParam)` (`0x0058b720`, `__thiscall`, callee cleans 8 bytes) while decrementing `i` until `i < 0`. Reverse iteration safely supports removal or teardown of indexed elements.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 4 bytes).
 * - A signed countdown `for (int32_t i = m_nItemCount - 1; i >= 0; --i)` emits `sub esi, 1; js` at loop entry, shrink-wrapped `push ebx` inside the loop, and `sub esi, 1; jns` at the back-edge for an exact 18-instruction match.
 */

#include "je_common.h"

class CExoItemCollection {
public:
    int32_t m_nItemCount;

    void ProcessItem(int32_t nIndex, uint32_t nParam);
    void ProcessAllItemsReverse(uint32_t nParam);
};

void CExoItemCollection::ProcessAllItemsReverse(uint32_t nParam) {
    for (int32_t i = m_nItemCount - 1; i >= 0; --i) {
        ProcessItem(i, nParam);
    }
}
