// Function: je_crt_0066b6f0
// Address:  0x0066b6f0 (719 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:39:54.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066b6f0
/*
 * Notes:
 * CSoundManager::SetCategoryVolume (0x0066b6f0) clamps an audio category volume scalar into [0.0f, 1.0f] and updates the "VolumeSlider" DSP parameter (in DirectSound millibels, -10000..0) across all active channel slots and two active sound handle lists.
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CSoundManager*) in ECX; `float fVolume` on stack (+0x14, callee-cleaned `ret 4`); returns void.
 * - `m_bInitialized` (+0x260): initialization guard.
 * - `m_fVolume` (+0x2A0): stored clamped float volume.
 * - `m_pChannels` (+0x2B8) / `m_nNumChannels` (+0x2C4): array of 36-byte `CSoundChannel` entries whose `m_pNode` (+0x08) points to a `CSoundNode` (`m_nNumParams` at +0x24, `m_pParams` at +0x28 of 36-byte `{ char m_szName[32]; int m_nValue; }`).
 * - `m_aActiveSounds1` (+0x44C) and `m_aActiveSounds2` (+0x458): `CExoArrayList<CSoundHandle*>` containers dereferenced via `(*pHandle)->m_pNode`.
 * 
 * Algorithm and side effects:
 * Returns immediately if `!m_bInitialized`. Clamps `fVolume` to [0.0f, 1.0f] into `m_fVolume`. Iterates `m_pChannels`, `m_aActiveSounds1`, and `m_aActiveSounds2`; for each non-null node, scans `m_pParams` with `_stricmp(..., "VolumeSlider")`, writing `(int)((1.0f - m_fVolume) * -10000.0f)` to `m_nValue` and breaking on the first match.
 * 
 * Codegen:
 * `/O2 /G7`, 12-byte frame (`sub esp, 0xc`), shared `uint32_t i` counter at `[esp+0x10]`, inline `fnstcw`/`fldcw`/`fistp` truncation, and inlined `CExoArrayList::operator[]` bounds check asserting at `..\commoninclude\exobase.h:0x72b`.
 */

#include "je_common.h"

extern "C" int _stricmp(const char* s1, const char* s2);

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundParam {
    char m_szName[0x20];
    int m_nValue;
};

struct CSoundNode {
    uint8_t m_pad00[0x24];
    uint32_t m_nNumParams;
    CSoundParam* m_pParams;
};

struct CSoundChannel {
    uint8_t m_pad00[0x08];
    CSoundNode* m_pNode;
    uint8_t m_pad0C[0x18];
};

struct CSoundInstance {
    uint8_t m_pad00[0x08];
    CSoundNode* m_pNode;
};

struct CSoundHandle {
    CSoundInstance* m_pInstance;
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSoundManager {
    uint8_t m_pad000[0x260];
    int m_bInitialized;                              // +0x260
    uint8_t m_pad264[0x3C];
    float m_fVolume;                                 // +0x2A0
    uint8_t m_pad2A4[0x14];
    CSoundChannel* m_pChannels;                      // +0x2B8
    uint8_t m_pad2BC[0x08];
    uint32_t m_nNumChannels;                         // +0x2C4
    uint8_t m_pad2C8[0x184];
    CExoArrayList<CSoundHandle*> m_aActiveSounds1;   // +0x44C
    CExoArrayList<CSoundHandle*> m_aActiveSounds2;   // +0x458

    void SetCategoryVolume(float fVolume);
};

void CSoundManager::SetCategoryVolume(float fVolume) {
    if (!m_bInitialized) {
        return;
    }

    m_fVolume = (fVolume > 0.0f) ? ((fVolume < 1.0f) ? fVolume : 1.0f) : 0.0f;

    uint32_t i;
    for (i = 0; i < m_nNumChannels; ++i) {
        CSoundNode* pNode = m_pChannels[i].m_pNode;
        if (pNode) {
            for (uint32_t j = 0; j < pNode->m_nNumParams; ++j) {
                if (_stricmp(pNode->m_pParams[j].m_szName, "VolumeSlider") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fVolume) * -10000.0f);
                    break;
                }
            }
        }
    }

    uint32_t nCount1 = (uint32_t)m_aActiveSounds1.m_nNum;
    for (i = 0; i < nCount1; ++i) {
        CSoundHandle* pHandle = m_aActiveSounds1[(int)i];
        if (pHandle && pHandle->m_pInstance && pHandle->m_pInstance->m_pNode) {
            CSoundNode* pNode = pHandle->m_pInstance->m_pNode;
            for (uint32_t j = 0; j < pNode->m_nNumParams; ++j) {
                if (_stricmp(pNode->m_pParams[j].m_szName, "VolumeSlider") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fVolume) * -10000.0f);
                    break;
                }
            }
        }
    }

    uint32_t nCount2 = (uint32_t)m_aActiveSounds2.m_nNum;
    for (i = 0; i < nCount2; ++i) {
        CSoundHandle* pHandle = m_aActiveSounds2[(int)i];
        if (pHandle && pHandle->m_pInstance && pHandle->m_pInstance->m_pNode) {
            CSoundNode* pNode = pHandle->m_pInstance->m_pNode;
            for (uint32_t j = 0; j < pNode->m_nNumParams; ++j) {
                if (_stricmp(pNode->m_pParams[j].m_szName, "VolumeSlider") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fVolume) * -10000.0f);
                    break;
                }
            }
        }
    }
}
