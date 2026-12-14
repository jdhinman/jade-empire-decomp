// Function: je_game_0047a120
// Address:  0x0047a120 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:16:02.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a120
/*
 * Notes:
 * Setter method CSWSCreature::SetMinHealth(int nMinHealth) in BioWare_GameLogic.cpp at VA 0x0047A120 (39 bytes).
 * 
 * Role & Subsystem:
 * Updates the minimum-health floor on a server-side creature instance (CSWSCreature) used by Jade Empire's combat and scripting subsystem (e.g., preventing plot-critical or tutorial actors from dropping below a scripted health threshold).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): pointer to the CSWSCreature instance.
 *   - `+0x4C8` (int m_nMinHealth): minimum allowed health floor stored as a 32-bit value.
 * - `nMinHealth` ([esp+0x4] on entry, cleaned via `ret 0x4`): new minimum health value to assign.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves ESI on the stack and copies `this` from ECX into ESI so it survives the cdecl call.
 * 2. Calls the engine's debug/on-screen logging helper DisplayDebugMessage (0x005E4E30, __cdecl) with four arguments pushed right-to-left: duration 3.0f (0x40400000), channel 6, category 6, and string literal "Setting Min Health" (0x006EB05C).
 * 3. Loads `nMinHealth` from [esp+0x18] (accounting for saved ESI + 16 bytes of cdecl arguments + return address), cleans the 16-byte cdecl argument frame (`add esp, 0x10`), and writes the value to `[esi+0x4C8]`.
 * 4. Restores ESI and returns with `ret 0x4`.
 * 
 * Edge Cases & Codegen Notes:
 * - No clamping or validation is performed on `nMinHealth`; any 32-bit value passed by the caller (such as NWScript command handler at 0x004F1200) is stored directly.
 * - Compiled under MSVC .NET 2003 (/O2 /Oy), which schedules the load of `nMinHealth` before `add esp, 0x10` and passes float literal 3.0f directly as an immediate 32-bit push (0x40400000) without touching the x87 FPU.
 */

#include "je_common.h"

extern void DisplayDebugMessage(const char* sMessage, int nCategory, int nChannel, float fDuration);

class CSWSCreature {
public:
    unsigned char m_pad000[0x4C8];
    int m_nMinHealth;

    void SetMinHealth(int nMinHealth);
};

void CSWSCreature::SetMinHealth(int nMinHealth) {
    DisplayDebugMessage("Setting Min Health", 6, 6, 3.0f);
    m_nMinHealth = nMinHealth;
}
