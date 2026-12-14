// Function: je_crt_00669dd0
// Address:  0x00669dd0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:15.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669dd0
/*
 * Notes:
 * BioWare Aurora Engine audio subsystem setter `CSoundSystem::EnableMuteFlag()` (20 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Paired with `DisableMuteFlag()` (`0x00669DF0`), sets the audio subsystem's mute/pause state flag at `+0x300` to `1` only when the underlying audio device pointer at `+0x260` is initialized.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CSoundSystem*` instance.
 *   - `+0x260`: `void* m_pAudioDevice` — active audio driver/device handle; null if audio is uninitialized.
 *   - `+0x300`: `int m_bMuted` — boolean flag set to `1`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `m_pAudioDevice != 0` via `cmp DWORD PTR [ecx+0x260], 0`.
 * 2. If non-null, writes `1` to `m_bMuted` (`[ecx+0x300]`). Otherwise performs no write and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a 4-instruction frameless guarded store (`cmp [ecx+0x260], 0; je ret; mov [ecx+0x300], 1; ret`).
 */

class CSoundSystem
{
public:
    unsigned char m_pad00[0x260];
    void* m_pAudioDevice;
    unsigned char m_pad264[0x9C];
    int m_bMuted;
    void EnableMuteFlag();
};
void CSoundSystem::EnableMuteFlag()
{
    if (m_pAudioDevice != 0)
    {
        m_bMuted = 1;
    }
}
