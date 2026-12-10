// Function: je_game_00516880
// Address:  0x00516880 (868 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:00:07.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00516880
/*
 * Notes:
 * CPanelAreaMap::CPanelAreaMap(CGuiManager* pManager) constructs and initializes the in-game area map overlay panel ("areamap" layout), binding the map image label, point-of-interest list box, player directional arrow icon, and 16 waypoint marker icons.
 * 
 * Class layout and subobject construction (SEH states 0..4):
 * - Base CGuiPanelBase (0xd4 bytes, state 0, vtable set to CPanelAreaMap).
 * - +0x0d4 (0x1f0 bytes, state 1): CGuiLabel m_lblMapImage (m_nControlFlags at +0x38, embedded CGuiImageSurface at +0xf0, m_bStretchImage at +0x158).
 * - +0x2c4 (0x54c bytes, state 2): CGuiListBox m_lbPoints.
 * - +0x810 (0x98 bytes, state 3): CGuiMapIcon m_iconArrow.
 * - +0x8a8: int m_nPointCount = 0.
 * - +0x8ac (16 * 0x98 = 0x980 bytes, state 4): CGuiMapIcon m_aIconPoints[16], constructed via __ehvec_ctor.
 * - +0x122c: CArea* m_pArea; +0x1230: controlled creature pointer; +0x1290: int m_nSelectedPoint = 0; +0x1294: m_nMapWidth; +0x1298: m_nMapHeight.
 * 
 * Algorithm and side effects:
 * 1. Initializes two 44-byte CGuiBorder descriptors on the stack using "maparrow" and "mappoint" textures (mode 0x12, alpha 1.0f, RGB 1.0f/1.0f/1.0f).
 * 2. Loads the "areamap" GUI layout, registers close-event handlers (0x6 and 0x7), binds "LabelMapImage" and "ListBoxPoints" (EH states 5 and 6), and finalizes layout.
 * 3. Fetches the controlled creature and active CArea from g_pClientExoApp->m_pInternal, queries GetMapImageWidth(), GetMapImageHeight(), and GetMapImage() (each asserting m_pStatic != NULL at carea.h lines 0x140/0x13f/0x13e), and applies the area map texture with stretch and flag 0x2 enabled.
 * 4. Assigns a 16x16 icon rectangle and the arrow/point borders to m_iconArrow and all 16 entries of m_aIconPoints, resets m_nSelectedPoint to 0, and invokes UpdateMap(1).
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /GS /EHsc):
 * - The 44-byte stack CGuiBorder buffers trigger /GS security cookies and sit directly beneath _$ArrayPad; scoping the three CResRef locals lets them share [esp+0x2c] (sub esp, 0x8c).
 * - Calling inline SetControlFlag(0x2) on m_lblMapImage keeps edi live as &m_lblMapImage through the area queries, placing m_pArea in ebp.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CResRefLocal {
public:
    int m_nData[4];
    CResRefLocal(const char* szName);
};

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal(const char* szText);
    ~CExoStringLocal();
};

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

struct SGuiColor {
    float r;
    float g;
    float b;

    SGuiColor(float fr, float fg, float fb) : r(fr), g(fg), b(fb) {}
};

class CGuiBorder {
public:
    char m_szData[44];

    void Init(
        const CResRefLocal& resTex,
        int nParam2,
        int nParam3,
        int nParam4,
        int nFlags,
        float fAlpha,
        const SGuiColor& vColor);
};

class CGuiImageSurface {
public:
    void SetTexture(const CResRefLocal& resTex, int nFlags);
};

class CGuiControl {
public:
    typedef void (*EventCallback)(void*, void*);
    int m_nPad00[14];
    uint32_t m_nControlFlags;

    void SetControlFlag(uint32_t nFlag) { m_nControlFlags |= nFlag; }
};

class CGuiLabel : public CGuiControl {
public:
    int m_nPad3C[45];
    CGuiImageSurface m_surface;
    int m_nPadF4[25];
    uint8_t m_bStretchImage;
    uint8_t m_nPad159[3];
    int m_nPad15C[37];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox {
public:
    int m_nPad00[339];
    CGuiListBox();
    ~CGuiListBox();
};

class CGuiMapIcon {
public:
    int m_nPad00[38];
    CGuiMapIcon();
    ~CGuiMapIcon();

    void SetIconBorder(const SGuiRect& rc, const CGuiBorder& border);
};

class CAreaStatic {
public:
    int m_nPad00[74];
    CResRefLocal m_resMapImage;
    int m_nMapImageHeight;
    int m_nMapImageWidth;
};

class CArea {
public:
    int m_nPad00[7];
    CAreaStatic* m_pStatic;

    int GetMapImageWidth() {
        if (m_pStatic == 0) {
            g_pExoBase->m_pDebug->Assert(0x140, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetMapImageWidth() Static INT NULL");
        }
        return m_pStatic->m_nMapImageWidth;
    }

    int GetMapImageHeight() {
        if (m_pStatic == 0) {
            g_pExoBase->m_pDebug->Assert(0x13f, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetMapImageHeight() Static INT NULL");
        }
        return m_pStatic->m_nMapImageHeight;
    }

    CResRefLocal& GetMapImage() {
        if (m_pStatic == 0) {
            g_pExoBase->m_pDebug->Assert(0x13e, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetMapImage() Static CResObject NULL");
        }
        return m_pStatic->m_resMapImage;
    }
};

class CClientExoAppInternal {
public:
    void* GetControlledCreature();
    CArea* GetCurrentArea();
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiManager;

class CGuiPanelBase {
public:
    int m_nPad04[52];

    CGuiPanelBase(CGuiManager* pManager);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRefLocal& resLayout);
    void RegisterPanelEvent(int nEventId, void* pTarget, CGuiControl::EventCallback pfnCallback);
    void BindControl(void* pControl, const CExoStringLocal& sName, int bRequired);
    void FinalizeLayout();
};

class CPanelAreaMap : public CGuiPanelBase {
public:
    CGuiLabel m_lblMapImage;
    CGuiListBox m_lbPoints;
    CGuiMapIcon m_iconArrow;
    int m_nPointCount;
    CGuiMapIcon m_aIconPoints[16];
    CArea* m_pArea;
    void* m_pPlayer;
    int m_nPad1234[23];
    int m_nSelectedPoint;
    int m_nMapWidth;
    int m_nMapHeight;

    CPanelAreaMap(CGuiManager* pManager);
    virtual ~CPanelAreaMap();

    void UpdateMap(int bFullRefresh);
    static void OnCloseEvent(void*, void*);
};

CPanelAreaMap::CPanelAreaMap(CGuiManager* pManager)
    : CGuiPanelBase(pManager),
      m_lblMapImage(),
      m_lbPoints(),
      m_iconArrow()
{
    SGuiRect rc;
    rc.m_nBottom = 0;
    rc.m_nRight = 0;
    rc.m_nTop = 0;
    rc.m_nLeft = 0;

    CGuiBorder borderArrow;
    CGuiBorder borderPoint;

    {
        CResRefLocal res("maparrow");
        borderArrow.Init(res, 0, 0, 0, 0x12, 1.0f, SGuiColor(1.0f, 1.0f, 1.0f));
    }
    {
        CResRefLocal res("mappoint");
        borderPoint.Init(res, 0, 0, 0, 0x12, 1.0f, SGuiColor(1.0f, 1.0f, 1.0f));
    }

    m_nPointCount = 0;

    {
        CResRefLocal res("areamap");
        LoadLayout(res);
    }

    RegisterPanelEvent(0x6, this, OnCloseEvent);
    RegisterPanelEvent(0x7, this, OnCloseEvent);

    {
        CExoStringLocal sName("LabelMapImage");
        BindControl(&m_lblMapImage, sName, 1);
    }
    {
        CExoStringLocal sName("ListBoxPoints");
        BindControl(&m_lbPoints, sName, 1);
    }

    FinalizeLayout();

    m_pPlayer = g_pClientExoApp->m_pInternal->GetControlledCreature();
    m_pArea = g_pClientExoApp->m_pInternal->GetCurrentArea();

    m_nMapWidth = m_pArea->GetMapImageWidth();
    m_nMapHeight = m_pArea->GetMapImageHeight();
    m_lblMapImage.m_surface.SetTexture(m_pArea->GetMapImage(), 0);

    m_lblMapImage.SetControlFlag(0x2);
    m_lblMapImage.m_bStretchImage = 1;

    rc.m_nBottom = 16;
    rc.m_nRight = 16;
    m_iconArrow.SetIconBorder(rc, borderArrow);

    rc.m_nBottom = 16;
    rc.m_nRight = 16;
    for (int i = 0; i < 16; ++i) {
        m_aIconPoints[i].SetIconBorder(rc, borderPoint);
    }

    m_nSelectedPoint = 0;
    UpdateMap(1);
}
