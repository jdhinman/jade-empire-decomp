// Function: je_crt_0058eae0
// Address:  0x0058eae0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:08.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058eae0
/*
 * Notes:
 * BioWare Aurora Engine controller helper `CCharacterController::ResetAndEnable()` (21 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Resets an actor/controller's internal state with default flags `(0, 1)` and then marks the controller's enabled/ready byte flag at offset `+0x16E5` as active (`1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CCharacterController*` instance, preserved in `esi` across the member call.
 *   - `+0x16E5`: `unsigned char m_bEnabled` — boolean state flag set to `1` after reset completes.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `ResetInternal(0, 1)` (`0x0058E950`) with `nMode = 0` and `bForce = 1`.
 * 3. Writes `1` to `m_bEnabled` (`[esi+0x16E5]`), restores `esi`, and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` preserves `this` in `esi` before pushing `1` and `0` in right-to-left `__thiscall` order, matching all 8 instructions (`push esi; push 1; push 0; mov esi, ecx; call; mov byte ptr [esi+0x16e5], 1; pop esi; ret`).
 */

class CCharacterController
{
public:
    unsigned char m_pad00[0x16E5];
    unsigned char m_bEnabled;
    void ResetInternal(int nMode, int bForce);
    void ResetAndEnable();
};
void CCharacterController::ResetAndEnable()
{
    ResetInternal(0, 1);
    m_bEnabled = 1;
}
