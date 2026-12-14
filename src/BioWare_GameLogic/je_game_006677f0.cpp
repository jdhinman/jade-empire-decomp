// Function: je_game_006677f0
// Address:  0x006677f0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:08.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006677f0
/*
 * Notes:
 * CGameLogicTables::ResetPrimaryEntries (BioWare_GameLogic.cpp, VA 0x006677f0, 31 bytes) is a zero-argument __thiscall wrapper that resets the 43-entry primary game-logic table embedded at offset +0xddf8 of the owning table manager object.
 * 
 * Role & Subsystem:
 * Part of the BioWare game-logic table management subsystem (`BioWare_GameLogic.cpp`). The owning class stores multiple fixed-capacity tables of 28-byte (0x1c) entry records alongside two parallel 44-DWORD (0xb0-byte) index/flag arrays. This method delegates clearing/resetting the primary 43-entry (`0x2b`) table to the shared helper `ResetEntryTable` (0x006676c0).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the owning `CGameLogicTables` instance, forwarded unchanged in ECX to `ResetEntryTable`.
 * - `+0xddf8` (`m_aPrimaryEntries`): array of 43 (`0x2b`) 28-byte `CGameTableEntry` structs (1204 / 0x4b4 bytes).
 * - `+0xe2b0` (`m_aPrimaryIndices`): parallel array of 44 32-bit integers (176 / 0xb0 bytes).
 * - `+0xe360` (`m_aPrimaryFlags`): parallel array of 44 32-bit integers (176 / 0xb0 bytes).
 * 
 * Algorithm & Side Effects:
 * Invokes `this->ResetEntryTable(m_aPrimaryEntries, m_aPrimaryIndices, m_aPrimaryFlags, 0x2b, 0)` (0x006676c0). On first initialization (when global flag 0x00769d74 is non-zero), `ResetEntryTable` zero-fills all `0x2b * 0x1c` bytes of the entry array via `rep stosd`/`rep stosb`; on subsequent calls, it clears the first DWORD of each 28-byte entry in a loop and updates the parallel index/flag arrays.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Pushes `0` and `0x2b`, computes member addresses via `lea` alternating `eax`/`edx`/`eax` against `ecx`, calls the 5-argument __thiscall callee (which cleans all 20 bytes of stack arguments), and returns with plain `ret`.
 */

struct CGameTableEntry {
    unsigned char m_data[0x1c];
};

class CGameLogicTables {
public:
    unsigned char m_pad0000[0xddf8];
    CGameTableEntry m_aPrimaryEntries[0x2b];
    unsigned char m_padE2AC[0x04];
    int m_aPrimaryIndices[0x2c];
    int m_aPrimaryFlags[0x2c];

    void ResetEntryTable(CGameTableEntry* pEntries, int* pIndices, int* pFlags, int nCount, int nMode);
    void ResetPrimaryEntries();
};

void CGameLogicTables::ResetPrimaryEntries() {
    ResetEntryTable(m_aPrimaryEntries, m_aPrimaryIndices, m_aPrimaryFlags, 0x2b, 0);
}
