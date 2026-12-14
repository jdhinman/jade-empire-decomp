// Function: je_game_004091b0
// Address:  0x004091b0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:45.016Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004091b0
/*
 * Notes:
 * CGameApp::GetInputStateCode (0x004091b0, 19 B) safely forwards a 16-bit state query to the application's input subsystem (`m_pInput` at `+0xac`), returning zero when uninitialized.
 * 
 * Subsystem & Role:
 * Part of the Aurora `CGameApp` input accessor layer. Checks whether `m_pInput` (`this + 0xac`) is non-null and tail-calls `CInputSubSystem::GetDeviceStateCode()` at 0x004351b0, returning `0` as an `unsigned short` if `m_pInput` is null.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CGameApp` instance.
 * - `this + 0xac` (`m_pInput`): nullable pointer to `CInputSubSystem`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pInput` from `[ecx + 0xac]` into `ecx` and tests for null.
 * 2. If non-null, tail-jumps directly to 0x004351b0 (`GetDeviceStateCode`).
 * 3. If null, clears `ax` (`xor ax, ax`) and returns `0`. Pure read-only accessor.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits `xor ax, ax` (16-bit return register) for the `unsigned short` zero return and applies sibling tail-call optimization (`jmp <rel>`) on the non-null path.
 */

class CInputSubSystem {
public:
    unsigned short GetDeviceStateCode();
};

class CGameApp {
public:
    unsigned char m_pad00[0xac];
    CInputSubSystem* m_pInput;

    unsigned short GetInputStateCode();
};

unsigned short CGameApp::GetInputStateCode() {
    if (m_pInput != 0) {
        return m_pInput->GetDeviceStateCode();
    }
    return 0;
}
