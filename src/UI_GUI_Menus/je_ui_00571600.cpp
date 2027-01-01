// Function: je_ui_00571600
// Address:  0x00571600 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:23:28.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571600
/*
 * Notes:
 * CPanelOptions::InitBackgroundSlides builds the three looping options-menu background slides. It loads 2DA table 0x93 through the global 2DA root, asserts on a missing table, seeds m_nCurrentSlide at +0x2054 from rand modulo row count, then for i in 0..2 reads column 1 as a texture name, constructs a 16-byte resource ref, binds it on slide i texture at +0xf0, advances the slide index modulo row count, and starts a fader at +0x54 with delays 2, then +3 and +1. Slide stride is 0x1f0 and the loop ends at edi==0x5d0. The C2DA object stores its table interface at +0x1c. Modders changing slide count must keep the 0x1f0 stride and the three-iteration bound.
 */

#include "je_common.h"

extern "C" int32_t rand();

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringId;

    CExoStringFull();
    ~CExoStringFull();
};

struct CResRef16 {
    uint32_t m_nData[4];

    CResRef16(const CExoStringFull& sName);
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DATableInterface {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int32_t GetNumRows();                                           // +0x8
    virtual void GetStringEntry(int32_t nRow, int32_t nCol, CExoStringFull* pOut); // +0xc
};

struct C2DAObject {
    uint8_t m_pad00[0x1c];
    C2DATableInterface m_table;
};

struct C2DAManager {
    C2DAObject* Get2DA(int32_t nTableId);
};

struct C2DARoot {
    C2DAManager* m_pManager;
};

extern C2DARoot* g_p2DARoot;

struct CGuiFader {
    void StartFade(float fStartAlpha, float fEndAlpha, float fStep, float fDuration, float fDelay, int32_t bLoop);
};

struct CGuiTexture {
    void SetTexture(const CResRef16& resRef, int32_t nFlags);
};

struct CSlideWidget {
    uint8_t m_pad00[0x54];
    CGuiFader m_fader;
    uint8_t m_pad55[0xf0 - 0x55];
    CGuiTexture m_texture;
    uint8_t m_padF1[0x1f0 - 0xf1];
};

struct CSlideArray {
    int32_t m_nCount;
    int32_t m_nCapacity;
    CSlideWidget* m_pElements;

    CSlideWidget& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPanelOptions {
public:
    uint8_t m_pad00[0x1c64];
    CSlideArray m_aSlides;
    uint8_t m_pad1C70[0x2054 - 0x1c70];
    int32_t m_nCurrentSlide;

    void InitBackgroundSlides();
};

void CPanelOptions::InitBackgroundSlides() {
    float fDelay = 2.0f;
    float fNext = 4.0f;

    C2DAManager* pMgr = g_p2DARoot->m_pManager;
    C2DAObject* pTableObj = pMgr->Get2DA(0x93);
    if (pTableObj == 0) {
        g_pExoBase->m_pDebug->Assert(0xb61, ".\\cpaneloptions.cpp", 0);
    }

    CExoStringFull sTextureName;
    C2DATableInterface* pTable = &pTableObj->m_table;
    int32_t nRows = pTable->GetNumRows();
    m_nCurrentSlide = rand() % nRows;

    for (int32_t i = 0; i < 3; ++i) {
        pTable->GetStringEntry(m_nCurrentSlide, 1, &sTextureName);
        CResRef16 resRef(sTextureName);
        CGuiTexture& tex = m_aSlides[i].m_texture;
        tex.SetTexture(resRef, 0);
        m_nCurrentSlide++;
        m_nCurrentSlide %= pTable->GetNumRows();
        m_aSlides[i].m_fader.StartFade(1.0f, 0.0f, 0.05f, 1.0f, fDelay, 0);
        fDelay = fNext + 3.0f;
        fNext = fDelay + 1.0f;
    }
}
