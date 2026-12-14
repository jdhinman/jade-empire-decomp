// Function: je_audio_006774e0
// Address:  0x006774e0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:15.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006774e0
/*
 * Notes:
 * Subsystem & Role:
 * `CSoundObject::Play` is a `__thiscall` playback entry point in `Audio_Vorbis_Sound.cpp` that guards audio playback on the global audio subsystem's enabled flag, resolves the default sound buffer/channel handle via virtual dispatch, and delegates to `PlayWithBuffer`.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to a polymorphic `CSoundObject` whose vtable slot `+0x08` is `int32_t ResolveSoundBuffer(int32_t nSlot)`.
 * - `nParamA` (`[esp+0x4]`): first 32-bit playback parameter forwarded to `PlayWithBuffer`.
 * - `nParamB` (`[esp+0x8]`): second 32-bit playback parameter forwarded to `PlayWithBuffer`.
 * - `g_pAudioSubsystem`: global `CAudioSubsystem*` singleton containing `int32_t m_bAudioEnabled` at offset `+0x260`.
 * 
 * Algorithm & Side Effects:
 * The method checks `g_pAudioSubsystem->m_bAudioEnabled`. If zero, it returns `0` immediately without touching the sound object. Otherwise, it invokes virtual method `ResolveSoundBuffer(0)` (vtable offset `+0x08`) and forwards `(nParamA, nParamB, handle)` to `PlayWithBuffer`, returning its 32-bit status result in `EAX`.
 * 
 * Edge Cases & Codegen:
 * Callers must ensure `g_pAudioSubsystem` is non-null prior to calling `Play`. Under MSVC 7.1 `/O2`, right-to-left argument evaluation naturally evaluates `ResolveSoundBuffer(0)` first, pushes its return value in `EAX`, then loads and pushes `nParamB` and `nParamA` before calling `PlayWithBuffer` and returning via `ret 8`.
 */

#include "je_common.h"

class CAudioSubsystem {
public:
    uint8_t m_aHeader[0x260];
    int32_t m_bAudioEnabled;
};

extern CAudioSubsystem* g_pAudioSubsystem;

class CSoundObject {
public:
    virtual ~CSoundObject();
    virtual void Reset();
    virtual int32_t ResolveSoundBuffer(int32_t nSlot);

    int32_t PlayWithBuffer(int32_t nParamA, int32_t nParamB, int32_t nBufferHandle);
    int32_t Play(int32_t nParamA, int32_t nParamB);
};

int32_t CSoundObject::Play(int32_t nParamA, int32_t nParamB) {
    if (!g_pAudioSubsystem->m_bAudioEnabled) {
        return 0;
    }
    return PlayWithBuffer(nParamA, nParamB, ResolveSoundBuffer(0));
}
