// Function: je_game_00681590
// Address:  0x00681590 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:30.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681590
/*
 * Notes:
 * Subsystem & Role:
 * Flying shooter minigame setter SetShooterLevelResRef in BioWare_GameLogic.cpp. Copies a 16-byte CResRef passed by value into the global shooter level resource reference at 0x008885F8 using CResRef::operator= (0x00655020).
 * 
 * Parameters & Key Offsets:
 * - resRef ([esp+0x14] after local temp allocation): CResRefEx passed by value on the __cdecl stack.
 * - g_shooterLevelResRef (0x008885F8): global 16-byte CResRef destination.
 * 
 * Algorithm & Side Effects:
 * 1. Reserves 16 bytes on the stack (sub esp, 0x10) for the discarded CResRef return value of operator=.
 * 2. Pushes &resRef and the hidden return slot pointer, loads &g_shooterLevelResRef into ECX, calls CResRef::operator=, releases the 16-byte temp, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 by-value CResRef assignment wrapper cleanly with zero stack delta.
 */

class CResRefEx {
public:
    char m_resRef[16];
    CResRefEx operator=(const CResRefEx& rhs);
};

extern CResRefEx g_shooterLevelResRef;

void __cdecl SetShooterLevelResRef(CResRefEx resRef) {
    g_shooterLevelResRef = resRef;
}
