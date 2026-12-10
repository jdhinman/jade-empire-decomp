// Function: je_crt_00678290
// Address:  0x00678290 (901 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:48:51.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00678290
/*
 * Notes:
 * Role & Subsystem:
 * CSoundSet::Load (0x00678290, 901 bytes, Engine/Audio SoundSet loader) allocates and loads a paired XACT-style wave bank and sound bank from the "soundsets\\" directory and initializes per-category attenuation volumes from the global sound manager's user mixer settings.
 * 
 * Parameters & Key Structs:
 * - this (CSoundSet*): holds CSoundBank* m_pSoundBank at +0x00 and CWaveBank* m_pWaveBank at +0x04.
 * - sName (const CExoStringLocal&): base name of the soundset to load.
 * - CWaveBank (0x24 bytes): m_pHandle at +0x00, CExoString m_sName at +0x0c, LoadFromDir(1, "soundsets\\", 0) at 0x678a40.
 * - CSoundBank (0x24 bytes): CSoundBankHeader* m_pHeader at +0x08, CExoString m_sName at +0x10, LoadFromDir("soundsets\\", 0) at 0x67c000.
 * - CSoundBankHeader: m_pWaveBankHandle at +0x20, unsigned int m_nCategoryCount at +0x24, CSoundCategory* m_pCategories at +0x28 (stride 0x24: char m_szName[32] at +0x00, int m_nVolume at +0x20).
 * - g_pSoundManager (0x76c92c): normalized [0.0, 1.0] float mixer volumes at +0x294 (Dialog), +0x298 (Effects), +0x29c (Music), and +0x2a0 (VolumeSlider).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates m_pWaveBank (0x24 bytes) and m_pSoundBank (0x24 bytes); if m_pSoundBank allocation fails, deletes and nulls m_pWaveBank and returns 0.
 * 2. Assigns sName to both banks via SetName, then binds m_pSoundBank->GetHeader()->m_pWaveBankHandle = m_pWaveBank->GetHandle().
 * 3. Calls m_pWaveBank->LoadFromDir(1, "soundsets\\", 0) and m_pSoundBank->LoadFromDir("soundsets\\", 0) as separate failure checks; if either fails, deletes and nulls both banks and returns 0.
 * 4. Iterates all categories in m_pSoundBank->GetHeader() and matches m_szName case-insensitively via _stricmp against "Music", "Dialog", "Effects"/"PEffects"/"ZGui", and "VolumeSlider", writing DirectSound millibel attenuation `(int)((1.0f - fVol) * -10000.0f)` to m_nVolume. Returns 1 on success.
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /EHsc /GS) with a 0x1c-byte frame and SEH states 0..3. Separate if-checks with implicit const char* -> CExoStringLocal conversion avoid __flags bitmask generation and let MSVC tail-merge both cleanup blocks; inline SetName, GetHeader, and GetHandle helpers reproduce the exact lea ecx,[eax+0xc/0x10] and scratch register phase across all four inline fnstcw/fldcw/fistp float-to-int conversions (269/269 instructions).
 */

#include "je_common.h"

extern "C" int _stricmp(const char* szA, const char* szB);

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();
    CExoStringLocal& operator=(const CExoStringLocal& other);
};

class CSoundCategory {
public:
    char m_szName[32];
    int m_nVolume;
};

class CSoundBankHeader {
public:
    int m_nPad00[8];
    void* m_pWaveBankHandle;
    unsigned int m_nCategoryCount;
    CSoundCategory* m_pCategories;
};

class CWaveBank {
public:
    void* m_pHandle;
    int m_nPad04[2];
    CExoStringLocal m_sName;
    int m_nPad18[3];

    CWaveBank();
    ~CWaveBank();
    void SetName(const CExoStringLocal& s) { m_sName = s; }
    void* GetHandle() { return m_pHandle; }
    int LoadFromDir(int bStreaming, const CExoStringLocal& sDir, int nFlag);
};

class CSoundBank {
public:
    int m_nPad00[2];
    CSoundBankHeader* m_pHeader;
    int m_nPad0C;
    CExoStringLocal m_sName;
    int m_nPad1C[2];

    CSoundBank();
    ~CSoundBank();
    void SetName(const CExoStringLocal& s) { m_sName = s; }
    void SetWaveBankHandle(void* p) { m_pHeader->m_pWaveBankHandle = p; }
    CSoundBankHeader* GetHeader() { return m_pHeader; }
    int LoadFromDir(const CExoStringLocal& sDir, int nFlag);
};

class CSoundManager {
public:
    int m_nPad00[165];
    float m_fDialogVolume;
    float m_fEffectsVolume;
    float m_fMusicVolume;
    float m_fSliderVolume;
};

extern CSoundManager* g_pSoundManager;

class CSoundSet {
public:
    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;

    int Load(const CExoStringLocal& sName);
};

int CSoundSet::Load(const CExoStringLocal& sName) {
    m_pWaveBank = new CWaveBank();
    if (m_pWaveBank == 0) {
        return 0;
    }

    m_pSoundBank = new CSoundBank();
    if (m_pSoundBank == 0) {
        delete m_pWaveBank;
        m_pWaveBank = 0;
        return 0;
    }

    m_pWaveBank->SetName(sName);
    m_pSoundBank->SetName(sName);
    CSoundBankHeader* pHdr = m_pSoundBank->GetHeader();
    pHdr->m_pWaveBankHandle = m_pWaveBank->GetHandle();

    if (!m_pWaveBank->LoadFromDir(1, "soundsets\\", 0)) {
        delete m_pSoundBank;
        delete m_pWaveBank;
        m_pSoundBank = 0;
        m_pWaveBank = 0;
        return 0;
    }

    if (!m_pSoundBank->LoadFromDir("soundsets\\", 0)) {
        delete m_pSoundBank;
        delete m_pWaveBank;
        m_pSoundBank = 0;
        m_pWaveBank = 0;
        return 0;
    }

    CSoundBankHeader* pHeader = m_pSoundBank->GetHeader();
    if (pHeader != 0) {
        for (unsigned int i = 0; i < pHeader->m_nCategoryCount; i++) {
            if (_stricmp(pHeader->m_pCategories[i].m_szName, "Music") == 0) {
                pHeader->m_pCategories[i].m_nVolume = (int)((1.0f - g_pSoundManager->m_fMusicVolume) * -10000.0f);
            } else if (_stricmp(pHeader->m_pCategories[i].m_szName, "Dialog") == 0) {
                pHeader->m_pCategories[i].m_nVolume = (int)((1.0f - g_pSoundManager->m_fDialogVolume) * -10000.0f);
            } else if (_stricmp(pHeader->m_pCategories[i].m_szName, "Effects") == 0 ||
                       _stricmp(pHeader->m_pCategories[i].m_szName, "PEffects") == 0 ||
                       _stricmp(pHeader->m_pCategories[i].m_szName, "ZGui") == 0) {
                pHeader->m_pCategories[i].m_nVolume = (int)((1.0f - g_pSoundManager->m_fEffectsVolume) * -10000.0f);
            } else if (_stricmp(pHeader->m_pCategories[i].m_szName, "VolumeSlider") == 0) {
                pHeader->m_pCategories[i].m_nVolume = (int)((1.0f - g_pSoundManager->m_fSliderVolume) * -10000.0f);
            }
        }
    }

    return 1;
}
