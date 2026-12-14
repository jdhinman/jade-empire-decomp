// Function: je_game_004e6a70
// Address:  0x004e6a70 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:37:19.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6a70
/*
 * Notes:
 * Role & Subsystem: Read-only 32-bit integer table accessor in BioWare_GameLogic.cpp (VA 0x004E6A70, 46 bytes). Invoked by the NWScript VM command handler at 0x00484520, which pops script integer arguments from the VM stack, queries this manager object (retrieved from the global game application manager), and pushes the returned int32 result back onto the script stack.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, callee cleans 8 bytes via ret 8) with two signed int32 parameters: nEntryIndex ([esp+0x4]) and nValueIndex ([esp+0x8]). The owning class stores a fixed array of 13 CGameRecordEntry records starting at offset +0xA34, each 0x8C (140 = 35 * 4) bytes wide. Sibling accessors in the same TU confirm the record layout: entry +0x00 (class +0xA34) holds byte flags read by 0x004E6AD0, entry +0x04 (class +0xA38) holds the int32 value array read by this method, and entry +0x50 (class +0xA84) holds an int32 status field written by 0x004E6AA0.
 * 
 * Algorithm, Side Effects & Edge Cases: Pure read-only lookup with no state mutation. Checks 0 <= nEntryIndex < 13 and returns 0 when nEntryIndex is negative or >= 13. Note that nValueIndex is not bounds-checked; passing a negative or oversized index reads adjacent struct fields or neighboring entries in memory.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 strength-reduces the 140-byte (35-dword) stride into eax = nEntryIndex * 8 - nEntryIndex (*7), then edx = nValueIndex + eax * 4 + eax (nValueIndex + nEntryIndex * 35), indexing DWORD PTR [ecx + edx*4 + 0xA38] in a single load.
 */

#include "je_common.h"

struct CGameRecordEntry {
    uint8_t m_aFlags[4];
    int32_t m_aValues[19];
    int32_t m_nStatus;
    uint8_t m_pad54[0x38];
};

class CGameRuleManager {
public:
    uint8_t m_pad00[0xA34];
    CGameRecordEntry m_aEntries[13];

    int32_t GetEntryValue(int32_t nEntryIndex, int32_t nValueIndex);
};

int32_t CGameRuleManager::GetEntryValue(int32_t nEntryIndex, int32_t nValueIndex) {
    if (nEntryIndex >= 0 && nEntryIndex < 13) {
        return m_aEntries[nEntryIndex].m_aValues[nValueIndex];
    }
    return 0;
}
