// Function: je_game_00423ba0
// Address:  0x00423ba0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:50:55.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423ba0
/*
 * Notes:
 * CGameAbilityTable::GetAbilityId (VA 0x00423ba0, 30 bytes) is an unsigned bounds-checked `__thiscall` indexed getter in `BioWare_GameLogic.cpp` that reads the first 32-bit field (`m_nAbilityId` at +0x00) of an entry in an array of 188-byte (0xBC) records stored at `this+0x00`, returning 0 when `nIndex >= m_nCount`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the table container. Offset +0x00 holds `CGameAbilityRecord* m_pRecords` (element stride 0xBC = 188 bytes) and offset +0x04 holds `unsigned int m_nCount`.
 * - `nIndex` (`[esp+0x4]`, `unsigned int`): Unsigned 0-based index into `m_pRecords`.
 * 
 * Algorithm and Side Effects:
 * 1. Performs an unsigned bounds check `nIndex >= m_nCount` (`cmp eax, [ecx+0x4]; jae`).
 * 2. If in range, computes the 188-byte offset via `((nIndex * 3) << 4 - nIndex) * 4` (`47 * 4 = 188`) and returns `m_pRecords[nIndex].m_nAbilityId` (`[eax+edx*4]`).
 * 3. If out of range, returns `0` (`xor eax, eax; ret 0x4`).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, multiplication by 188 (0xBC = 47 * 4) is strength-reduced to `lea edx, [eax+eax*2]; shl edx, 4; sub edx, eax; mov eax, [eax+edx*4]`, compiling to 11 compact instructions with no stack frame.
 */

struct CGameAbilityRecord {
    int m_nAbilityId;            // +0x00
    unsigned char m_pad04[0xb8]; // total size = 0xbc (188 bytes)
};

class CGameAbilityTable {
public:
    CGameAbilityRecord* m_pRecords; // +0x00
    unsigned int m_nCount;          // +0x04

    int GetAbilityId(unsigned int nIndex);
};

int CGameAbilityTable::GetAbilityId(unsigned int nIndex) {
    if (nIndex < m_nCount) {
        return m_pRecords[nIndex].m_nAbilityId;
    }
    return 0;
}
