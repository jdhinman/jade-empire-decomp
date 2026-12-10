// Function: je_crt_0054c1e0
// Address:  0x0054c1e0 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:54:08.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c1e0
/*
 * Notes:
 * CGuiFollowerPanel::RefreshPortraits (0x0054c1e0, 310 bytes) updates each follower slot's portrait texture to either its active or inactive resource reference and dims secondary-follower UI indicators when no secondary follower is assigned.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CGuiFollowerPanel* in ECX):
 *   - +0x2c4: CExoArrayList<CFollowerButtonEntry> m_aButtons (stride 0x2c4; CFollowerPortraitData* m_pData at +0x4c).
 *   - +0x2d0: CExoArrayList<CFollowerIconEntry> m_aIcons (stride 0x1f0; CGuiTexture m_Texture at +0xf0).
 *   - +0x940 / +0xaec: float m_fSecondaryAlpha1 / m_fSecondaryAlpha2.
 *   - +0x1080: CActiveFollowerState* m_pActiveFollower (m_nPrimaryId at +0x0c, m_nSecondaryId at +0x10).
 * - CFollowerPortraitData: m_sActiveResRef (+0x00, 12 bytes), m_sInactiveResRef (+0x0c, 12 bytes), m_nFollowerId (+0x18), m_bSelected (+0x1c).
 * 
 * Algorithm & Side Effects:
 * 1. Caches nCount = m_aButtons.m_nCount and loops i from 0 to nCount - 1, performing checked CExoArrayList::operator[] indexing (assert at ../commoninclude\exobase.h line 0x72b / 1835 via 0x6531f0) on both m_aButtons and m_aIcons.
 * 2. Marks each slot active if m_pActiveFollower is non-NULL and either pData->m_bSelected != 0, m_nPrimaryId == m_nFollowerId, or m_nSecondaryId == m_nFollowerId.
 * 3. Constructs a 16-byte CResRef (0x656be0) from m_sActiveResRef or m_sInactiveResRef and assigns it via CGuiTexture::SetResRef(&ref, 0) (0x526b70).
 * 4. After the loop, sets m_fSecondaryAlpha1 and m_fSecondaryAlpha2 to 1.0f if m_pActiveFollower != NULL && m_nSecondaryId >= 0, otherwise 0.3f.
 * 
 * Compiler Codegen Notes:
 * Using bool bActive with if (!bActive) reproduces the exact fallthrough-to-inactive / jump-to-active branch layout and distinct 16-byte CResRef stack slots at [esp+0x14] and [esp+0x24]. Writing direct float literal assignments in both if/else branches triggers MSVC 7.1's integer-register float-constant hoisting (mov eax, 0x3f800000 / 0x3e99999a) and tail-merging of both stores, while backing CResRef with int32_t[4] suppresses an unwanted /GS stack cookie.
 */

typedef int int32_t;

class CAssertHandler {
public:
    void Fail(int32_t nLine, const char* szFile, const char* szMsg);
};

class CAssertManager {
public:
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pHandler;
};

extern CAssertManager* g_pAssertManager;

struct CExoString12 {
    int32_t m_data[3];
};

class CResRef {
public:
    int32_t m_data[4];
    CResRef(const CExoString12& sName);
};

class CGuiTexture {
public:
    void SetResRef(const CResRef* pResRef, int32_t bFlag);
};

struct CFollowerPortraitData {
    CExoString12 m_sActiveResRef;
    CExoString12 m_sInactiveResRef;
    int32_t m_nFollowerId;
    int32_t m_bSelected;
};

struct CFollowerButtonEntry {
    unsigned char m_pad00[0x4C];
    CFollowerPortraitData* m_pData;
    unsigned char m_pad50[0x274];
};

struct CFollowerIconEntry {
    unsigned char m_pad00[0xF0];
    CGuiTexture m_Texture;
    unsigned char m_padF1[0xFF];
};

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pAssertManager->m_pHandler->Fail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CActiveFollowerState {
    unsigned char m_pad00[0x0C];
    int32_t m_nPrimaryId;
    int32_t m_nSecondaryId;
};

class CGuiFollowerPanel {
public:
    unsigned char m_pad00[0x2C4];
    CExoArrayList<CFollowerButtonEntry> m_aButtons;
    CExoArrayList<CFollowerIconEntry> m_aIcons;
    unsigned char m_pad2DC[0x664];
    float m_fSecondaryAlpha1;
    unsigned char m_pad944[0x1A8];
    float m_fSecondaryAlpha2;
    unsigned char m_padAF0[0x590];
    CActiveFollowerState* m_pActiveFollower;

    void RefreshPortraits();
};

void CGuiFollowerPanel::RefreshPortraits() {
    int32_t nCount = m_aButtons.m_nCount;
    for (int32_t i = 0; i < nCount; i++) {
        CFollowerPortraitData* pData = m_aButtons[i].m_pData;
        bool bActive = false;
        if (m_pActiveFollower != 0) {
            if (pData->m_bSelected != 0 ||
                m_pActiveFollower->m_nPrimaryId == pData->m_nFollowerId ||
                m_pActiveFollower->m_nSecondaryId == pData->m_nFollowerId) {
                bActive = true;
            }
        }
        if (!bActive) {
            CResRef inactiveRef(pData->m_sInactiveResRef);
            m_aIcons[i].m_Texture.SetResRef(&inactiveRef, 0);
        } else {
            CResRef activeRef(pData->m_sActiveResRef);
            m_aIcons[i].m_Texture.SetResRef(&activeRef, 0);
        }
    }
    if (m_pActiveFollower != 0 && m_pActiveFollower->m_nSecondaryId >= 0) {
        m_fSecondaryAlpha1 = 1.0f;
        m_fSecondaryAlpha2 = 1.0f;
    } else {
        m_fSecondaryAlpha1 = 0.3f;
        m_fSecondaryAlpha2 = 0.3f;
    }
}
