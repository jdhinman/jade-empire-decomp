// Function: je_game_004e7280
// Address:  0x004e7280 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:18:01.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7280
/*
 * Notes:
 * CSWPartyTable::SetFollowerSupportState is a party-management setter in BioWare_GameLogic.cpp that updates a 32-bit state field for one of the 13 follower slots in Jade Empire's party table. Its primary caller is a BioWare NWScript command handler (0x0048e490) that pops two integers from the virtual machine stack, fetches the active CSWPartyTable instance from CServerExoApp, and forwards both arguments to this method.
 * 
 * Parameters and layout: uses __thiscall with the CSWPartyTable pointer in ECX, int32_t nFollowerIndex at [esp+0x4], and int32_t nState at [esp+0x8]. The party table stores an inline array of 13 SPartyFollowerEntry records (0x8C / 140 bytes each) beginning at offset 0xA28, immediately followed by uint8_t m_nActiveFollowerIndex at 0x1144. Within each entry, offset +0x40 (base 0xA68) holds the follower creature OID, +0x54 (base 0xA7C) holds m_nSupportState written by this function, and +0x58 (base 0xA80) holds the adjacent state field read by the neighboring getter.
 * 
 * Algorithm and invariants: performs a signed range check requiring nFollowerIndex >= 0 and nFollowerIndex < 13. Out-of-range indices return immediately without modifying memory; valid indices overwrite m_aFollowers[nFollowerIndex].m_nSupportState with nState without clamping or triggering side effects.
 * 
 * Codegen: compiled as a 39-byte leaf __thiscall (ret 0x8, zero stack frame). MSVC 7.1 strength-reduces the 140-byte struct stride into (edx*8 - edx) * 5 * 4 via two LEA instructions, a SUB, and scaled memory indexing [ecx + eax*4 + 0xA7C].
 */

#include "je_common.h"

struct SPartyFollowerEntry {
    uint8_t m_pad00[0x40];
    uint32_t m_oidCreature;
    uint8_t m_pad44[0x10];
    int32_t m_nSupportState;
    int32_t m_nAvailabilityState;
    uint8_t m_pad5C[0x30];
};

class CSWPartyTable {
public:
    uint8_t m_pad00[0xA28];
    SPartyFollowerEntry m_aFollowers[13];
    uint8_t m_nActiveFollowerIndex;

    void SetFollowerSupportState(int32_t nFollowerIndex, int32_t nState);
};

void CSWPartyTable::SetFollowerSupportState(int32_t nFollowerIndex, int32_t nState) {
    if (nFollowerIndex >= 0 && nFollowerIndex < 13) {
        m_aFollowers[nFollowerIndex].m_nSupportState = nState;
    }
}
