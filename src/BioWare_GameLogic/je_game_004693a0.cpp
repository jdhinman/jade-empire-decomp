// Function: je_game_004693a0
// Address:  0x004693a0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:04:40.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004693a0
/*
 * Notes:
 * CCreatureEffectHost::ConditionalDispatchEffect (0x004693a0, 14 B) in BioWare_GameLogic.cpp guards a tail call to DispatchEffect (0x0059f310) behind a zero-check on the flag at offset +0x68.
 * 
 * Parameters & Layout:
 * - this (ecx): CCreatureEffectHost instance storing int m_bEffectsBlocked at offset +0x68.
 * - nEffectId (int, [esp+0x04]): single 32-bit parameter forwarded on the stack to DispatchEffect (0x0059f310) if not blocked.
 * 
 * Behavior & Invariants:
 * 1. Tests whether this->m_bEffectsBlocked (+0x68) equals 0.
 * 2. If zero, tail-jumps directly to DispatchEffect (0x0059f310), which cleans the 4-byte stack argument.
 * 3. If non-zero, returns immediately via ret 0x4 without side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 optimizes the tail call into a conditional skip over jmp 0x59f310 (cmp dword ptr [ecx+0x68], 0; jne; jmp; ret 4), matching all 4 instructions in 14 bytes.
 */

struct CCreatureEffectHost {
    unsigned char m_pad00[0x68];
    int m_bEffectsBlocked;

    void DispatchEffect(int nEffectId);
    void ConditionalDispatchEffect(int nEffectId);
};

void CCreatureEffectHost::ConditionalDispatchEffect(int nEffectId) {
    if (m_bEffectsBlocked == 0) {
        DispatchEffect(nEffectId);
    }
}
