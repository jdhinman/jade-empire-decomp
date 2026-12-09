// Function: je_audio_00676f70
// Address:  0x00676f70 (847 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:33:39.381Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676f70
/*
 * Notes:
 * CSoundSource::PlayCue (VA 0x00676f70, 847 bytes, Audio_Vorbis_Sound.cpp) starts playback of a named audio cue on a 3D sound source, handling distance culling, sound bank activation, variation loop detection, voice reservation, optional volume parameter override, virtualization, and low-level voice creation.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CSoundSource*` with virtual table (+0x00: `OnSetMaxDistance`, +0x04: `OnCuePlay`, +0x24: `HasOwner`), `m_pSourceHolder` (+0x08), `m_vPosition` (+0x14, 12-byte `SoundVec3`), and `m_pOwner` (+0x30, vtable +0x28: `IgnoresPause`).
 * - `pCueInst` (`CSoundCueInstance*`, stack +0x04): playback handle with `m_pSource` (+0x00), `m_pBank` (+0x04), `m_pVoice` (+0x08), `m_nCueIndex` (+0x0c), `m_bLooping` (+0x10), `m_bVirtualized` (+0x14), `m_bPlaying` (+0x18), and `m_nVariation` (+0x28).
 * - `pCueName` (`const CSoundString*`, stack +0x08), `nVariation` (`int`, +0x0c), `fVolume` (`float`, +0x10; `-1.0f` means default), `bOnlyIfLooping` (`int`, +0x14).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `g_pSoundSystem->m_bInitialized`, non-null idle `pCueInst` (`m_pVoice == NULL`), non-empty `pCueName`, and looks up `CSoundCueDef*` via `FindCueDef`.
 * 2. If `m_fMaxDistance != 0.0f` and `!m_bLooping`, culls the cue (returning 0) when `Vector3Length(GetListenerPosition() - m_vPosition) >= m_fMaxDistance`.
 * 3. Resets `pCueInst`, resolves and activates the `CSoundBank` (logging failure), and validates `nVariation`. Checks the selected variation's `CSoundWaveDef::m_nLoopCount == 0xffff` (clamping `-1` or out-of-range indices to 0) to mark `m_bLooping = 1`, syncs `pCueDef->m_bLooping`, and updates sound banks.
 * 4. Aborts with `Reset()` if `bOnlyIfLooping` is set for a non-looping cue. Assigns bank, cue index, and variation, reserves a voice (logging `FAILED NO VOICES` on failure), computes max distance (`ComputeMaxDistance` + `OnSetMaxDistance`), and applies `"Volume"` via `SetCueVariable` when `fVolume != -1.0f`.
 * 5. Calls `PrepareCue`; on failure, resets non-looping cues or marks looping cues virtualized (`m_bVirtualized = 1`).
 * 6. For non-virtualized cues, computes pause state (overridden when owner ignores pause), resolves `pSoundSource` from `m_pSourceHolder` (falling back to `this` with a `S3D: NULL SOURCE` diagnostic log printing `x, z, y`), invokes `PlayCueWave`, binds `pVoice`, and configures voice parameters (`0` and `-1`).
 * 7. Calls `OnCuePlay(pCueInst)`, marks `m_bPlaying = 1` if non-virtualized, and returns `nResult`.
 * 
 * Compiler Codegen Notes:
 * Declaring `SoundVec3` with a constructor enables MSVC 7.1 return-value copy elision for `operator-`, keeping the frame at `0x24`. Implicitly passing `"Volume"` to a by-value `CSoundString` parameter with a declared destructor emits the exact in-place stack construction plus `mov [esp+0x54], esp`, and inline getters/setters match the exact scratch register allocation across all 280 instructions.
 */

#include "je_common.h"

struct SoundVec3 {
    float x, y, z;
    SoundVec3() {}
    SoundVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};
SoundVec3 operator-(const SoundVec3& a, const SoundVec3& b);
float Vector3Length(const SoundVec3& v);


struct CSoundString {
    const char* m_pszData;
    int m_nLength;
    int m_nCapacity;

    CSoundString(const char* pszText);
    ~CSoundString();
    int GetLength() const;
    const char* CStr() const;
};

struct CSoundWaveDef {
    uint8_t m_pad00[0x144];
    uint32_t m_nLoopCount;
};

struct CSoundVariation {
    uint8_t m_pad00[0x24];
    CSoundWaveDef* m_pWaveDef;
    uint8_t m_pad28[0x8];
};

struct CSoundCueDef {
    uint8_t m_pad00[0x4];
    uint32_t m_nCueIndex;
    uint32_t m_nBankId;
    uint8_t m_pad0c[0x8];
    int m_nNumVariations;
    CSoundVariation* m_pVariations;
    uint8_t m_pad1c[0x18];
    float m_fMaxDistance;
    int m_bLooping;
    uint32_t GetCueIndex() const { return m_nCueIndex; }
    void SetLooping(int v) { m_bLooping = v; }
    void SetMaxDistance(float f) { m_fMaxDistance = f; }
};

struct CSoundVoice {
    uint8_t m_pad00[0xc];
    uint32_t m_nHandle;
};

class CSoundSource;
struct CSoundBank {
    int Activate();
    int ValidateVariation(uint32_t nCueIndex, int nVariation);
    int PlayCueWave(CSoundSource* pSoundSource, uint32_t nCueIndex, CSoundVoice** ppOutVoice, int nFlags, int bPaused, int* pnOutResult);
};

class CSoundSource;

struct CSoundCueInstance {
    CSoundSource* m_pSource;
    CSoundBank* m_pBank;
    CSoundVoice* m_pVoice;
    uint32_t m_nCueIndex;
    int m_bLooping;
    int m_bVirtualized;
    int m_bPlaying;
    uint8_t m_pad1c[0xc];
    int m_nVariation;

    int GetLooping() const { return m_bLooping; }
    void SetLooping(int v) { m_bLooping = v; }
    void SetBank(CSoundBank* p) { m_pBank = p; }
    void SetVariation(int n) { m_nVariation = n; }
    void SetCueIndex(uint32_t n) { m_nCueIndex = n; }
    void SetSource(CSoundSource* p) { m_pSource = p; }
    CSoundBank* GetBank() const { return m_pBank; }
    CSoundSource* GetSource() const { return m_pSource; }
    void Reset();
    float ComputeMaxDistance(int* pbOutValid);
};

struct CSoundOwner {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual int IgnoresPause() = 0;
};

struct CSoundSourceHolder {
    CSoundSource* m_pSoundSource;
};

class CSoundSystem {
public:
    uint8_t m_pad00[0x260];
    int m_bInitialized;
    uint8_t m_pad264[0x70];
    int m_bPaused;
    int IsPaused() const { return m_bPaused; }

    CSoundCueDef* FindCueDef(const CSoundString* pCueName);
    SoundVec3 GetListenerPosition();
    CSoundBank* GetSoundBank(uint32_t nBankId);
    void UpdateBanks();
    void SetCueVariable(CSoundCueInstance* pCueInst, CSoundString sName, float fValue, int nFlags);
};

extern CSoundSystem* g_pSoundSystem;

extern "C" {
    void SoundDebugLog(const char* pszFmt, ...);
    void ConfigureSoundVoice(uint32_t nHandle, int nMode, CSoundVoice* pVoice, CSoundBank* pBank);
}

class CSoundSource {
public:
    virtual void OnSetMaxDistance(float fMaxDist) = 0;
    virtual void OnCuePlay(CSoundCueInstance* pCueInst) = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual int HasOwner() = 0;

    uint8_t m_pad04[0x4];
    CSoundSourceHolder* m_pSourceHolder;
    uint8_t m_pad0c[0x8];
    SoundVec3 m_vPosition;
    uint8_t m_pad20[0x10];
    CSoundOwner* m_pOwner;

    CSoundSource* GetActiveSource() const { return m_pSourceHolder->m_pSoundSource; }
    SoundVec3 GetPosition() const { return m_vPosition; }
    int ReserveVoice();
    int PrepareCue(CSoundCueInstance* pCueInst);
    int PlayCue(CSoundCueInstance* pCueInst, const CSoundString* pCueName, int nVariation, float fVolume, int bOnlyIfLooping);
};

int CSoundSource::PlayCue(CSoundCueInstance* pCueInst, const CSoundString* pCueName, int nVariation, float fVolume, int bOnlyIfLooping) {
    int nResult = 0;

    if (!g_pSoundSystem->m_bInitialized) {
        return 0;
    }

    if (!pCueInst) return 0;
    if (pCueInst->m_pVoice) return 0;

    if (!pCueName->GetLength()) {
        return nResult;
    }

    CSoundCueDef* pCueDef = g_pSoundSystem->FindCueDef(pCueName);
    if (!pCueDef) {
        return nResult;
    }

    if (pCueDef->m_fMaxDistance != 0.0f && !pCueDef->m_bLooping) {
        if (Vector3Length(g_pSoundSystem->GetListenerPosition() - m_vPosition) >= pCueDef->m_fMaxDistance) {
            return 0;
        }
    }

    pCueInst->Reset();

    CSoundBank* pBank = g_pSoundSystem->GetSoundBank(pCueDef->m_nBankId);
    if (!pBank) {
        return nResult;
    }

    if (!pBank->Activate()) {
        SoundDebugLog("SND: CSS::PlayCue(%s) - FAILED Cannot Activate SoundBank\n", pCueName->CStr());
        return nResult;
    }

    if (!pBank->ValidateVariation(pCueDef->m_nCueIndex, nVariation)) {
        return nResult;
    }

    if (pCueDef->m_nNumVariations > 0) {
        int nIdx = nVariation;
        if (nIdx == -1) {
            nIdx = 0;
        }
        if ((uint32_t)nIdx >= (uint32_t)pCueDef->m_nNumVariations) {
            nIdx = 0;
        }
        if (pCueDef->m_pVariations[nIdx].m_pWaveDef->m_nLoopCount == 0xffff) {
            pCueInst->SetLooping(1);
        }
    }

    pCueDef->m_bLooping = pCueInst->GetLooping();

    g_pSoundSystem->UpdateBanks();

    if (bOnlyIfLooping && !pCueInst->m_bLooping) {
        pCueInst->Reset();
        return nResult;
    }

    pCueInst->SetBank(pBank);
    pCueInst->SetCueIndex(pCueDef->GetCueIndex());
    pCueInst->SetVariation(nVariation);

    if (!ReserveVoice()) {
        SoundDebugLog("SND: CSS::PlayCue(%s) - FAILED NO VOICES\n", pCueName->CStr());
        pCueInst->Reset();
        return nResult;
    }

    pCueInst->SetSource(this);
    int bValid = 1;
    float fMaxDist = pCueInst->ComputeMaxDistance(&bValid);
    pCueDef->SetMaxDistance(fMaxDist);
    OnSetMaxDistance(fMaxDist);

    if (fVolume != -1.0f) {
        g_pSoundSystem->SetCueVariable(pCueInst, "Volume", fVolume, 0);
    }

    if (!PrepareCue(pCueInst)) {
        if (!pCueInst->m_bLooping) {
            pCueInst->Reset();
            return nResult;
        }
        pCueInst->m_bVirtualized = 1;
    }

    if (!pCueInst->m_bVirtualized) {
        CSoundVoice* pVoice = 0;
        int bPaused = g_pSoundSystem->IsPaused();
        if (bPaused && HasOwner() && m_pOwner->IgnoresPause()) {
            bPaused = 0;
        }

        CSoundSource* pSoundSource = pCueInst->GetSource()->GetActiveSource();
        if (!pSoundSource) {
            pSoundSource = this;
            SoundVec3 vPos = pSoundSource->GetPosition();
            SoundDebugLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", vPos.x, vPos.z, vPos.y);
        }

        if (!pCueInst->GetBank()->PlayCueWave(pSoundSource, pCueDef->m_nCueIndex, &pVoice, 0, bPaused, &nResult)) {
            if (pVoice) {
                pCueInst->Reset();
            }
            return nResult;
        }

        pCueInst->m_pVoice = pVoice;
        ConfigureSoundVoice(pVoice->m_nHandle, 0, pVoice, pBank);
        ConfigureSoundVoice(pVoice->m_nHandle, -1, pVoice, pBank);
    }

    OnCuePlay(pCueInst);
    if (!pCueInst->m_bVirtualized) {
        pCueInst->m_bPlaying = 1;
    }

    return nResult;
}
