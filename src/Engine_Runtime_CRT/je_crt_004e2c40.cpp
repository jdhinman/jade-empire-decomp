// Function: je_crt_004e2c40
// Address:  0x004e2c40 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:29:39.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2c40
/*
 * Notes:
 * Subsystem: Audio Channel / Sound Group Query (`CSoundGroup`, `CSoundChannel`, `CAudioSystem`).
 * 
 * Role: `CSoundGroup::HasPlayingSound(int nSoundID, int nVariantID)` (`__thiscall`, 2 stack parameters) checks whether any active, slot-aligned sound channel in the sound group matches the requested sound ID and variant ID.
 * 
 * Parameters & Key Struct Offsets:
 * - `g_pAudioSystem` (`0x76c92c`): Global audio manager; `m_bEnabled` at `+0x260` causes an immediate `0` return when audio is disabled.
 * - `this` (`ecx`, preserved in `edi`): `CSoundGroup` instance.
 *   - `+0x38`: `CExoArrayList<CSoundChannel*> m_aChannels` (`m_nNum` at `+0x38`, `m_nAllocated` at `+0x3c`, `m_pElements` at `+0x40`).
 * - `CSoundChannel`:
 *   - `+0x1c`: `unsigned int m_nChannelIndex` — expected slot index checked against loop index `i`.
 * - `nSoundID` (`[esp+0x14]`, cached in `ebp`) and `nVariantID` (`[esp+0x18]`, cached in `ebx`): Sound and variant identifiers forwarded to `MatchChannelSound` (`0x6769e0`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `g_pAudioSystem->m_bEnabled == 0`.
 * 2. Loops `unsigned int i = 0` while `i < (unsigned int)m_aChannels.m_nNum`:
 *    - Indexes `m_aChannels[i]` via `CExoArrayList::operator[](int)` (retaining the signed `i < 0 || i >= m_nNum` bounds assertion at `exobase.h` line `0x72b`).
 *    - Verifies `pChannel != NULL && pChannel->m_nChannelIndex == i`.
 *    - Calls `MatchChannelSound(nSoundID, nVariantID, pChannel)` (`0x6769e0`); returns `1` immediately if non-zero.
 * 3. Returns `0` if no channel matches.
 * 
 * Compiler Codegen Notes:
 * Using an `unsigned int` loop counter against `(unsigned int)m_aChannels.m_nNum` produces unsigned loop branches (`jbe`/`jb`) while `CExoArrayList::operator[](int)` keeps signed bounds tests (`jl`/`jl`), matching both branch types, parameter register coloring (`ebx`/`ebp`), and the 7-byte loop-alignment `lea esp, [esp+0x0]`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAudioSystem {
    unsigned char m_pad00[0x260];
    int m_bEnabled;
};

extern CAudioSystem* g_pAudioSystem;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSoundChannel {
    unsigned char m_pad00[0x1c];
    unsigned int m_nChannelIndex;
};

class CSoundGroup {
public:
    unsigned char m_pad00[0x38];
    CExoArrayList<CSoundChannel*> m_aChannels;

    int MatchChannelSound(int nSoundID, int nVariantID, CSoundChannel* pChannel);
    int HasPlayingSound(int nSoundID, int nVariantID);
};

int CSoundGroup::HasPlayingSound(int nSoundID, int nVariantID) {
    if (!g_pAudioSystem->m_bEnabled) {
        return 0;
    }

    for (unsigned int i = 0; i < (unsigned int)m_aChannels.m_nNum; ++i) {
        CSoundChannel* pChannel = m_aChannels[i];
        if (pChannel && pChannel->m_nChannelIndex == i) {
            if (MatchChannelSound(nSoundID, nVariantID, pChannel)) {
                return 1;
            }
        }
    }

    return 0;
}
