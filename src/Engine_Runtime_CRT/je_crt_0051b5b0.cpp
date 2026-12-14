// Function: je_crt_0051b5b0
// Address:  0x0051b5b0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:21.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b5b0
/*
 * Notes:
 * CInputHandler::ClearActiveSlot (10 bytes) is a lightweight __thiscall state-reset helper in the Jade Empire input/UI subsystem that clears the active slot field at object offset +0x14.
 * 
 * Parameters and struct layout:
 * - `this` (`CInputHandler*` in `ecx`):
 *   - `+0x14`: `m_nActiveSlot` (`int`, 4 bytes), cleared unconditionally to `0`.
 * - `nUnused` (`int`, stack parameter at `[esp+0x4]`): ignored callback parameter popped on return via `ret 0x4`.
 * 
 * Algorithm and side effects:
 * - Writes `0` directly to `this->m_nActiveSlot` (`mov DWORD PTR [ecx+0x14], 0x0`) and returns with callee stack cleanup (`ret 0x4`). No other fields or global state are modified.
 * 
 * Edge cases and codegen details:
 * - Standard MSVC 7.1 `/O2` leaf `__thiscall` method with zero stack frame overhead and immediate 32-bit zero store. Typically used as a virtual or event callback matching a single-argument signature where the argument is unused by this concrete class.
 */

struct CInputHandler {
    unsigned char m_pad00[0x14];
    int m_nActiveSlot;

    void ClearActiveSlot(int nUnused);
};

void CInputHandler::ClearActiveSlot(int nUnused) {
    (void)nUnused;
    m_nActiveSlot = 0;
}
