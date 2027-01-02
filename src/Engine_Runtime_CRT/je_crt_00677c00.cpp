// Function: je_crt_00677c00
// Address:  0x00677c00 (892 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:50:56.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00677c00
/*
 * Notes:
 * Loads the voice-over wave bank and sound bank for one bank name. The folder is vo\XXX\ where XXX is the first three characters of the name. Both bank objects are allocated, given the bank name, and the wave bank data pointer is stored in the sound bank data at +0x20 before either file is loaded. If either load fails both objects are deleted, both pointers are cleared and the function returns 0. On success it walks the sound bank's categories (0x24 bytes each, name first, attenuation at +0x20) and sets the attenuation from the user volume settings as (1 - volume) * -10000, so full volume gives 0 and silence gives -10000. Music, Dialog and VolumeSlider each have their own setting; Effects, PEffects and ZGui share the effects volume. Categories with other names keep the value stored in the bank. Class and member names here are descriptive guesses.
 */

extern "C" int __cdecl CompareCategoryName(const char* szA, const char* szB);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString SubString(int nStart, int nLength) const;
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

class CWaveBankData {
public:
    int m_nReserved;
};

class CWaveBank {
public:
    CWaveBankData* m_pData; // +0x00
    CWaveBankData* GetData() { return m_pData; }
    int m_nPad04[2];        // +0x04..+0x0b
    CExoString m_sName;     // +0x0c..+0x17
    int m_nPad18[3];        // +0x18..+0x23 (total 0x24 bytes)

    CWaveBank();
    ~CWaveBank();
    int Load(int bStreaming, const CExoString& sDir, int bFlag);
    void SetName(const CExoString& s) { m_sName = s; }
};

struct SSoundCategory {
    char m_szName[32];      // +0x00..+0x1f
    int m_nAttenuation;     // +0x20 (total 0x24 bytes)
};

class CSoundBankData {
public:
    int m_nPad00[8];
    CWaveBankData* m_pWaveBankData; // +0x20
    unsigned int m_nNumCategories;  // +0x24
    SSoundCategory* m_pCategories;  // +0x28
};

class CSoundBank {
public:
    int m_nPad00[2];        // +0x00..+0x07
    CSoundBankData* m_pData;// +0x08
    int m_nPad0c;           // +0x0c
    CExoString m_sName;     // +0x10..+0x1b
    int m_nPad1c[2];        // +0x1c..+0x23 (total 0x24 bytes)

    CSoundBank();
    ~CSoundBank();
    int Load(const CExoString& sDir, int bFlag);
    void SetName(const CExoString& s) { m_sName = s; }
};

struct CAudioSystem {
    int m_nPad00[165];      // +0x000..+0x293
    float m_fDialogVolume;  // +0x294
    float m_fEffectsVolume; // +0x298
    float m_fMusicVolume;   // +0x29c
    float m_fSliderVolume;  // +0x2a0
};

extern CAudioSystem* g_pAudioSystem;

class CVoSoundBankPair {
public:
    CSoundBank* m_pSoundBank; // +0x00
    CWaveBank* m_pWaveBank;   // +0x04

    int Load(const CExoString& sBankName);
};

int CVoSoundBankPair::Load(const CExoString& sBankName) {
    CExoString sPath;
    sPath.Format("vo\\%s\\", sBankName.SubString(0, 3).CStr());

    m_pWaveBank = new CWaveBank();
    if (!m_pWaveBank) {
        return 0;
    }

    m_pSoundBank = new CSoundBank();
    if (!m_pSoundBank) {
        delete m_pWaveBank;
        m_pWaveBank = 0;
        return 0;
    }

    m_pWaveBank->SetName(sBankName);
    m_pSoundBank->SetName(sBankName);
    CSoundBankData* pSBD = m_pSoundBank->m_pData;
    pSBD->m_pWaveBankData = m_pWaveBank->GetData();

    int bOk = 0;
    if (m_pWaveBank->Load(1, sPath, 1)) {
        if (m_pSoundBank->Load(sPath, 1)) {
            bOk = 1;
        }
    }
    if (!bOk) {
        delete m_pSoundBank;
        delete m_pWaveBank;
        m_pSoundBank = 0;
        m_pWaveBank = 0;
        return 0;
    }

    CSoundBankData* pData = m_pSoundBank->m_pData;
    if (pData) {
        for (unsigned int i = 0; i < pData->m_nNumCategories; ++i) {
            if (CompareCategoryName(pData->m_pCategories[i].m_szName, "Music") == 0) {
                float fVol = g_pAudioSystem->m_fMusicVolume;
                pData->m_pCategories[i].m_nAttenuation = (int)((1.0f - fVol) * -10000.0f);
            } else if (CompareCategoryName(pData->m_pCategories[i].m_szName, "Dialog") == 0) {
                float fVol = g_pAudioSystem->m_fDialogVolume;
                pData->m_pCategories[i].m_nAttenuation = (int)((1.0f - fVol) * -10000.0f);
            } else if (CompareCategoryName(pData->m_pCategories[i].m_szName, "Effects") == 0 ||
                       CompareCategoryName(pData->m_pCategories[i].m_szName, "PEffects") == 0 ||
                       CompareCategoryName(pData->m_pCategories[i].m_szName, "ZGui") == 0) {
                float fVol = g_pAudioSystem->m_fEffectsVolume;
                pData->m_pCategories[i].m_nAttenuation = (int)((1.0f - fVol) * -10000.0f);
            } else if (CompareCategoryName(pData->m_pCategories[i].m_szName, "VolumeSlider") == 0) {
                float fVol = g_pAudioSystem->m_fSliderVolume;
                pData->m_pCategories[i].m_nAttenuation = (int)((1.0f - fVol) * -10000.0f);
            }
        }
    }

    return 1;
}
