// Function: je_crt_00669ce0
// Address:  0x00669ce0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:56:23.741Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669ce0
/*
 * Notes:
 * Pauses global sound playback in the Aurora audio subsystem (`CAudioSystem::PauseAudio`) using nested reference counters, optionally pausing or explicitly unpausing the active music channel. Called by game-state pause and menu handlers (0x0040be70, 0x0047c650, 0x004a3a40).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CAudioSystem`.
 *   - `+0x260`: `int m_bInitialized` (early return if zero).
 *   - `+0x2fc`: `int m_nPauseRefCount` (nested global pause depth).
 *   - `+0x304`: `int m_nMusicPauseRefCount` (nested music pause depth).
 *   - `+0x358`: `CAudioMusicChannel* m_pMusicChannel`, holding `int m_nChannelId` at `+0x0c` (`-1` when unassigned).
 * - `bPauseMusic`: `int` flag (`0` keeps music playing while pausing SFX; non-zero pauses music too).
 * 
 * Algorithm and side effects:
 * - Returns immediately if `m_bInitialized == 0`.
 * - When `m_nPauseRefCount == 0`, calls `PauseAllSoundChannels(1)` (0x00673eb0).
 * - If `bPauseMusic == 0`: when `m_nMusicPauseRefCount == 0` and `m_pMusicChannel` has a valid channel ID (`!= -1`), calls `PauseSoundChannel(nChannelId, 0)` (0x00675c50) so music continues playing; increments `m_nPauseRefCount` and returns.
 * - If `bPauseMusic != 0`: when `m_nMusicPauseRefCount == 0` and `m_pMusicChannel` has a valid channel ID, calls `PauseSoundChannel(nChannelId, 1)`; increments both `m_nMusicPauseRefCount` and `m_nPauseRefCount`.
 * 
 * Compiler codegen notes:
 * - Caching `m_pMusicChannel` in `pMusic` hoists `mov edi, [esi+0x358]` before the `m_nPauseRefCount == 0` check, and returning early on the `!bPauseMusic` path duplicates the `add [esi+0x2fc], 1; pop edi; pop esi; ret 4` tail cleanly with zero local stack frame.
 */

extern void PauseAllSoundChannels(int bPause);
extern void PauseSoundChannel(int nChannelId, int bPause);

struct CAudioMusicChannel {
    unsigned char m_pad00[0xc];
    int m_nChannelId;
};

class CAudioSystem {
public:
    unsigned char m_pad00[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x98];
    int m_nPauseRefCount;
    unsigned char m_pad300[0x4];
    int m_nMusicPauseRefCount;
    unsigned char m_pad308[0x50];
    CAudioMusicChannel* m_pMusicChannel;

    void PauseAudio(int bPauseMusic);
};

void CAudioSystem::PauseAudio(int bPauseMusic) {
    if (!m_bInitialized) {
        return;
    }

    CAudioMusicChannel* pMusic = m_pMusicChannel;
    if (m_nPauseRefCount == 0) {
        PauseAllSoundChannels(1);
    }

    if (!bPauseMusic) {
        if (m_nMusicPauseRefCount == 0 && pMusic && pMusic->m_nChannelId != -1) {
            PauseSoundChannel(pMusic->m_nChannelId, 0);
        }
        ++m_nPauseRefCount;
        return;
    }

    if (m_nMusicPauseRefCount == 0 && pMusic && pMusic->m_nChannelId != -1) {
        PauseSoundChannel(pMusic->m_nChannelId, 1);
    }
    ++m_nMusicPauseRefCount;
    ++m_nPauseRefCount;
}
