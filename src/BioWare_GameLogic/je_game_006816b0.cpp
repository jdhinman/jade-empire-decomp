// Function: je_game_006816b0
// Address:  0x006816b0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:53.373Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006816b0
/*
 * Notes:
 * CGameLogicController::ResetStateFlag is a minimal __thiscall mutator (BioWare Aurora game logic subsystem, VA 0x006816b0, 11 bytes) that clears a 32-bit state/pointer field at object offset +0x14c to zero.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to the owning controller/entity instance containing a 32-bit integer or pointer field m_nStateFlag at byte offset +0x14c.
 * - No stack arguments; void return.
 * 
 * Algorithm & Side Effects:
 * Directly stores immediate 0 into the 32-bit slot at [this + 0x14c] and returns immediately. Does not read any other fields, allocate or free memory, or modify callee-saved registers.
 * 
 * Edge Cases & Compiler Codegen:
 * Assumes `this` is non-null (standard C++ member function invariant). Under MSVC 7.1 /O2, the single assignment compiles to a 10-byte immediate memory store (`mov dword ptr [ecx+14Ch], 0`, opcode C7 81 4C 01 00 00 00 00 00 00) followed by a 1-byte `ret`, matching the 11-byte target with zero stack frame overhead.
 */

class CGameLogicController {
public:
    unsigned char m_pad000[0x14c];
    int m_nStateFlag;

    void ResetStateFlag();
};

void CGameLogicController::ResetStateFlag() {
    m_nStateFlag = 0;
}
