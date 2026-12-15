// Function: je_game_00686830
// Address:  0x00686830 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:20.006Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686830
/*
 * Notes:
 * CGameLogicSubController::Deactivate is a __thiscall teardown/reset override (BioWare Aurora game logic subsystem, VA 0x00686830, 15 bytes) that clears a derived 32-bit state field at offset +0xdc and chains into the base controller deactivation routine at 0x00685b90.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CGameLogicSubController, inheriting from CGameLogicControllerBase (0xdc bytes).
 * - Offset +0xdc: 32-bit integer or pointer field m_nSubState cleared to 0 prior to base deactivation.
 * - Base offsets (used by 0x00685b90): +0x04 active flag and +0x10 owned interface/listener pointer.
 * 
 * Algorithm & Side Effects:
 * Writes 0 directly to [this + 0xdc], then tail-jumps to CGameLogicControllerBase::DeactivateBase (0x00685b90) with ECX unchanged. The base method checks and clears the active flag at +0x04 and notifies/releases the sub-interface at +0x10 when present.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, the 32-bit immediate store (`mov dword ptr [ecx+0DCh], 0`, 10 bytes) followed by a parameterless __thiscall member call is tail-call optimized into a 5-byte relative jump (`jmp rel32`), yielding an exact 2-instruction / 15-byte body with zero stack frame overhead.
 */

class CGameLogicControllerBase {
public:
    unsigned char m_pad00[0xdc];
    void DeactivateBase();
};

class CGameLogicSubController : public CGameLogicControllerBase {
public:
    int m_nSubState;

    void Deactivate();
};

void CGameLogicSubController::Deactivate() {
    m_nSubState = 0;
    DeactivateBase();
}
