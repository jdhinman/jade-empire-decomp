// Function: je_crt_00669df0
// Address:  0x00669df0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:16.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669df0
/*
 * Notes:
 * BioWare Aurora Engine audio subsystem setter `CSoundSystem::DisableMuteFlag()` (20 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Paired with `EnableMuteFlag()` (`0x00669DD0`), clears the audio subsystem's mute/pause state flag at `+0x300` to `0` only when the underlying audio device pointer at `+0x260` is initialized.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CSoundSystem*` instance.
 *   - `+0x260`: `void* m_pAudioDevice` — active audio driver/device handle; null if audio is uninitialized.
 *   - `+0x300`: `int m_bMuted` — boolean flag cleared to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `m_pAudioDevice != 0` via `cmp DWORD PTR [ecx+0x260], 0`.
 * 2. If non-null, writes `0` to `m_bMuted` (`[ecx+0x300]`). Otherwise performs no write and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a 4-instruction frameless guarded store (`cmp [ecx+0x260], 0; je ret; mov [ecx+0x300], 0; ret`).
 */

class CSoundSystem
{
public:
    unsigned char m_pad00[0x260];
    void* m_pAudioDevice;
    unsigned char m_pad264[0x9C];
    int m_bMuted;
    void DisableMuteFlag();
};
void CSoundSystem::DisableMuteFlag()
{
    if (m_pAudioDevice != 0)
    {
        m_bMuted = 0;
    }
}
