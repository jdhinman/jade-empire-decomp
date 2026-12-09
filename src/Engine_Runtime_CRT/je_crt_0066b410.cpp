// Function: je_crt_0066b410
// Address:  0x0066b410 (735 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:40:41.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066b410
/*
 * Notes:
 * CSoundManager::SetDialogVolume (0x0066b410) clamps the dialog audio volume into [0.0f, 1.0f], applies a perceptual square-root attenuation curve scaled by 0.95f, and updates the "Dialog" DSP slider parameter (in DirectSound millibels, -10000..0) across all active channels and both active sound handle arrays.
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CSoundManager*) in ECX; `float fVolume` on stack (+0x14, `ret 4`); returns void.
 * - `m_bInitialized` (+0x260): initialization guard.
 * - `m_fDialogVolume` (+0x294): stored shaped dialog volume scalar (`sqrt(clamped) * 0.95f`).
 * - `m_pChannels` (+0x2B8) / `m_nNumChannels` (+0x2C4): 36-byte `CSoundChannel` array with `m_pNode` (+0x08) pointing to `CSoundNode` (`m_nNumParams` at +0x24, `m_pParams` at +0x28 of 36-byte `{ char m_szName[32]; int m_nValue; }`).
 * - `m_aActiveSounds1` (+0x44C) and `m_aActiveSounds2` (+0x458): `CExoArrayList<CSoundHandle*>` containers dereferenced via `(*pHandle)->m_pNode`.
 * 
 * Algorithm and side effects:
 * Returns immediately if `!m_bInitialized`. Clamps `fVolume` to [0.0f, 1.0f], sets `m_fDialogVolume = (float)sqrt(fClamped) * 0.95f`, then scans `m_pChannels`, `m_aActiveSounds1`, and `m_aActiveSounds2`. For each non-null node, finds the first parameter matching `_stricmp(m_szName, "Dialog") == 0`, writes `(int)((1.0f - m_fDialogVolume) * -10000.0f)`, and breaks.
 * 
 * Codegen:
 * `/O2 /G7`, 12-byte frame (`sub esp, 0xc`), intrinsic `fsqrt` + `fmul 0.95f`, shared `uint32_t i` at `[esp+0x10]`, inline `fnstcw`/`fldcw`/`fistp` truncation, and inlined `exobase.h:0x72b` bounds assert.
 */

#include "je_common.h"
#include <math.h>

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
    uint8_t m_pad264[0x30];
    float m_fDialogVolume;                           // +0x294
    uint8_t m_pad298[0x20];
    CSoundChannel* m_pChannels;                      // +0x2B8
    uint8_t m_pad2BC[0x08];
    uint32_t m_nNumChannels;                         // +0x2C4
    uint8_t m_pad2C8[0x184];
    CExoArrayList<CSoundHandle*> m_aActiveSounds1;   // +0x44C
    CExoArrayList<CSoundHandle*> m_aActiveSounds2;   // +0x458

    void SetDialogVolume(float fVolume);
};

void CSoundManager::SetDialogVolume(float fVolume) {
    if (!m_bInitialized) {
        return;
    }

    float fClamped = (fVolume > 0.0f) ? ((fVolume < 1.0f) ? fVolume : 1.0f) : 0.0f;
    m_fDialogVolume = (float)sqrt(fClamped) * 0.95f;

    uint32_t i;
    for (i = 0; i < m_nNumChannels; ++i) {
        CSoundNode* pNode = m_pChannels[i].m_pNode;
        if (pNode) {
            for (uint32_t j = 0; j < pNode->m_nNumParams; ++j) {
                if (_stricmp(pNode->m_pParams[j].m_szName, "Dialog") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fDialogVolume) * -10000.0f);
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
                if (_stricmp(pNode->m_pParams[j].m_szName, "Dialog") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fDialogVolume) * -10000.0f);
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
                if (_stricmp(pNode->m_pParams[j].m_szName, "Dialog") == 0) {
                    pNode->m_pParams[j].m_nValue = (int)((1.0f - m_fDialogVolume) * -10000.0f);
                    break;
                }
            }
        }
    }
}
