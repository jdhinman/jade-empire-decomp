// Function: je_game_0041b270
// Address:  0x0041b270 (2325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:18:21.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041b270
/*
 * Notes:
 * CCameraCutscene::SelectCameraShot (0x0041b270, 2,325 bytes) implements procedural dialog camera shot, zoom, and angle selection for BioWare Aurora Engine cutscene conversations in Jade Empire: Special Edition.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCameraCutscene*): +0x1ec holds the integer pseudo-random shot seed m_nSeed; +0x1f8 holds CCreature* m_pDialogSpeaker.
 * - pShotType, pZoomLevel, pAngleType (unsigned char*): framing selectors where sentinel value 'c' (0x63) requests automatic selection.
 * - fDist, fParam5, fParam7 (float): distance and height thresholds tested against 3.05f and 0.5f.
 * - pSpeaker, pListener (CCreature*): +0x08 holds m_oidArea; vtable +0x7c returns CActionQueue* whose GetCurrentDialogResRef() yields the active dialog CResRef.
 * - g_pAppManager->m_pCampaign (+0xa0): +0x340 holds campaign camera bitflags m_nCameraFlags (bits 0, 1, 2) and GetMinZoom() clamps the minimum zoom level.
 * 
 * Algorithm & Modding Notes:
 * When bShotAuto and bResetSeed are set, hashes the active dialog ResRef string (fallback "WTFOMGLOL!!!11ONE!") via nCh * (PowInt(10, i) + 1) to update m_nSeed = abs(m_nSeed + nHash); otherwise computes m_nSeed % 4, then increments m_nSeed. Campaign camera flags restrict shot selection using m_nSeed % 3 == 0 checks, followed by distance/height and same-area overrides, a 4-entry jump-table switch on nChoice, zoom selection from m_nSeed % 4 and nHash & 3, and GetMinZoom() clamping. Uses SEH + /GS stack cookie protection due to local CResRef (char[16]) and CExoString cleanup.
 */

#include <stdlib.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
    int GetLength();
    char operator[](int nIndex);
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CResRef& o);
    void GetResRefStr(CExoString* pOut);
};

struct CActionQueue {
    CResRef GetCurrentDialogResRef();
};

struct CCreature {
    unsigned char m_pad04[0x4];
    unsigned int m_oidArea; // +0x08

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual CActionQueue* GetActionQueue(); // +0x7c
};

struct CCampaign {
    unsigned char m_pad00[0x340];
    int m_nCameraFlags; // +0x340

    int GetMinZoom();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CCampaign* m_pCampaign; // +0xa0
};

extern CAppManager* g_pAppManager;

struct CCameraCutscene {
    unsigned char m_pad00[0x1ec];
    int m_nSeed;                // +0x1ec
    unsigned char m_pad1f0[0x8];
    CCreature* m_pDialogSpeaker;// +0x1f8

    void SelectCameraShot(
        unsigned char* pShotType,
        unsigned char* pZoomLevel,
        unsigned char* pAngleType,
        float fDist,
        float fParam5,
        CCreature* pSpeaker,
        float fParam7,
        int bResetSeed,
        CCreature* pListener);
};

static inline int PowInt(int nBase, int nExp)
{
    unsigned int nAbsExp = (nExp < 0) ? (unsigned int)(-nExp) : (unsigned int)nExp;
    int nAcc = 1;
    for (;;) {
        if (nAbsExp & 1) {
            nAcc *= nBase;
        }
        nAbsExp >>= 1;
        if (nAbsExp == 0) {
            break;
        }
        nBase *= nBase;
    }
    return (nExp < 0) ? (1 / nAcc) : nAcc;
}

void CCameraCutscene::SelectCameraShot(
    unsigned char* pShotType,
    unsigned char* pZoomLevel,
    unsigned char* pAngleType,
    float fDist,
    float fParam5,
    CCreature* pSpeaker,
    float fParam7,
    int bResetSeed,
    CCreature* pListener)
{
    CResRef resRef;
    CExoString sName;

    int i = 0;
    int nHash = 0;
    int bShotAuto = 0;
    int bZoomAuto = 0;
    int bAngleAuto = 0;

    if (*pShotType == 'c') {
        bShotAuto = 1;
    }
    if (*pZoomLevel == 'c') {
        bZoomAuto = 1;
    }
    if (*pAngleType == 'c') {
        bAngleAuto = 1;
    }

    int nChoice = 2;
    if (bShotAuto) {
        if (bResetSeed) {
            if (m_pDialogSpeaker) {
                resRef = m_pDialogSpeaker->GetActionQueue()->GetCurrentDialogResRef();
                resRef.GetResRefStr(&sName);
            }
            if (sName.GetLength() <= 0) {
                sName = "WTFOMGLOL!!!11ONE!";
            }
            for (; i < sName.GetLength(); i++) {
                int nCh = (int)sName[i];
                nHash += nCh * (PowInt(10, i) + 1);
            }
            m_nSeed = abs(m_nSeed + nHash);
            nChoice = 2;
        } else {
            nChoice = m_nSeed % 4;
        }
    }

    m_nSeed += 1;

    CCampaign* pCamp = g_pAppManager->m_pCampaign;
    if ((pCamp->m_nCameraFlags && (pCamp->m_nCameraFlags & 2)) || (pCamp->m_nCameraFlags & 5)) {
        int bChosen = 0;
        if (nChoice != 2 || !(pCamp->m_nCameraFlags & 2)) {
            if (m_nSeed % 3 == 0) {
                nChoice = 3;
                if (pCamp->m_nCameraFlags & 1) {
                    bChosen = 1;
                }
            }
        }
        if (!bChosen) {
            if (m_nSeed % 3 == 0) {
                nChoice = 2;
                if (pCamp->m_nCameraFlags & 2) {
                    bChosen = 1;
                }
            }
        }
        if (!bChosen) {
            nChoice = 0;
        }
    }

    if (bShotAuto) {
        if (nChoice == 3) {
            if (fDist > 3.05f) {
                *pShotType = (unsigned char)(*pShotType - 1);
            }
        } else if (nChoice == 2) {
            if (fDist > 3.05f || fParam5 > 0.5f || fParam7 > 0.5f) {
                nChoice = 1;
            }
        }
    }

    if (pListener && bShotAuto && pSpeaker->m_oidArea == pListener->m_oidArea) {
        *pShotType = 2;
    }

    switch (nChoice) {
    case 0:
    case 1:
        if (bShotAuto) {
            *pShotType = 2;
        }
        if (bAngleAuto) {
            *pAngleType = 1;
        }
        break;
    case 2:
        if (bShotAuto) {
            *pShotType = 1;
        }
        if (bAngleAuto) {
            *pAngleType = 2;
        }
        break;
    case 3:
        if (bShotAuto) {
            *pShotType = 0;
        }
        if (bAngleAuto) {
            *pAngleType = 0;
        }
        break;
    default:
        if (bShotAuto) {
            *pShotType = 3;
        }
        if (bAngleAuto) {
            *pAngleType = 2;
        }
        break;
    }

    if (m_nSeed % 4 == 0 || m_nSeed % 4 == 1) {
        if (bZoomAuto) {
            *pZoomLevel = 2;
        }
    } else if ((nHash & 3) == 2) {
        if (bZoomAuto) {
            *pZoomLevel = 3;
        }
    } else {
        if (bZoomAuto) {
            *pZoomLevel = 4;
        }
    }

    if (g_pAppManager->m_pCampaign->m_nCameraFlags) {
        if ((int)*pZoomLevel < g_pAppManager->m_pCampaign->GetMinZoom()) {
            *pZoomLevel = (unsigned char)g_pAppManager->m_pCampaign->GetMinZoom();
        }
    }
}
