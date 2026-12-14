// Function: je_game_004e68c0
// Address:  0x004e68c0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:12.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e68c0
/*
 * Notes:
 * BioWare Aurora Engine resource/attribute modifier `CResourcePool::ConsumePoints(int nAmount)` (21 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Subtracts `nAmount` from the object's current integer pool value (e.g., health/chi/focus counter at `+0x960`) and delegates clamping, side effects, and state notification to `SetCurrentValue(nNewValue, 0)` (`0x004E6650`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CResourcePool*` instance, forwarded unchanged to `SetCurrentValue`.
 *   - `+0x960`: `int m_nCurrentValue` — current pool value.
 * - `nAmount` (`[esp+0x4]`): Amount to subtract from `m_nCurrentValue`.
 * 
 * Algorithm & Side Effects:
 * 1. Reads `m_nCurrentValue` from `[ecx+0x960]` into `eax` and subtracts `nAmount` (`[esp+0x4]`).
 * 2. Pushes `0` and the decremented value onto the stack and calls `SetCurrentValue(m_nCurrentValue - nAmount, 0)` (`0x004E6650`).
 * 3. Returns the callee's result and cleans 4 bytes of stack arguments (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a frameless 6-instruction thunk (`mov eax, [ecx+0x960]; sub eax, [esp+4]; push 0; push eax; call; ret 4`).
 */

class CResourcePool
{
public:
    unsigned char m_pad00[0x960];
    int m_nCurrentValue;
    int SetCurrentValue(int nNewValue, int bClampFlag);
    int ConsumePoints(int nAmount);
};
int CResourcePool::ConsumePoints(int nAmount)
{
    return SetCurrentValue(m_nCurrentValue - nAmount, 0);
}
