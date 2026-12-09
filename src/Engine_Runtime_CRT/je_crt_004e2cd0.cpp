// Function: je_crt_004e2cd0
// Address:  0x004e2cd0 (602 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:22:03.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2cd0
/*
 * Notes:
 * CSoundEmitter::PlaySoundByName resolves a named audio clip in the emitter's sound set, selects and resets the primary or secondary channel subject to priority gating, configures emitter gain and 3D playback mode, and launches playback through the audio system (602 bytes, __thiscall with `this` in ECX, 3 stack parameters cleaned via `ret 0xc`).
 * 
 * Key Subsystem & Parameters:
 * - `pSoundName` (`[esp+0x24]`): `CAudioString*` (`CExoString`) clip name searched case-insensitively via `_stricmp` against `(*m_ppSoundSet)->m_pData->m_aEntries` (`+0x38`).
 * - `bSecondaryChannel` (`[esp+0x28]`): non-zero selects `m_secondaryChannel` (`+0xfc`), requiring bit 31 (`0x80000000`) of `m_nEmitterFlags` (`+0x15c`, tested at byte `+0x15f`) to be set.
 * - `nPriority` (`[esp+0x2c]`): when playing on `m_primaryChannel` (`+0x44`), aborts if `m_primaryChannel.m_bIsPlaying` (`+0x5c`) is non-zero and `m_nCurrentPriority` (`+0x158`) exceeds `nPriority`; otherwise updates `m_nCurrentPriority`.
 * - Preconditions: returns early if `g_pAudioSystem->m_bAudioEnabled` (`+0x260`) is 0, `pSoundName->GetLength() == 0`, `m_ppSoundSet` (`+0x34`) or `*m_ppSoundSet` is NULL, `!(*m_ppSoundSet)->IsReady()`, the clip name is not found, or `ValidateEntry(nFoundIndex, -1)` fails.
 * - Channel setup & playback: refreshes audio (`UpdateAudioSystem`), stops/resets the primary channel (and secondary if selected), refreshes audio again, populates `m_pSoundSet`/`m_nEntryIndex`/`m_nLoopCount = -1`, checks `PrepareEmitter()`, sets `m_pOwner = this`, computes gain via `ComputeGain(&nGainFlag)` and forwards to virtual slot `0x00` (`SetEmitterGain`), and binds via `BindChannel`.
 * - 3D source resolution: initializes `bUse3D = g_pAudioSystem->m_bEnable3DAudio` (`+0x2d4`), clearing it if `m_pParent` (`+0x30`) reports 2D via virtual slot `0x28`. Dereferences `*m_ppSoundSource` (`+0x08`); if NULL, falls back to `this` and logs `"S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n"` with `(m_vPosition.x, m_vPosition.z, m_vPosition.y)`. Starts playback via `StartPlayback`, recording `m_pVoiceHandle`, notifying virtual slot `0x04` (`OnChannelStarted`), and setting `m_bIsPlaying = 1` on success (or resetting the channel on failure if a handle was returned).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) allocates a 24-byte stack frame (`nOutStatus`, `nGainFlag`, `pVoiceHandle`, and `Vector3 vPos`), shrink-wraps `push edi` and `push ebp`, keeps `pSource` in `ebp` across `AudioDebugPrintf` (forcing `bUse3D` into the dead `pSoundName` slot `[esp+0x2c]` while CSE-ing `0` in `ebp`), and tail-merges all three `pChannel->Reset(); return;` error exits.
 */

#include "je_common.h"
#include <string.h>

extern "C" void AudioDebugPrintf(const char* szFormat, ...);

struct CAudioString {
    char* m_sString;
    uint32_t m_nBufferLength;

    int32_t GetLength();
    const char* CStr();
};

struct CAudioSystem {
    uint8_t m_pad000[0x260];
    int32_t m_bAudioEnabled;         // 0x260
    uint8_t m_pad264[0x70];
    int32_t m_bEnable3DAudio;        // 0x2d4

    void UpdateAudioSystem();
};

extern CAudioSystem* g_pAudioSystem;

struct CSoundClipInfo {
    uint8_t m_pad00[0x28];
    CAudioString m_sClipName;        // 0x28
};

struct CSoundSetEntry {
    CSoundClipInfo* m_pClipInfo;     // 0x00
};

struct CSoundEntryArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    CSoundSetEntry** m_pElements;

    CSoundSetEntry*& operator[](int32_t nIndex);
};

struct CSoundSetData {
    uint8_t m_pad00[0x38];
    CSoundEntryArray m_aEntries;     // 0x38
};

struct CSoundEmitter;

struct CSoundSet {
    uint8_t m_pad00[0x8];
    CSoundSetData* m_pData;          // 0x08

    int32_t IsReady();
    int32_t ValidateEntry(int32_t nEntryIndex, int32_t nSubIndex);
    int32_t StartPlayback(CSoundEmitter* pSource, int32_t nEntryIndex, void** ppVoiceHandle, int32_t nFlags, int32_t bUse3D, int32_t* pOutStatus);
};

struct CSoundChannel {
    CSoundEmitter* m_pOwner;         // 0x00
    CSoundSet* m_pSoundSet;          // 0x04
    void* m_pVoiceHandle;            // 0x08
    int32_t m_nEntryIndex;           // 0x0c
    uint8_t m_pad10[0x8];
    int32_t m_bIsPlaying;            // 0x18
    uint8_t m_pad1c[0xc];
    int32_t m_nLoopCount;            // 0x28
    uint8_t m_pad2c[0x30];           // total size 0x5c

    void Stop(int32_t bFade);
    void Reset();
    float ComputeGain(int32_t* pOutFlag);
};

struct CSoundParentObject {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual int32_t IsListenerOr2D(); // 0x28 (slot 10)
};

struct CSoundEmitter {
    virtual void SetEmitterGain(float fGain);          // 0x00 (slot 0)
    virtual void OnChannelStarted(CSoundChannel* pCh); // 0x04 (slot 1)

    uint8_t m_pad004[0x4];
    CSoundEmitter** m_ppSoundSource;  // 0x008
    uint8_t m_pad00c[0x8];
    Vector3 m_vPosition;              // 0x014
    uint8_t m_pad020[0x10];
    CSoundParentObject* m_pParent;    // 0x030
    CSoundSet** m_ppSoundSet;         // 0x034
    uint8_t m_pad038[0xc];
    CSoundChannel m_primaryChannel;   // 0x044 (0x5c bytes -> 0x0a0)
    uint8_t m_pad0a0[0x5c];           // 0x0a0..0x0fb
    CSoundChannel m_secondaryChannel; // 0x0fc (0x5c bytes -> 0x158)
    int32_t m_nCurrentPriority;       // 0x158
    uint32_t m_nEmitterFlags;         // 0x15c (high byte at 0x15f)

    int32_t PrepareEmitter();
    int32_t BindChannel(CSoundChannel* pChannel);

    void PlaySoundByName(CAudioString* pSoundName, int32_t bSecondaryChannel, int32_t nPriority);
};

void CSoundEmitter::PlaySoundByName(CAudioString* pSoundName, int32_t bSecondaryChannel, int32_t nPriority) {
    int32_t nOutStatus = 0;

    if (g_pAudioSystem->m_bAudioEnabled == 0) {
        return;
    }

    if (bSecondaryChannel != 0 && (m_nEmitterFlags & 0x80000000) == 0) {
        return;
    }

    if (pSoundName->GetLength() == 0) {
        return;
    }

    if (m_ppSoundSet == NULL || *m_ppSoundSet == NULL || !(*m_ppSoundSet)->IsReady()) {
        return;
    }

    CSoundEntryArray& aEntries = (*m_ppSoundSet)->m_pData->m_aEntries;
    int32_t nFoundIndex = -1;
    for (int32_t i = 0; i < aEntries.m_nCount; i++) {
        CSoundSetEntry* pEntry = aEntries[i];
        if (_stricmp(pEntry->m_pClipInfo->m_sClipName.CStr(), pSoundName->CStr()) == 0) {
            nFoundIndex = i;
            break;
        }
    }

    if (nFoundIndex == -1) {
        return;
    }

    if (!(*m_ppSoundSet)->ValidateEntry(nFoundIndex, -1)) {
        return;
    }

    g_pAudioSystem->UpdateAudioSystem();

    m_primaryChannel.Stop(1);
    m_primaryChannel.Reset();
    CSoundChannel* pChannel = &m_primaryChannel;
    if (bSecondaryChannel != 0) {
        pChannel = &m_secondaryChannel;
        pChannel->Stop(1);
        pChannel->Reset();
    } else {
        if (m_primaryChannel.m_bIsPlaying != 0 && m_nCurrentPriority > nPriority) {
            return;
        }
        m_nCurrentPriority = nPriority;
    }

    g_pAudioSystem->UpdateAudioSystem();

    pChannel->m_pSoundSet = *m_ppSoundSet;
    pChannel->m_nEntryIndex = nFoundIndex;
    pChannel->m_nLoopCount = -1;

    if (!PrepareEmitter()) {
        pChannel->Reset();
        return;
    }

    pChannel->m_pOwner = this;
    int32_t nGainFlag = 1;
    SetEmitterGain(pChannel->ComputeGain(&nGainFlag));

    if (!BindChannel(pChannel)) {
        pChannel->Reset();
        return;
    }

    int32_t bUse3D = g_pAudioSystem->m_bEnable3DAudio;
    if (bUse3D != 0 && m_pParent->IsListenerOr2D()) {
        bUse3D = 0;
    }

    void* pVoiceHandle = NULL;
    CSoundEmitter* pSource = *m_ppSoundSource;
    if (pSource == NULL) {
        pSource = this;
        Vector3 vPos = m_vPosition;
        AudioDebugPrintf("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPos.x, vPos.z, vPos.y);
    }

    CSoundSet* pSoundSet = pChannel->m_pSoundSet;
    if (!pSoundSet->StartPlayback(pSource, nFoundIndex, &pVoiceHandle, 0, bUse3D, &nOutStatus)) {
        if (pVoiceHandle != NULL) {
            pChannel->Reset();
        }
        return;
    }

    pChannel->m_pVoiceHandle = pVoiceHandle;
    OnChannelStarted(pChannel);
    pChannel->m_bIsPlaying = 1;
}
