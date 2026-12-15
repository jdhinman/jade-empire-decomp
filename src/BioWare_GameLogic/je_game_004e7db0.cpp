// Function: je_game_004e7db0
// Address:  0x004e7db0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:13:18.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7db0
/*
 * Notes:
 * Checks whether the given style/slot descriptor is currently active on this gameplay entity (BioWare_GameLogic.cpp, VA 0x004e7db0, 67 bytes, __thiscall returning 32-bit int boolean).
 * 
 * Parameters & layout:
 * - `this` (ECX): Owning entity holding a 13-entry array of 0x8c-byte (140-byte) slot records at +0xa28 (`m_aStyleSlots[13]`, spanning +0xa28..+0x1144), with each slot's 32-bit object ID at +0x40 (slot 0 ID at `this + 0xa68`). Immediately after the array at +0x1144 is the 8-bit `m_nActiveStyleIndex` byte.
 * - `pStyle` ([esp+4]): Pointer to a descriptor struct with its 32-bit ID at +0x8.
 * 
 * Algorithm & edge cases:
 * - Initializes `bResult = 0`; returns 0 safely if `pStyle` is null.
 * - Scans slots 0..12 linearly, comparing `m_aStyleSlots[i].m_nObjectId` with `pStyle->m_nObjectId`. On the first match, checks whether zero-extended `m_nActiveStyleIndex == i`, sets `bResult = 1` if true, and breaks. Read-only with no side effects.
 * 
 * Codegen details:
 * - Initializing `int bResult = 0` before the null check keeps `eax` live throughout, forcing `pStyle` into `esi` and the loop-invariant ID load into `edi`, then reusing `esi` as the strided pointer (`add esi, 0x8c`). Under MSVC 7.1 `/O2 /G7`, this emits `add edx, 1`, duplicated epilogues, and conditional `mov eax, 1`.
 */

#include "je_common.h"

struct CStyleDescriptor {
    unsigned char m_pad00[0x8];
    uint32_t m_nObjectId;
};

struct CCombatStyleSlot {
    unsigned char m_pad00[0x40];
    uint32_t m_nObjectId;
    unsigned char m_pad44[0x48];
};

class CCombatStyleOwner {
public:
    unsigned char m_pad000[0xa28];
    CCombatStyleSlot m_aStyleSlots[13];
    unsigned char m_nActiveStyleIndex;

    int IsStyleActive(const CStyleDescriptor* pStyle) const;
};

int CCombatStyleOwner::IsStyleActive(const CStyleDescriptor* pStyle) const {
    int bResult = 0;
    if (pStyle) {
        for (int i = 0; i < 13; ++i) {
            if (m_aStyleSlots[i].m_nObjectId == pStyle->m_nObjectId) {
                if (m_nActiveStyleIndex == i) {
                    bResult = 1;
                }
                break;
            }
        }
    }
    return bResult;
}
