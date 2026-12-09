// Function: je_crt_0066f390
// Address:  0x0066f390 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:08:33.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066f390
/*
 * Notes:
 * CAudioMgr::PlaySound3D (je_crt_0066f390) spawns and plays a 3D positioned sound instance in Jade Empire. It first rejects null or empty CExoString sound names. If the engine audio subsystem flag at g_pEngine->m_pSubA0->m_nField120 (+0xa0 -> +0x120) is nonzero, it invokes OnPrePlay(sSound, nFlag). It then allocates a CSoundInstance (0x30 bytes with EH unwind guard) and, if non-null, sets its 3D world position via SetPosition(vPos) and starts playback via Play(sSound, nFlag). If playback fails to obtain a valid handle (m_nHandle08 == 0), it calls the virtual Destroy(1) destructor (+0x14) and returns; otherwise it registers the sound pointer in m_arrSounds (+0x248).
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;
};

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CSubA0 {
    char m_pad0[0x120];
    int32_t m_nField120;
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CSoundBase {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void Destroy(int32_t nFlag);
};

struct CSoundInstance : public CSoundBase {
    int32_t m_nField04;
    int32_t m_nHandle08;
    int32_t m_nPad[9];

    CSoundInstance();
    void SetPosition(CVector3 vPos);
    void Play(const CExoString& sSound, int32_t nFlag);
};

struct CSoundArray {
    void Add(CSoundBase* const& pSound);
};

struct CAudioMgr {
    char m_pad0[0x248];
    CSoundArray m_arrSounds;

    void OnPrePlay(const CExoString& sSound, int32_t nFlag);
    void PlaySound3D(const CExoString& sSound, CVector3 vPos, int32_t nFlag);
};

void CAudioMgr::PlaySound3D(const CExoString& sSound, CVector3 vPos, int32_t nFlag) {
    if (sSound.m_sString == 0 || sSound.m_sString[0] == 0) {
        return;
    }
    CSubA0* pSub = g_pEngine->m_pSubA0;
    if (pSub->m_nField120 != 0) {
        OnPrePlay(sSound, nFlag);
    }
    CSoundInstance* pSound = new CSoundInstance();
    if (CSoundBase* pBase = pSound) {
        pSound->SetPosition(vPos);
        pSound->Play(sSound, nFlag);
        if (pSound->m_nHandle08 == 0) {
            pSound->Destroy(1);
            return;
        }
        m_arrSounds.Add(pBase);
    }
}
