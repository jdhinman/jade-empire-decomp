// Function: je_game_0050fe80
// Address:  0x0050fe80 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:55.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fe80
/*
 * Notes:
 * CGameObjectBinding::SetTargetId(const unsigned long& rTargetId) (VA 0x0050fe80, BioWare_GameLogic.cpp) is a 12-byte __thiscall setter that copies a 32-bit value referenced by its parameter into member offset +0x18.
 * 
 * Role & Subsystem:
 * Part of the BioWare Aurora game-logic translation unit (BioWare_GameLogic.cpp), this mutator updates a 32-bit object identifier or handle stored at offset +0x18 of a game-logic binding structure.
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX.
 * - Stack parameter `[esp+0x4]`: `const unsigned long& rTargetId` (non-null pointer/reference to a 32-bit unsigned integer).
 * - Member `+0x18` (`m_dwTargetId`): 32-bit destination field written unconditionally.
 * 
 * Algorithm & Side Effects:
 * Loads the reference pointer from `[esp+0x4]` into EAX, dereferences `[eax]` into EDX, writes EDX to `[ecx+0x18]`, and returns cleaning 4 bytes of stack (`ret 0x4`). Assumes caller passes a valid non-null reference with no null check.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 (/O2 /Oy), passing a 32-bit value by const reference produces the exact 4-instruction sequence `mov eax, [esp+4]; mov edx, [eax]; mov [ecx+0x18], edx; ret 4` with zero stack frame allocation.
 */

class CGameObjectBinding {
public:
    unsigned char m_pad00[0x18];
    unsigned long m_dwTargetId;

    void SetTargetId(const unsigned long& rTargetId);
};

void CGameObjectBinding::SetTargetId(const unsigned long& rTargetId) {
    m_dwTargetId = rTargetId;
}
