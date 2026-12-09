// Function: je_crt_004140e0
// Address:  0x004140e0 (717 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:01:02.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004140e0
/*
 * Notes:
 * CCameraRig::ApplyCameraModeSettings loads camera mode settings from 2DA table index 0x30 in the rules 2DA cache and updates the active camera rig.
 * 
 * Key Fields & Parameters:
 * - CCameraRig (this): m_fTargetAngle (+0x60), m_fPitchParam (+0x98), m_fHeightParam (+0x9c), m_fFovParam (+0xa0), m_fCurrentAngle (+0xa4), m_fSavedAngle (+0xb4), m_fSavedPitch (+0xb8), m_fSavedHeight (+0xbc), m_fAngleBlendStep (+0xc0), m_pModeData (+0xc4), m_bBlendActive (+0xcc), m_nOverrideMode (+0xd0).
 * - CCameraModeData: m_nModeId (+0x0c, 2DA row index) and m_nCameraModeFlag (+0x70, written from column 1 on all paths).
 * - bForceRead: when non-zero, forces re-reading columns 2/3/5 for persistent modes (0, 9, 10) and bypasses ComputeDefaultAngle(0).
 * 
 * Algorithm & Edge Cases:
 * Indexes CExoArrayList<C2DA*>::operator[](0x30) (asserting exobase.h:1835 if out of bounds) and reads columns 1, 4, 6, and 7. Non-persistent modes or bForceRead!=0 read columns 2, 3, and 5 (caching them if persistent); otherwise saved pitch/height and fabs(m_fSavedAngle) are restored. Column 7 sets m_nOverrideMode and skips blending. Otherwise if fAngle!=0, selects signed m_fTargetAngle from m_fCurrentAngle<0 and column 6, mirrors to m_fSavedAngle, optionally snaps m_fCurrentAngle via column 8, computes blend step fabs((m_fCurrentAngle-m_fTargetAngle)*0.1f), and enables blending for non-persistent modes.
 * 
 * Codegen: Inlining CCameraModeData::IsPersistent() locks eax/ecx/edx register phase and lets MSVC 7.1 reuse dead bForceRead for column 8's bSnapToTarget.
 */

#include "je_common.h"
#include <math.h>

struct CExoDebug {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_nPad00[2];
    CExoDebug* m_pDebug;             // 0x08
};

extern CExoBase* g_pExoBase;

struct C2DA {
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
    int32_t GetFLOATEntry(int32_t nRow, int32_t nCol, float* pOutValue);
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;                  // 0x00
    int32_t m_nAllocated;            // 0x04
    T* m_pElements;                  // 0x08

    T& operator[](int32_t nIndex) {
        if (nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

struct C2DACache {
    uint32_t m_nPad00;
    CExoArrayList<C2DA*> m_aTables;  // 0x04
};

struct CRules2DAManager {
    C2DACache* m_p2DACache;          // 0x00
};

extern CRules2DAManager* g_pRules2DAManager;

struct CCameraModeData {
    uint32_t m_nPad00[3];
    int32_t m_nModeId;               // 0x0c
    uint32_t m_nPad10[24];
    int32_t m_nCameraModeFlag;       // 0x70

    bool IsPersistent() const {
        return m_nModeId == 0 || m_nModeId == 9 || m_nModeId == 10;
    }
};

struct CCameraRig {
    uint32_t m_nPad00[24];
    float m_fTargetAngle;            // 0x60
    uint32_t m_nPad64[13];
    float m_fPitchParam;             // 0x98
    float m_fHeightParam;            // 0x9c
    float m_fFovParam;               // 0xa0
    float m_fCurrentAngle;           // 0xa4
    uint32_t m_nPadA8[3];
    float m_fSavedAngle;             // 0xb4
    float m_fSavedPitch;             // 0xb8
    float m_fSavedHeight;            // 0xbc
    float m_fAngleBlendStep;         // 0xc0
    CCameraModeData* m_pModeData;    // 0xc4
    uint32_t m_nPadC8;
    int32_t m_bBlendActive;          // 0xcc
    int32_t m_nOverrideMode;         // 0xd0

    float ComputeDefaultAngle(int32_t bFlag);

    bool IsPersistentMode() const {
        return m_pModeData->IsPersistent();
    }

    void ApplyCameraModeSettings(int32_t bForceRead);
};

void CCameraRig::ApplyCameraModeSettings(int32_t bForceRead) {
    float fPitch = 0.0f;
    float fHeight = 0.0f;
    float fFov = 0.0f;
    int32_t nModeFlag = 0;
    float fAngle = 0.0f;
    int32_t bFlipSign = 0;
    int32_t nOverride = 0;
    int32_t nRow = m_pModeData->m_nModeId;
    C2DA* p2DA = g_pRules2DAManager->m_p2DACache->m_aTables[0x30];

    p2DA->GetINTEntry(nRow, 1, &nModeFlag);
    p2DA->GetFLOATEntry(nRow, 4, &fFov);
    p2DA->GetINTEntry(nRow, 6, &bFlipSign);
    p2DA->GetINTEntry(nRow, 7, &nOverride);

    if ((bForceRead != 0 && IsPersistentMode()) || !IsPersistentMode()) {
        p2DA->GetFLOATEntry(nRow, 2, &fPitch);
        p2DA->GetFLOATEntry(nRow, 3, &fHeight);
        p2DA->GetFLOATEntry(nRow, 5, &fAngle);
        if (IsPersistentMode()) {
            m_fSavedPitch = fPitch;
            m_fSavedHeight = fHeight;
            m_fSavedAngle = fAngle;
        }
    } else {
        fAngle = (float)fabs(m_fSavedAngle);
        fPitch = m_fSavedPitch;
        fHeight = m_fSavedHeight;
    }

    m_fPitchParam = fPitch;
    m_fHeightParam = fHeight;
    m_fFovParam = fFov;
    m_bBlendActive = 0;
    m_nOverrideMode = 0;

    if (nOverride != 0) {
        m_nOverrideMode = nOverride;
    } else if (fAngle != 0.0f) {
        if (bForceRead == 0 && !IsPersistentMode()) {
            fAngle = ComputeDefaultAngle(0);
        }

        if (m_fCurrentAngle < 0.0f) {
            if (bFlipSign != 0) {
                m_fTargetAngle = fAngle;
            } else {
                m_fTargetAngle = -fAngle;
            }
            m_fSavedAngle = m_fTargetAngle;
        } else {
            if (bFlipSign != 0) {
                m_fTargetAngle = -fAngle;
            } else {
                m_fTargetAngle = fAngle;
            }
            m_fSavedAngle = m_fTargetAngle;
        }

        int32_t bSnapToTarget = 0;
        p2DA->GetINTEntry(nRow, 8, &bSnapToTarget);
        if (bSnapToTarget != 0) {
            m_fCurrentAngle = m_fTargetAngle;
        }

        m_fAngleBlendStep = (float)fabs((m_fCurrentAngle - m_fTargetAngle) * 0.1f);
        if (!IsPersistentMode()) {
            m_bBlendActive = 1;
        }
    }

    m_pModeData->m_nCameraModeFlag = nModeFlag;
}
