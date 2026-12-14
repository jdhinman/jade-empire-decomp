// Function: je_game_00513fa0
// Address:  0x00513fa0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:02:29.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513fa0
/*
 * Notes:
 * Role & Subsystem:
 * CGameLogicEntry::GetCategoryName (BioWare_GameLogic.cpp) returns a copy of a 12-byte string/name entry from a global lookup table indexed by an 8-bit category index stored on the receiver object.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the receiver object in ECX and a hidden return-value pointer (sret) at [esp+0x4] (callee-cleaned via ret 0x4). Key fields and globals:
 * - +0x4C (uint8_t m_nCategoryIndex): unsigned 8-bit index into the global table.
 * - g_aCategoryNames (0x0076CB10): global array of 12-byte CAuroraString objects (stride 12 = 3 * 4 bytes) with a non-trivial copy constructor (0x00653540) and destructor.
 * 
 * Algorithm & Side Effects:
 * Zero-extends m_nCategoryIndex (+0x4C), computes `&g_aCategoryNames[m_nCategoryIndex]` (base + index * 12), and invokes the CAuroraString copy constructor into the caller-supplied sret buffer, returning the sret pointer in EAX.
 * 
 * Edge Cases & Invariants:
 * No bounds check is performed on m_nCategoryIndex beyond its natural uint8_t range (0..255).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy /EHsc, returning a non-trivial destructible object by value causes the compiler to reserve a 4-byte stack slot (`push ecx` / `pop ecx`) for the hidden return-object-constructed bitmask, initialize it to 0 (`mov DWORD PTR [esp+0x8], 0`) before calling the copy constructor, scale the index by 12 via `lea eax, [eax+eax*2]; lea ecx, [eax*4+addr]`, and return the sret pointer in EAX in 43 bytes.
 */

#include "je_common.h"

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CAuroraString(const CAuroraString& other);
    ~CAuroraString();
};

extern CAuroraString g_aCategoryNames[256];

class CGameLogicEntry {
public:
    unsigned char m_pad00[0x4C];
    uint8_t m_nCategoryIndex;

    CAuroraString GetCategoryName();
};

CAuroraString CGameLogicEntry::GetCategoryName() {
    return g_aCategoryNames[m_nCategoryIndex];
}
