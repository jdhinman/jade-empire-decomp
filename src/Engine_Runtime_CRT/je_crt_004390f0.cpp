// Function: je_crt_004390f0
// Address:  0x004390f0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:17.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004390f0
/*
 * Notes:
 * Subsystem & Role:
 * Bounded-capacity trimming helper (`CStyleStorage::TrimExcessStyles`, adjacent to `warriors\cstylestorage.h`) in `Engine_Runtime_CRT.cpp` that removes leading entries from the storage container until `m_nCount` (`+0x00`) is at most `10`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x00` (`m_nCount`): signed 32-bit element count.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Compares `m_nCount` (`[esi]`) against `10` (`0xa`); if `<= 10`, exits immediately.
 * 3. Loops while `m_nCount > 10`, pushing `0`, setting `ECX = ESI`, and calling `CStyleStorage::RemoveAt(0)` (`0x00438510`).
 * 4. Restores `ESI` and returns.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `while (m_nCount > 10) { RemoveAt(0); }` compiles to a guarded `do-while` loop with an aligned loop header (`lea ebx, [ebx+0x0]`), emitting this exact 32-byte function with zero stack delta.
 */

class CStyleStorage {
public:
    int m_nCount;

    void RemoveAt(int nIndex);
    void TrimExcessStyles();
};

void CStyleStorage::TrimExcessStyles() {
    while (m_nCount > 10) {
        RemoveAt(0);
    }
}
