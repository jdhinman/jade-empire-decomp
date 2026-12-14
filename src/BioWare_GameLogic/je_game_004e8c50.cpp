// Function: je_game_004e8c50
// Address:  0x004e8c50 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:58:47.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8c50
/*
 * Notes:
 * CNWSCreatureStats::ReleaseInventory destroys and frees the owned sub-object pointer at offset 0x2C if present, then resets the pointer field to null.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CNWSCreatureStats*`, passed in ECX): creature statistics/state owner object.
 * - `this + 0x2C` (`CNWSCreatureInventory* m_pInventory`): heap-allocated owned sub-object with a non-trivial non-virtual destructor (`0x00459970`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and `edi`, copies `this` into `edi`, and loads `m_pInventory` from `[edi + 0x2C]` into `esi`.
 * 2. Tests `esi` against null; if null, skips directly to restoring `edi`/`esi` and returning.
 * 3. Calls the non-virtual destructor `~CNWSCreatureInventory()` (`0x00459970`) with `ecx = esi`.
 * 4. Calls global `operator delete` (`0x006b2306`) with `esi` on the stack (`add esp, 4`).
 * 5. Clears `[edi + 0x2C]` to `0` so subsequent calls or destruction are idempotent.
 * 
 * Edge cases and invariants:
 * - Idempotent when called repeatedly or on an object whose `m_pInventory` is already null.
 * - Non-virtual destructor dispatch requires `m_pInventory` to point to an exact `CNWSCreatureInventory` instance (or a derived type with no custom destructor).
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` merges the explicit `if (m_pInventory != 0)` check with `delete m_pInventory`'s internal null check into a single `test esi, esi; je` guard, emitting the inlined scalar deleting sequence (`call dtor; push esi; call operator delete; add esp, 4`) followed by `mov DWORD PTR [edi+0x2C], 0` (37 bytes, 15 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CNWSCreatureInventory {
public:
    ~CNWSCreatureInventory();
};

class CNWSCreatureStats {
public:
    uint8_t m_pad000[0x2C];
    CNWSCreatureInventory* m_pInventory;

    void ReleaseInventory();
};

void CNWSCreatureStats::ReleaseInventory() {
    if (m_pInventory != 0) {
        delete m_pInventory;
        m_pInventory = 0;
    }
}
