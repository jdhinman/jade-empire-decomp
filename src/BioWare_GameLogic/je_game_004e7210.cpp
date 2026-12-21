// Function: je_game_004e7210
// Address:  0x004e7210 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:00:28.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7210
/*
 * Notes:
 * Bounds-checked accessor for a fixed array of 13 records at this+0xA80. Each record is 140 bytes (35 ints, scaled as index*7 then *5*4), and the function returns the first 32-bit field of the selected record, or 0 when the signed index is negative or >= 13. In Jade Empire this is likely a lookup helper over per-slot gameplay state (for example party, character or AI slots); the signed check guards both ends and the zero fallback lets callers treat an invalid index as an empty slot. Defined as a non-static __thiscall member so this arrives in ECX and the single stack argument is cleaned by ret 0x4, matching the original ABI and codegen.
 */

struct Entry {
    int m_values[35];
};

struct Obj {
    char m_pad[0xA80];
    Entry m_entries[13];

    int Get(int index);
};

int Obj::Get(int index) {
    int result = 0;
    if (index >= 0 && index < 13) {
        result = m_entries[index].m_values[0];
    }
    return result;
}
