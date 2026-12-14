// Function: je_game_004f5130
// Address:  0x004f5130 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:56:15.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5130
/*
 * Notes:
 * Resets a BioWare game-logic controller object (CServerCombatController::ResetCombatState) by delegating to its base reset routine and clearing two derived tracking fields.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI): pointer to the controller instance.
 * - Offset +0x378 (m_nTargetObjectId): 32-bit object ID / index reset to -1 (0xFFFFFFFF, invalid/none sentinel).
 * - Offset +0x380 (m_nCombatState): 32-bit integer state flag reset to 0.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this into ESI, and invokes ResetBaseState() (0x004d80d0) via direct __thiscall.
 * - Stores immediate 0xFFFFFFFF into [esi+0x378] and immediate 0x0 into [esi+0x380] using 10-byte mov DWORD PTR [esi+disp32], imm32 encodings (MSVC avoids xor eax, eax when only a single zero store is emitted).
 * - Restores ESI and returns cleanly with no stack frame or branches.
 */

class CServerCombatController {
public:
    unsigned char m_pad00[0x378];
    int m_nTargetObjectId;
    unsigned char m_pad37C[0x4];
    int m_nCombatState;

    void ResetBaseState();
    void ResetCombatState();
};

void CServerCombatController::ResetCombatState()
{
    ResetBaseState();
    m_nTargetObjectId = -1;
    m_nCombatState = 0;
}
