// Function: je_crt_00589bf0
// Address:  0x00589bf0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:22.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589bf0
/*
 * Notes:
 * CAurEngineState::MarkDirty (10 bytes) is a __thiscall event handler in the Aurora engine UI/renderer layer that sets bit 1 (`0x2`) in the object's state-flag bitfield at offset `+0x146c`.
 * 
 * Parameters and struct layout:
 * - `this` (`CAurEngineState*` in `ecx`):
 *   - `+0x146c`: `m_dwStateFlags` (`unsigned int`), bitmask tracking pending refresh/dirty states.
 * - `nParamA`, `nParamB` (`int`, 8 bytes on stack): unused notification arguments cleaned up by `ret 0x8`.
 * 
 * Algorithm and side effects:
 * - Performs an in-place bitwise OR (`or DWORD PTR [ecx+0x146c], 0x2`) to mark the dirty bit without disturbing other flags in `m_dwStateFlags`, then returns via `ret 0x8`.
 * 
 * Edge cases and codegen details:
 * - Leaf `__thiscall` function compiled by MSVC 7.1 `/O2` into a single read-modify-write `or` instruction with an 8-bit sign-extended immediate (`0x2`) and `ret 0x8` epilogue, matching a two-parameter callback interface.
 */

struct CAurEngineState {
    unsigned char m_pad00[0x146c];
    unsigned int m_dwStateFlags;

    void MarkDirty(int nParamA, int nParamB);
};

void CAurEngineState::MarkDirty(int nParamA, int nParamB) {
    (void)nParamA;
    (void)nParamB;
    m_dwStateFlags |= 2;
}
