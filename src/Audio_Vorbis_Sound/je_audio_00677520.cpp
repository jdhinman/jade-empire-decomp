// Function: je_audio_00677520
// Address:  0x00677520 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:34:49.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677520
/*
 * Notes:
 * CSoundSource::UnMuteSoundCue resumes a muted CSoundCue (+0x14 m_bMuted, +0x04 m_pSoundBank, +0x0c m_nCueId, +0x28 m_nPriority) on this audio source. After checking m_bMuted and m_pSoundBank, it evaluates bSpatial from g_pSoundManager->m_bSpatialFlag (+0x2d4), clearing it when Is3DSource() (vtable +0x24) and m_pCategory->IsOverrideActive() (+0x30, vtable +0x28) both return non-zero. If CanPlayCue and EnsureSourceReady both succeed, it updates mix state, logs diagnostic messages if m_pHandleHolder->m_pNativeSource (+0x08->+0x00) or m_pSoundBank is null, and invokes m_pSoundBank->PlayCue. On failure, it resolves the cue name through m_pSoundBank->m_pData (+0x08,+0x38) and logs "SND: UnMuteSoundCue Failed to play %s(%i)\n"; on success, it stores pVoice (+0x08), registers the active voice handle, clears m_bMuted, and sets m_bPlaying (+0x18) to 1.
 */

void AudioDebugLog(const char* pFormat, ...);

struct SVector3 {
    float x;
    float y;
    float z;
};

struct CExoString {
    const char* CStr();
};

struct CSoundCueInfo {
    unsigned int m_pad00[10];
    CExoString m_sName;
};

struct CSoundCueEntry {
    CSoundCueInfo* m_pInfo;
};

struct CSoundCueList {
    int m_nDummy;
    CSoundCueEntry** LookupCueEntry(int nCueId);
};

struct CSoundBankData {
    unsigned int m_pad00[14];
    CSoundCueList m_cCueList;
    __forceinline CSoundCueInfo* GetCueInfo(int nCueId) { return (*m_cCueList.LookupCueEntry(nCueId))->m_pInfo; }
};

struct CSoundBank {
    unsigned int m_pad00[2];
    CSoundBankData* m_pData;

    int CanPlayCue(int nCueId, int nPriority);
    int PlayCue(void* pSourceHandle, int nCueId, void** ppOutVoice, int nZero, int bFlag, int* pOutResult);
};

struct CSoundVoice {
    unsigned int m_pad00[3];
    unsigned int m_nVoiceHandle;
};

void RegisterActiveVoice(unsigned int nVoiceHandle, int nFlags, CSoundVoice* pVoice, CSoundBank* pBank);

struct CSoundCue {
    unsigned int m_pad00;
    CSoundBank* m_pSoundBank;
    CSoundVoice* m_pVoice;
    int m_nCueId;
    unsigned int m_pad10;
    int m_bMuted;
    int m_bPlaying;
    unsigned int m_pad1C[3];
    int m_nPriority;

    CSoundBank* GetSoundBank() { return m_pSoundBank; }
    int GetCueId() { return m_nCueId; }
    int GetPriority() { return m_nPriority; }
};

struct CSoundCategory {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual int IsOverrideActive() = 0;
};

struct CSoundManager {
    unsigned int m_pad00[181];
    int m_bSpatialFlag;

    void UpdateMixState();
};

extern CSoundManager* g_pSoundManager;

struct CSoundHandleHolder {
    void* m_pNativeSource;
};

struct CSoundSource {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual int Is3DSource() = 0;

    unsigned int m_pad04;
    CSoundHandleHolder* m_pHandleHolder;
    unsigned int m_pad0C[2];
    SVector3 m_vPosition;
    unsigned int m_pad20[4];
    CSoundCategory* m_pCategory;

    SVector3 GetPosition() { return m_vPosition; }
    void* GetNativeSource() { return m_pHandleHolder->m_pNativeSource; }
    int EnsureSourceReady();
    void UnMuteSoundCue(CSoundCue* pSoundCue);
};

void CSoundSource::UnMuteSoundCue(CSoundCue* pSoundCue) {
    int nPlayResult = 0;
    if (pSoundCue->m_bMuted == 0 || pSoundCue->m_pSoundBank == 0) {
        return;
    }
    CSoundVoice* pVoice = 0;
    int bSpatial = g_pSoundManager->m_bSpatialFlag;
    if (bSpatial != 0 && Is3DSource() != 0 && m_pCategory->IsOverrideActive() != 0) {
        bSpatial = 0;
    }
    if (pSoundCue->GetSoundBank()->CanPlayCue(pSoundCue->GetCueId(), pSoundCue->GetPriority()) == 0) {
        return;
    }
    if (EnsureSourceReady() == 0) {
        return;
    }
    g_pSoundManager->UpdateMixState();
    if (GetNativeSource() == 0) {
        SVector3 vPos = GetPosition();
        AudioDebugLog("S3D: NULL SOURCE pSoundSource(%f,%f,%f)\n", (double)vPos.x, (double)vPos.z, (double)vPos.y);
    }
    if (pSoundCue->GetSoundBank() == 0) {
        AudioDebugLog("SND: NULL SoundBank in pSoundCue(%i)\n", pSoundCue->GetCueId());
        return;
    }
    if (pSoundCue->GetSoundBank()->PlayCue(GetNativeSource(), pSoundCue->GetCueId(), (void**)&pVoice, 0, bSpatial, &nPlayResult) == 0) {
        CSoundCueInfo* pInfo = pSoundCue->GetSoundBank()->m_pData->GetCueInfo(pSoundCue->GetCueId());
        CExoString& sName = pInfo->m_sName;
        AudioDebugLog("SND: UnMuteSoundCue Failed to play %s(%i)\n", sName.CStr(), pSoundCue->GetCueId());
        return;
    }
    pSoundCue->m_pVoice = pVoice;
    RegisterActiveVoice(pVoice->m_nVoiceHandle, -1, pVoice, pSoundCue->m_pSoundBank);
    pSoundCue->m_bMuted = 0;
    pSoundCue->m_bPlaying = 1;
}
