// Function: je_game_004c6780
// Address:  0x004c6780 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:08.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6780
/*
 * Notes:
 * CServerObjectState::HasActiveResource() const (VA 0x004c6780, BioWare_GameLogic.cpp) is a 12-byte __thiscall predicate method that tests whether the 32-bit field at offset 0x37c is non-zero.
 * 
 * Role & Subsystem:
 * Located in the core BioWare Aurora game-logic translation unit (BioWare_GameLogic.cpp), this accessor provides a lightweight boolean-as-int (BOOL) query over an object state structure without modifying object state or invoking external helpers.
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer passed in ECX, pointing to a game-logic object of at least 0x380 bytes.
 * - Field at offset +0x37c (`m_pActiveResource` / 32-bit pointer or handle): compared against 0.
 * 
 * Algorithm & Side Effects:
 * Pure const read with no side effects, no memory writes, and no branches. Evaluates `m_pActiveResource != 0` and returns 1 if non-null/non-zero or 0 otherwise.
 * 
 * Compiler Codegen:
 * Because the return type is 32-bit `int` (BioWare BOOL idiom) rather than 8-bit `bool`, MSVC 7.1 (/O2) clears EAX up front (`xor eax, eax`), compares `[ecx+0x37c]` against EAX (saving immediate encoding bytes), sets AL via `setne al`, and returns cleanly with zero stack frame (`ret`).
 */

class CServerObjectState {
public:
    unsigned char m_pad000[0x37c];
    void* m_pActiveResource;

    int HasActiveResource() const;
};

int CServerObjectState::HasActiveResource() const {
    return m_pActiveResource != 0;
}
