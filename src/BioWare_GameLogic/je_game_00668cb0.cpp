// Function: je_game_00668cb0
// Address:  0x00668cb0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:45.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668cb0
/*
 * Notes:
 * Subsystem & Role:
 * Resource metadata entry default constructor CResourceEntry::CResourceEntry in BioWare_GameLogic.cpp. Constructs the embedded 12-byte CExoString at offset +0x00 via 0x00653480, zeroes four consecutive 32-bit fields at +0x0C through +0x18, and returns this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResourceEntry* being initialized:
 *   - +0x00..+0x0B: CExoString12 m_sName.
 *   - +0x0C, +0x10, +0x14, +0x18: four 32-bit fields zeroed to 0.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and invokes CExoString12::CExoString12().
 * 2. Zeroes EAX and stores 0 into [esi+0x0C], [esi+0x10], [esi+0x14], and [esi+0x18].
 * 3. Returns this in EAX after restoring ESI.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 reuses a single xor eax, eax across all four dword zero initializations, matching all 11 instructions identically.
 */

class CExoString12 {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
    CExoString12();
};

class CResourceEntry {
public:
    CExoString12 m_sName;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    int m_nField18;

    CResourceEntry();
};

CResourceEntry::CResourceEntry() {
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField14 = 0;
    m_nField18 = 0;
}
