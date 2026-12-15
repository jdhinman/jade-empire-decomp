// Function: je_crt_00435c20
// Address:  0x00435c20 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:18:42.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435c20
/*
 * Notes:
 * CStyleStorage::GetNumUsableStyles (cstylestorage.h / ccombat.cpp, VA 0x00435c20) counts the number of currently usable, non-disabled combat styles in a creature's 10-slot style storage table.
 * 
 * Parameters & Struct Layout:
 * - __thiscall with `this` (CStyleStorage*) in ECX, 0 stack arguments, returns `int` count in EAX.
 * - CStyleStorage contains a fixed 10-element array of 0x40-byte CCombatStyleSlot entries:
 *   - +0x00: `int m_nStyleId` (-1 indicates an empty slot)
 *   - +0x24: `int m_bUsable` (non-zero when style is available/usable in current combat state)
 *   - +0x3c: `int m_bDisabled` (0 when style is not locked/disabled)
 * 
 * Algorithm & Callers:
 * - Iterates over all 10 style slots and increments the counter whenever `m_nStyleId != -1 && m_bUsable != 0 && m_bDisabled == 0`.
 * - Pure const query with no side effects. Called by combat AI decision logic (0x443e83, 0x443ebf, 0x443efc) to check whether the creature has enough usable styles to switch styles or execute style-dependent actions.
 * 
 * Compiler Codegen:
 * - Compiled with MSVC 7.1 `/O2 /G7`: the 10-iteration loop is unrolled 5x2 (`esi = 2`, pointer stride `0x140 = 5 * 0x40`, biased by `+0x3c` to use signed byte displacements for the first slot), using `-1` in EDX (`or edx, -1`) and `add eax, 1` / `sub esi, 1` P4-tuned increments.
 */

struct CCombatStyleSlot {
    int m_nStyleId;
    unsigned char m_pad04[0x20];
    int m_bUsable;
    unsigned char m_pad28[0x14];
    int m_bDisabled;
};

class CStyleStorage {
public:
    CCombatStyleSlot m_aSlots[10];

    int GetNumUsableStyles() const;
};

int CStyleStorage::GetNumUsableStyles() const {
    int nCount = 0;
    for (int i = 0; i < 10; ++i) {
        if (m_aSlots[i].m_nStyleId != -1 &&
            m_aSlots[i].m_bUsable != 0 &&
            m_aSlots[i].m_bDisabled == 0) {
            ++nCount;
        }
    }
    return nCount;
}
