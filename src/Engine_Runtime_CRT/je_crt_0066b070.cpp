// Function: je_crt_0066b070
// Address:  0x0066b070 (916 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T22:31:06.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066b070
/*
 * Notes:
 * Sets the volume of the effects sound categories on the sound engine. It does nothing until the engine is initialised. The input is clamped to 0..1, its square root is stored at +0x298, and the category volume is (1 - root) * -10000, in hundredths of a decibel, so 1 gives 0 and 0 gives -10000. The volume is written to every category named Effects, Peffects or ZGui (case ignored) in three places: the fixed bank slots at +0x2b8, and two lists of bank references at +0x44c and +0x458 (named dynamic and stream here by inference). Only for the fixed slots are sounds that already play updated: each instance volume becomes the sum of two offsets of its wave plus the category volume, capped at 0, is stored in the instance and sent to its voice, with 0x258 added for waves whose flag at +0x158 is set. Sounds from the other two lists get the new category volume but no immediate update here. Class, field and helper names are inferred; the category names come from the strings.
 */

#include <math.h>
#include <string.h>

struct CExoDebug {
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->LogAssert(0x72b, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSoundCategory {
    char m_szName[0x20];
    int m_nVolume;
};

struct CSoundWaveInfo {
    unsigned char m_pad00[0x10c];
    int m_nCategoryIndex;
    int m_nVolumeOffset1;
    int m_nVolumeOffset2;
    unsigned char m_pad118[0x40];
    unsigned char m_bBoost;
};

struct CSoundCue {
    unsigned char m_pad00[0x24];
    CSoundWaveInfo* m_pWaveInfo;
};

struct CSoundInstance {
    unsigned char m_pad00[0x4];
    CSoundCue* m_pCue;
    unsigned char m_pad08[0x4];
    void* m_pVoice;
    int m_nCurrentVolume;
};

struct CSoundBank {
    unsigned char m_pad00[0x24];
    unsigned int m_nNumCategories;
    CSoundCategory* m_pCategories;
    unsigned char m_pad2c[0x18];
    CExoArrayList<CSoundInstance*> m_aInstances;

    int IsEffectsCategory(unsigned int nIndex) {
        return _stricmp(m_pCategories[nIndex].m_szName, "Effects") == 0 ||
               _stricmp(m_pCategories[nIndex].m_szName, "Peffects") == 0 ||
               _stricmp(m_pCategories[nIndex].m_szName, "ZGui") == 0;
    }
};

struct CSoundBankSlot {
    unsigned char m_pad00[0x8];
    CSoundBank* m_pBank;
    unsigned char m_pad0c[0x18];
};

struct CSoundBankWrapper {
    unsigned char m_pad00[0x8];
    CSoundBank* m_pBank;
};

struct CSoundBankRef {
    CSoundBankWrapper* m_pWrapper;
};

extern "C" {
    void __cdecl SetVoiceVolume(void* pVoice, int bFlag, int nVolume);
}

struct CSoundEngine {
    unsigned char m_pad00[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x34];
    float m_fEffectsVolume;
    unsigned char m_pad29c[0x1c];
    CSoundBankSlot* m_pBankSlots;
    unsigned char m_pad2bc[0x8];
    unsigned int m_nNumBankSlots;
    unsigned char m_pad2c8[0x184];
    CExoArrayList<CSoundBankRef*> m_aDynamicBanks;
    CExoArrayList<CSoundBankRef*> m_aStreamBanks;

    void SetEffectsVolume(float fVolume);
};

void CSoundEngine::SetEffectsVolume(float fVolume) {
    if (m_bInitialized == 0) {
        return;
    }

    float fClamped;
    if (fVolume > 0.0f) {
        if (fVolume < 1.0f) {
            fClamped = fVolume;
        } else {
            fClamped = 1.0f;
        }
    } else {
        fClamped = 0.0f;
    }

    m_fEffectsVolume = sqrtf(fClamped);
    int nVolumeMB = (int)((1.0f - m_fEffectsVolume) * -10000.0f);

    for (unsigned int i = 0; i < m_nNumBankSlots; ++i) {
        CSoundBank* pBank = m_pBankSlots[i].m_pBank;
        if (pBank != 0) {
            for (unsigned int j = 0; j < pBank->m_nNumCategories; ++j) {
                if (pBank->IsEffectsCategory(j)) {
                    pBank->m_pCategories[j].m_nVolume = nVolumeMB;
                }
            }

            unsigned int nInstances = pBank->m_aInstances.m_nCount;
            for (unsigned int j = 0; j < nInstances; ++j) {
                CSoundInstance* pInst = pBank->m_aInstances[j];
                if (pInst != 0 && pInst->m_pCue != 0 && pInst->m_pCue->m_pWaveInfo != 0) {
                    CSoundWaveInfo* pWave = pInst->m_pCue->m_pWaveInfo;
                    int nVol = pWave->m_nVolumeOffset2 + pWave->m_nVolumeOffset1;
                    if (pWave->m_nCategoryIndex >= 0) {
                        nVol += pBank->m_pCategories[pWave->m_nCategoryIndex].m_nVolume;
                    }
                    if (nVol > 0) {
                        nVol = 0;
                    }
                    pInst->m_nCurrentVolume = nVol;
                    if (pWave->m_bBoost != 0) {
                        nVol += 0x258;
                    }
                    SetVoiceVolume(pInst->m_pVoice, 1, nVol);
                }
            }
        }
    }

    unsigned int nDynCount = m_aDynamicBanks.m_nCount;
    for (unsigned int i = 0; i < nDynCount; ++i) {
        CSoundBankRef* pRef = m_aDynamicBanks[i];
        if (pRef != 0 && pRef->m_pWrapper != 0 && pRef->m_pWrapper->m_pBank != 0) {
            CSoundBank* pBank = pRef->m_pWrapper->m_pBank;
            for (unsigned int j = 0; j < pBank->m_nNumCategories; ++j) {
                if (pBank->IsEffectsCategory(j)) {
                    pBank->m_pCategories[j].m_nVolume = nVolumeMB;
                }
            }
        }
    }

    unsigned int nStreamCount = m_aStreamBanks.m_nCount;
    for (unsigned int i = 0; i < nStreamCount; ++i) {
        CSoundBankRef* pRef = m_aStreamBanks[i];
        if (pRef != 0 && pRef->m_pWrapper != 0 && pRef->m_pWrapper->m_pBank != 0) {
            CSoundBank* pBank = pRef->m_pWrapper->m_pBank;
            for (unsigned int j = 0; j < pBank->m_nNumCategories; ++j) {
                if (pBank->IsEffectsCategory(j)) {
                    pBank->m_pCategories[j].m_nVolume = nVolumeMB;
                }
            }
        }
    }
}
