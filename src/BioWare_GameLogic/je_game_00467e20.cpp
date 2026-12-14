// Function: je_game_00467e20
// Address:  0x00467e20 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:50.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467e20
/*
 * Notes:
 * CGameCombatController::IsPrimaryModeActive checks whether the controller's state-data subobject is non-null and its byte mode field at offset +0xF0 equals 1.
 * 
 * Subsystem & Parameters:
 * - Part of the gameplay / combat controller subsystem (__thiscall, takes no explicit arguments, returns int 1 or 0).
 * 
 * Key Struct Layout & Offsets:
 * - CGameCombatController::m_pStateData (CCombatStateData*) resides at +0x30.
 * - CCombatStateData::m_nActiveMode (unsigned char) resides at +0xF0.
 * 
 * Algorithm & Side Effects:
 * - Loads m_pStateData into eax and tests for null. If null, returns 0 via xor eax, eax; ret.
 * - If non-null, compares BYTE PTR [eax+0xF0] against 1 and returns the boolean result in eax via xor ecx, ecx; sete cl; mov eax, ecx; ret.
 * - Pure read-only predicate with no side effects.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), returning m_pStateData->m_nActiveMode == 1 inside an if (m_pStateData != 0) guard emits the exact 10-instruction sequence with separate return paths, matching identically.
 */

struct CCombatStateData {
    unsigned char m_pad00[0xF0];
    unsigned char m_nActiveMode;
};

class CGameCombatController {
public:
    unsigned char m_pad00[0x30];
    CCombatStateData* m_pStateData;

    int IsPrimaryModeActive();
};

int CGameCombatController::IsPrimaryModeActive()
{
    if (m_pStateData != 0)
    {
        return m_pStateData->m_nActiveMode == 1;
    }
    return 0;
}
