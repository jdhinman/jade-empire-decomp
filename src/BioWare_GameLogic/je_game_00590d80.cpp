// Function: je_game_00590d80
// Address:  0x00590d80 (994 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:44:29.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00590d80
/*
 * Notes:
 * CPanelMiniGameSpecials::CPanelMiniGameSpecials (VA 0x00590D80, 994 bytes, BioWare_GameLogic.cpp) constructs the shooting mini-game specials HUD overlay panel, loading its layout resource ("lti_mgspecials") and binding its special-slot labels, name label, and optional high-score/score labels.
 * 
 * Parameters and key structures:
 * - __thiscall constructor taking void* pParent (ret 0x4, returns this in EAX); inherits from CGuiPanelBase (size 0xD4, constructed via 0x0051D150) and installs vtable 0x00701DF8.
 * - Embedded CGuiLabel members (each 0x1F0 bytes, ctor 0x00513D20, dtor 0x00513DF0): m_arrSpecials[3] at +0xD4..+0x6A3 (constructed via __ehvec_ctor 0x006B2876), m_lblName (+0x6A4), m_lblHigh (+0x894), m_lblHighS (+0xA84), m_lblScoreH (+0xC74), m_lblScoreHS (+0xE64), m_lblScore (+0x1054), m_lblScoreS (+0x1244).
 * - Additional members: m_arrSavedRects[3] (3 x 16-byte CGuiRect at +0x1434..+0x1463, zero-initialized backwards per rect), m_arrSpecialIds[3] (+0x1464..+0x146F), m_nSelectedIndex (+0x147C = -1), m_nActiveState (+0x1480 = 0), and m_nHighlightIndex (+0x1484 = -1).
 * 
 * Algorithm and side effects:
 * 1. Initializes local char szLabelName[14] = "LabelSpecial0" (triggers /GS stack cookie) and loads layout "lti_mgspecials" via scoped CResRefLocal + LoadLayout (0x0051B970).
 * 2. Loops i = 0..2: updates szLabelName[12] = '0' + i, binds m_arrSpecials[i] via BindControl (0x0051D3D0), copies its 16-byte rect (+0x04) into m_arrSavedRects[i], records m_arrSpecialIds[i] = i, and for i != 0 dims the inactive slot via m_Anim.SetColorRamp (0x0052A640) with (GetAlpha(), 0.4f, -0.1f, 0.2f, 0, 1).
 * 3. Binds "LabelName". If g_pApp->GetObjectMgr()->m_pWorld (+0xA0 -> +0x120) is non-null and its byte flag m_bShowScores (+0x2AAE0) is non-zero, binds "LabelHigh", "LabelHighS", "LabelScoreH", "LabelScoreHS", "LabelScore", and "LabelScoreS".
 * 4. Initializes state indices (-1, 0, -1) and calls OnInitialize (0x0051D390).
 * 
 * Compiler codegen details:
 * - Uses scalar int fields in CResRefLocal so /GS does not sort the scoped resLayout buffer next to _$ArrayPad, allowing it to share esp+0x10 with the CExoStringLocal temporaries (exact sub esp, 0x30). Inline CAppGlobal::GetObjectMgr() aligns the scratch-register round-robin phase across the six score BindControl calls.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();
};

class CResRefLocal {
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;
    CResRefLocal(const char* szResRef);
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;

    CGuiRect() {
        m_nBottom = 0;
        m_nRight = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiAnim {
public:
    void SetColorRamp(float fStart, float fEnd, float fRate, float fDuration, int nMode, int bFlag);
};

class CGuiLabel {
public:
    int m_nVtable;
    CGuiRect m_Rect;
    int m_nPad14[16];
    CGuiAnim m_Anim;
    int m_nPad58[41];
    float m_fAlpha;
    int m_nPad100[60];

    CGuiLabel();
    ~CGuiLabel();

    float GetAlpha() const { return m_fAlpha; }
};

class CGuiPanelBase {
public:
    int m_nPad04[52];

    CGuiPanelBase(void* pParent);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRefLocal* pResRef);
    void BindControl(CGuiLabel* pCtrl, const CExoStringLocal& sName, int bFlag);
    void OnInitialize();
};

class CMiniGameWorld {
public:
    int m_nPad00[43704];
    unsigned char m_bShowScores;
};

class CObjectManager {
public:
    int m_nPad00[72];
    CMiniGameWorld* m_pWorld;
};

class CAppGlobal {
public:
    int m_nPad00[40];
    CObjectManager* m_pObjectMgr;
    CObjectManager* GetObjectMgr() const { return m_pObjectMgr; }
};

extern CAppGlobal* g_pApp;

class CPanelMiniGameSpecials : public CGuiPanelBase {
public:
    CGuiLabel m_arrSpecials[3];
    CGuiLabel m_lblName;
    CGuiLabel m_lblHigh;
    CGuiLabel m_lblHighS;
    CGuiLabel m_lblScoreH;
    CGuiLabel m_lblScoreHS;
    CGuiLabel m_lblScore;
    CGuiLabel m_lblScoreS;
    CGuiRect m_arrSavedRects[3];
    int m_arrSpecialIds[3];
    int m_nPad1470[3];
    int m_nSelectedIndex;
    int m_nActiveState;
    int m_nHighlightIndex;

    CPanelMiniGameSpecials(void* pParent);
    virtual ~CPanelMiniGameSpecials();
};

CPanelMiniGameSpecials::CPanelMiniGameSpecials(void* pParent)
    : CGuiPanelBase(pParent)
{
    char szLabelName[14] = "LabelSpecial0";
    {
        CResRefLocal resLayout("lti_mgspecials");
        LoadLayout(&resLayout);
    }

    for (int i = 0; i < 3; i++) {
        szLabelName[12] = (char)('0' + i);
        BindControl(&m_arrSpecials[i], szLabelName, 1);
        m_arrSavedRects[i] = m_arrSpecials[i].m_Rect;
        m_arrSpecialIds[i] = i;
        if (i != 0) {
            m_arrSpecials[i].m_Anim.SetColorRamp(m_arrSpecials[i].GetAlpha(), 0.4f, -0.1f, 0.2f, 0, 1);
        }
    }

    BindControl(&m_lblName, "LabelName", 1);

    CMiniGameWorld* pWorld = g_pApp->GetObjectMgr()->m_pWorld;
    if (pWorld != 0 && pWorld->m_bShowScores != 0) {
        BindControl(&m_lblHigh, "LabelHigh", 1);
        BindControl(&m_lblHighS, "LabelHighS", 1);
        BindControl(&m_lblScoreH, "LabelScoreH", 1);
        BindControl(&m_lblScoreHS, "LabelScoreHS", 1);
        BindControl(&m_lblScore, "LabelScore", 1);
        BindControl(&m_lblScoreS, "LabelScoreS", 1);
    }

    m_nSelectedIndex = -1;
    m_nActiveState = 0;
    m_nHighlightIndex = -1;
    OnInitialize();
}
