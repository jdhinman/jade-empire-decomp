// Function: je_audio_00677920
// Address:  0x00677920 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:47.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677920
/*
 * Notes:
 * BioWare Aurora Engine audio memory cleanup helper `CAudioBufferOwner::ReleaseBuffer()` (22 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Frees the heap-allocated audio buffer pointer stored at offset `+0x00` using CRT `free` (`0x006B2306`) and zeroes the member pointer to prevent dangling references.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CAudioBufferOwner*` instance, saved in `esi` across the CRT call.
 *   - `+0x00`: `void* m_pBuffer` — heap buffer released via `free()` and cleared to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi`, copies `this` into `esi`, and loads `m_pBuffer` into `eax`.
 * 2. Calls CRT `free(m_pBuffer)` (`0x006B2306`) and cleans the 4-byte `__cdecl` argument (`add esp, 4`).
 * 3. Clears `m_pBuffer = 0`, restores `esi`, and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits an exact 9-instruction sequence preserving `this` in `esi` around the `free` call.
 */

#include <stdlib.h>
class CAudioBufferOwner
{
public:
    void* m_pBuffer;
    void ReleaseBuffer();
};
void CAudioBufferOwner::ReleaseBuffer()
{
    free(m_pBuffer);
    m_pBuffer = 0;
}
