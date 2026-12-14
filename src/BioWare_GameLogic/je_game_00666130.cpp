// Function: je_game_00666130
// Address:  0x00666130 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:31:54.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666130
/*
 * Notes:
 * CInputAxisHelper::QuantizeAxisDirection (BioWare_GameLogic.cpp, VA 0x00666130, 32 bytes) quantizes a signed 32-bit analog input axis value into a discrete direction (-1, 0, or +1) using a symmetric deadzone of +/-20480 (+/-0x5000).
 * 
 * Role & Subsystem:
 * Belongs to the BioWare game-logic / input handling subsystem (`BioWare_GameLogic.cpp`). Converts a raw signed 16-bit-range controller thumbstick or analog axis reading (typically in [-32768, 32767]) into a tri-state directional step (-1 for negative deflection, 0 inside the deadzone [-20480, 20480], and +1 for positive deflection).
 * 
 * Parameters & Return Value:
 * - `this` (ECX, unused): pointer to the owning input helper/controller object.
 * - `nAxisValue` (`[esp+0x4]`, 4 bytes, callee-cleaned via `ret 0x4`): signed integer axis reading.
 * - Returns `int` in EAX: `-1` if `nAxisValue < -20480` (`0xffffb000`), `+1` if `nAxisValue > 20480` (`0x5000`), and `0` otherwise.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nAxisValue` from `[esp+0x4]` into EAX and compares against `-0x5000` (`0xffffb000`).
 * 2. If strictly less (`jl` fallthrough), sets EAX to `-1` via `or eax, -1` and returns immediately (`ret 0x4`).
 * 3. Otherwise clears ECX (`xor ecx, ecx`), compares EAX against `+0x5000`, sets CL via `setg cl`, moves ECX into EAX, and returns (`ret 0x4`). Pure stateless computation with no side effects.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Emits the compact `or eax, 0xffffffff` idiom for returning `-1` and branchless `xor ecx, ecx; cmp eax, 0x5000; setg cl; mov eax, ecx` for the upper threshold test.
 */

class CInputAxisHelper {
public:
    int QuantizeAxisDirection(int nAxisValue);
};

int CInputAxisHelper::QuantizeAxisDirection(int nAxisValue) {
    if (nAxisValue < -0x5000) {
        return -1;
    }
    return (nAxisValue > 0x5000) ? 1 : 0;
}
