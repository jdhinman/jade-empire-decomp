// Function: je_crt_004d8ac0
// Address:  0x004d8ac0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:03.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8ac0
/*
 * Notes:
 * CResourceSlotTable::GetEntry (VA 0x004d8ac0, 27 bytes) is a bounds-checked `__thiscall` indexed getter in `Engine_Runtime_CRT.cpp` that retrieves a 32-bit entry pointer from a 4-element pointer array stored at offset +0x34, returning NULL if the signed index is out of range `[0, 3]`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the table/container object. Offset +0x34 holds `void** m_ppEntries`, a pointer to an array of at least 4 entry pointers.
 * - `nIndex` (`[esp+0x4]`, `int`): Signed 0-based slot index to query.
 * 
 * Algorithm and Side Effects:
 * 1. Tests `nIndex < 0` (`test eax, eax; jl`) and `nIndex >= 4` (`cmp eax, 4; jge`).
 * 2. If out of range, returns `0` (NULL) via `xor eax, eax; ret 0x4`.
 * 3. Otherwise dereferences `m_ppEntries` at `this+0x34` and returns `m_ppEntries[nIndex]` (`[ecx+eax*4]`).
 * 
 * Edge Cases and Compiler Codegen:
 * The function guards against negative and >= 4 indices, but assumes `m_ppEntries` is non-NULL whenever `0 <= nIndex < 4`. Compiled under MSVC 7.1 `/O2 /Oy`, it emits 10 compact instructions with two `ret 0x4` exit points and no stack frame.
 */

class CResourceSlotTable {
public:
    unsigned char m_pad00[0x34];
    void** m_ppEntries; // +0x34

    void* GetEntry(int nIndex);
};

void* CResourceSlotTable::GetEntry(int nIndex) {
    if (nIndex < 0 || nIndex >= 4) {
        return 0;
    }
    return m_ppEntries[nIndex];
}
