// Function: je_audio_006778e0
// Address:  0x006778e0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:46.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006778e0
/*
 * Notes:
 * BioWare Aurora Engine audio stream helper `CAudioStreamChannel::SetPaused(int bPaused)` (22 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Inverts a boolean pause/mute flag (`bPaused == 0`) and forwards the channel's internal stream handle (`+0x20`) along with the inverted boolean to `SetStreamActive(void*, int)` (`0x00677740`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CAudioStreamChannel*` instance, forwarded unchanged to `SetStreamActive`.
 *   - `+0x20`: `void* m_hStreamHandle` — underlying audio stream/channel handle.
 * - `bPaused` (`[esp+0x4]`): Non-zero to pause (passes `0`), zero to resume/activate (passes `1`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_hStreamHandle` from `[ecx+0x20]` into `edx`.
 * 2. Evaluates `bPaused == 0` into `eax` via `xor eax, eax; cmp [esp+4], eax; sete al`.
 * 3. Pushes `eax` and `edx`, calls `SetStreamActive` (`0x00677740`), and returns (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits the exact 8-instruction branchless `sete al` sequence without creating a stack frame.
 */

class CAudioStreamChannel
{
public:
    unsigned char m_pad00[0x20];
    void* m_hStreamHandle;
    int SetStreamActive(void* hHandle, int bActive);
    int SetPaused(int bPaused);
};
int CAudioStreamChannel::SetPaused(int bPaused)
{
    return SetStreamActive(m_hStreamHandle, bPaused == 0);
}
