// Function: je_audio_00670a80
// Address:  0x00670a80 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:33:03.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00670a80
/*
 * Notes:
 * Selects an available DirectSound buffer index from a sound buffer pool, preferring the first idle buffer and falling back to the buffer with the furthest playback position if all buffers are active.
 * 
 * Subsystem & Role:
 * Part of the DirectSound audio subsystem (`SelectAvailableSoundBuffer` in `.\\SoundAPI.cpp`). Allocates a buffer slot for polyphonic/duplicated sound playback, stealing the oldest playing voice when the pool is saturated.
 * 
 * Parameters & Struct Offsets:
 * - `pPool`: `CSoundBufferPool*` passed in custom register `edi` (internal static helper ABI):
 *   - `+0x00`: `IDirectSoundBuffer** m_ppBuffers`
 *   - `+0x08`: `int m_nBufferCount`
 * - Global `g_nSoundSystemDisabled` (`0x88836c`): returns `0` immediately when equal to `1`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nBestIdx = 0` and returns `0` immediately if `g_nSoundSystemDisabled == 1`.
 * 2. First pass (`i = 0 .. m_nBufferCount - 1`): queries `m_ppBuffers[i]->GetStatus(&dwStatus)` (vtable `+0x24`), logs any non-zero HRESULT via `LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x324)` (`0x67def0`), and returns `i` immediately if `(dwStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING)) == 0` (bitmask `0x5`).
 * 3. Second pass (`i = 0 .. m_nBufferCount - 1`): queries `GetCurrentPosition(&dwPlayPos, NULL)` (vtable `+0x10`) on `m_ppBuffers[nBestIdx]` (note original engine bug indexing by `nBestIdx` rather than `i`), logs errors at line `0x330`, and tracks the highest `dwPlayPos` into `(dwMaxPos, nBestIdx)`.
 * 4. Returns `nBestIdx`.
 * 
 * Edge Cases & Invariants:
 * - Empty pools (`m_nBufferCount <= 0`) skip both loops and return `0`.
 * 
 * Compiler Codegen:
 * Defined as `static __declspec(noinline)` inside `SoundAPI.cpp`, causing MSVC 7.1 `/O2` to synthesize the custom `edi` parameter-passing ABI automatically; declaring `nBestIdx` before the disabled check hoists `push ebp; xor ebp, ebp` to function entry.
 */

extern int g_nSoundSystemDisabled;

extern "C" void LogDirectSoundError(long hr, const char* szFile, int nLine);

struct IDirectSoundBufferStub {
    virtual long __stdcall V00() = 0;
    virtual long __stdcall V04() = 0;
    virtual long __stdcall V08() = 0;
    virtual long __stdcall V0C() = 0;
    virtual long __stdcall GetCurrentPosition(unsigned long* pPlayPosition, unsigned long* pWritePosition) = 0;
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1C() = 0;
    virtual long __stdcall V20() = 0;
    virtual long __stdcall GetStatus(unsigned long* pStatus) = 0;
};

struct CSoundBufferPool {
    IDirectSoundBufferStub** m_ppBuffers;
    int m_nReserved;
    int m_nBufferCount;
};

static __declspec(noinline) int SelectAvailableSoundBuffer(CSoundBufferPool* pPool) {
    int nBestIdx = 0;
    if (g_nSoundSystemDisabled == 1) {
        return 0;
    }

    int i;
    for (i = 0; i < pPool->m_nBufferCount; ++i) {
        unsigned long dwStatus;
        long hr = pPool->m_ppBuffers[i]->GetStatus(&dwStatus);
        if (hr != 0) {
            LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x324);
        }
        if ((dwStatus & 5) == 0) {
            return i;
        }
    }

    unsigned long dwMaxPos;
    for (i = 0; i < pPool->m_nBufferCount; ++i) {
        unsigned long dwPlayPos;
        long hr = pPool->m_ppBuffers[nBestIdx]->GetCurrentPosition(&dwPlayPos, 0);
        if (hr != 0) {
            LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x330);
        }
        if (i == 0) {
            dwMaxPos = dwPlayPos;
            nBestIdx = 0;
        } else if (dwPlayPos > dwMaxPos) {
            dwMaxPos = dwPlayPos;
            nBestIdx = i;
        }
    }

    return nBestIdx;
}

int SoundPoolAcquireBufferIndex(CSoundBufferPool* pPool) {
    return SelectAvailableSoundBuffer(pPool);
}
