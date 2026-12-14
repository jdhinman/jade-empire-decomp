// Function: je_crt_00526c50
// Address:  0x00526c50 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:48:25.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526c50
/*
 * Notes:
 * Role & Subsystem:
 * Bitfield flag-update setter on a UI/runtime control object (`CGuiControlFlags::SetControlFlags`, `Engine_Runtime_CRT.cpp`), called from multiple UI and runtime routines (`0x005254b0`, `0x00525650`, `0x00525700`, `0x0052c550`, `0x0053c520`, `0x0053c610`) to update three contiguous 1-bit state flags in a single read-modify-write.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, three 32-bit integer flag parameters on stack, `ret 0xc`):
 * - `[esp+4]` (`int bEnabled`): low bit written to bit 2 (`0x04`) of `[this+0x1c]`.
 * - `[esp+8]` (`int bVisible`): low bit written to bit 3 (`0x08`) of `[this+0x1c]`.
 * - `[esp+12]` (`int bFocusable`): low bit written to bit 4 (`0x10`) of `[this+0x1c]`.
 * - `this + 0x1c`: 32-bit packed flag word; bits 0–1 and bits 5–31 are preserved intact (`and edx, 0xffffffe3`).
 * 
 * Algorithm & Side Effects:
 * Masks the least significant bit of each argument (`& 1`), packs them from bit 4 down to bit 2 via shift-left (`add eax, eax`) and bitwise OR, clears bits 2–4 (`~0x1c = 0xffffffe3`) in `[ecx+0x1c]`, ORs the packed bits in, and writes back `[ecx+0x1c]`. Non-zero values whose LSB is 0 (e.g., `2`) are truncated to `0` because the parameters are `int` rather than `bool`. No other side effects.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, assigning three adjacent 1-bit `unsigned int` bitfields is coalesced into a single masked read-modify-write using `add eax, eax` for left shifts instead of `shl`.
 */

class CGuiControlFlags {
public:
    unsigned char m_pad00[0x1c];
    unsigned int m_nBaseFlags : 2;
    unsigned int m_bEnabled : 1;
    unsigned int m_bVisible : 1;
    unsigned int m_bFocusable : 1;

    void SetControlFlags(int bEnabled, int bVisible, int bFocusable);
};

void CGuiControlFlags::SetControlFlags(int bEnabled, int bVisible, int bFocusable) {
    m_bEnabled = bEnabled;
    m_bVisible = bVisible;
    m_bFocusable = bFocusable;
}
