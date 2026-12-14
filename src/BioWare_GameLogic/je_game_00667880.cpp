// Function: je_game_00667880
// Address:  0x00667880 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:24.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667880
/*
 * Notes:
 * CGameLogicTables::ResetSecondaryEntries (BioWare_GameLogic.cpp, VA 0x00667880, 31 bytes) is a zero-argument __thiscall wrapper that resets the 6-entry secondary game-logic table embedded at offset +0xe898 of the owning table manager object.
 * 
 * Role & Subsystem:
 * Part of the BioWare game-logic table management subsystem (`BioWare_GameLogic.cpp`), sibling to `ResetPrimaryEntries` (0x006677f0). The owning class maintains several fixed-capacity arrays of 28-byte (0x1c) entry records paired with two parallel 44-DWORD (0xb0-byte) index and flag arrays. This method delegates resetting the 6-entry (`0x06`) secondary table to `ResetEntryTable` (0x006676c0).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the owning `CGameLogicTables` instance, forwarded unchanged in ECX to `ResetEntryTable`.
 * - `+0xe898` (`m_aSecondaryEntries`): array of 6 (`0x06`) 28-byte `CGameTableEntry` structs (168 / 0xa8 bytes, followed by 4 bytes of padding).
 * - `+0xe944` (`m_aSecondaryIndices`): parallel array of 44 32-bit integers (176 / 0xb0 bytes).
 * - `+0xe9f4` (`m_aSecondaryFlags`): parallel array of 44 32-bit integers (176 / 0xb0 bytes).
 * 
 * Algorithm & Side Effects:
 * Invokes `this->ResetEntryTable(m_aSecondaryEntries, m_aSecondaryIndices, m_aSecondaryFlags, 0x06, 0)` (0x006676c0). Depending on the one-time initialization flag at 0x00769d74, `ResetEntryTable` either zero-fills the entire `6 * 28`-byte entry buffer or clears the leading DWORD of each entry and resets the associated index/flag arrays.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with frameless codegen. Pushes `0` and `0x6`, computes the three member addresses using `lea` alternating `eax`/`edx`/`eax` relative to `ecx`, calls the 5-argument __thiscall callee (callee cleans 20 bytes), and returns with plain `ret`.
 */

struct CGameTableEntry {
    unsigned char m_data[0x1c];
};

class CGameLogicTables {
public:
    unsigned char m_pad0000[0xe898];
    CGameTableEntry m_aSecondaryEntries[0x06];
    unsigned char m_padE940[0x04];
    int m_aSecondaryIndices[0x2c];
    int m_aSecondaryFlags[0x2c];

    void ResetEntryTable(CGameTableEntry* pEntries, int* pIndices, int* pFlags, int nCount, int nMode);
    void ResetSecondaryEntries();
};

void CGameLogicTables::ResetSecondaryEntries() {
    ResetEntryTable(m_aSecondaryEntries, m_aSecondaryIndices, m_aSecondaryFlags, 0x06, 0);
}
