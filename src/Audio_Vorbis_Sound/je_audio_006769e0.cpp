// Function: je_audio_006769e0
// Address:  0x006769e0 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:09:09.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006769e0
/*
 * Notes:
 * Handles playback completion callbacks for a `CSoundSource` (`CSoundSourceList::OnSoundFinished`, `.\soundsource.cpp` line 1012 / `0x3f4`), validating the channel ID, decrementing the owning sound group's active voice count, and either stopping a looping sound, detaching and releasing a finished one-shot sound, or handling partial-completion events.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CSoundSourceList`, exposing virtual `GetAt(int)` at vtable `+0x08` and `RemoveAt(int)` at vtable `+0x0c`.
 * - `nChannelId` (`arg0`): audio channel ID that finished; must match `pSource->m_nChannelId` (`+0x08`).
 * - `nEventCode` (`arg1`): `-1` for full completion, otherwise triggers `pSource->OnPartialComplete()` (0x00676320).
 * - `pSource` (`arg2`): pointer to `CSoundSource` (`+0x04` `m_bActive`, `+0x08` `m_nChannelId`, `+0x14` `m_bLooping`, `+0x18` `m_bPlaying`, `+0x1c` `m_nSlotIndex`, `+0x20` `CSoundGroup* m_pGroup` with `m_nActiveCount` at `+0x08`).
 * 
 * Algorithm and edge cases:
 * - Returns `0` if `pSource` is null, inactive, or its `m_nChannelId != nChannelId`.
 * - If `nEventCode == -1`: decrements `pSource->m_pGroup->m_nActiveCount` when non-null and non-zero. If `m_bLooping` is set, clears `m_bPlaying = 0` and returns `1`. Otherwise verifies `pSource == GetAt(pSource->m_nSlotIndex)` (asserting at `.\soundsource.cpp` line 1012 on mismatch), calls `RemoveAt(pSource->m_nSlotIndex)` and `pSource->ReleaseChannel()` (0x00676110), and returns `1`.
 * - If `nEventCode != -1`, calls `pSource->OnPartialComplete()` and returns `1`.
 * 
 * Compiler codegen notes:
 * - Splitting the three guard checks keeps `xor eax, eax` inline, loading `nCount = pSource->m_pGroup->m_nActiveCount` before decrementing prevents `/G7` from hoisting `-1` into `ecx`, and staging `int nSlot = pSource->m_nSlotIndex;` before `GetAt(nSlot)` aligns the `mov eax, ds:<addr>; mov ecx, [eax+8]` scratch register load for `AssertFail`.
 */

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBaseApp {
    unsigned char m_pad00[0x8];
    CExoAssertLogger* m_pLogger;
};

extern CExoBaseApp* g_pExoBaseApp;

struct CSoundGroup {
    unsigned char m_pad00[0x8];
    int m_nActiveCount;
};

struct CSoundSource {
    unsigned char m_pad00[0x4];
    int m_bActive;
    int m_nChannelId;
    unsigned char m_pad0c[0x8];
    int m_bLooping;
    int m_bPlaying;
    int m_nSlotIndex;
    CSoundGroup* m_pGroup;

    void ReleaseChannel();
    void OnPartialComplete();
};

class CSoundSourceList {
public:
    virtual void Destroy();
    virtual void Reset();
    virtual CSoundSource* GetAt(int nSlot);
    virtual void RemoveAt(int nSlot);

    int OnSoundFinished(int nChannelId, int nEventCode, CSoundSource* pSource);
};

int CSoundSourceList::OnSoundFinished(int nChannelId, int nEventCode, CSoundSource* pSource) {
    if (!pSource) {
        return 0;
    }
    if (!pSource->m_bActive) {
        return 0;
    }
    if (pSource->m_nChannelId != nChannelId) {
        return 0;
    }

    if (nEventCode == -1) {
        if (pSource->m_pGroup) {
            int nCount = pSource->m_pGroup->m_nActiveCount;
            if (nCount) {
                pSource->m_pGroup->m_nActiveCount = nCount - 1;
            }
        }

        if (pSource->m_bLooping) {
            pSource->m_bPlaying = 0;
            return 1;
        }

        int nSlot = pSource->m_nSlotIndex;
        if (pSource != GetAt(nSlot)) {
            g_pExoBaseApp->m_pLogger->AssertFail(1012, ".\\soundsource.cpp", 0);
        }
        RemoveAt(pSource->m_nSlotIndex);
        pSource->ReleaseChannel();
        return 1;
    }

    pSource->OnPartialComplete();
    return 1;
}
