// Function: je_crt_0057da90
// Address:  0x0057da90 (1342 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:55:44.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057da90
/*
 * Notes:
 * GuiHudMeterPanel inherits from GuiPanelBase (0xd4 bytes) and embeds eight 0x1f0-byte GuiCtrl controls (+0xd4, +0x2c4, +0x4b4, +0x6a4, +0x894, +0x1334, +0x1524, +0x1714), four 0x22c-byte GuiBar controls (+0xa84, +0xcb0, +0xedc, +0x1108), two double-precision timing/scale fields at +0x1910 and +0x1920, and a 0x10-byte CListHelper at +0x1928. It hides the panel initially, sets state fields (+0x1938 = 1, +0x193c = -2), loads its layout ResRef, and binds all 12 controls. Five overlay controls (+0x4b4, +0x6a4, +0x894, +0x1524, +0x1714) have their embedded sub-color component (+0x54) initialized to (0, 0, 1.0f, 0, 0, 0) and their bounding rects synchronized to the corresponding GuiBar rects (+0xa88, +0xcb4, +0x110c). It clears flag bit 0x20 on bar controls +0xa84, +0xcb0, and +0x1108, calls UpdateBars(), copies bar +0xcb0 rect onto bar +0xedc, brings +0xedc to front when its visibility bit (0x01 at +0xf14) is set, hides control +0x2c4 via SetHidden() (clearing bit 0x02 at +0x2fc), and caches the initial width of bar +0xa84 (+0xa90) into m_1904 (+0x1904). Modders resizing HUD health/chi/focus bars in the GUI layout automatically propagate dimensions to all five overlay controls and to the cached reference width.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(const char* sz);
    ~CExoString();
};

struct CResRef {
    uint32_t m_resRef[4];
    CResRef(const char* sz);
};

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct GuiSubColor {
    void SetParams(float a, float b, float c, float d, float e, float f);
};

struct GuiCtrl {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    GuiRect m_rect;
    uint8_t m_pad0[0x38 - 0x14];
    uint32_t m_flags;
    void SetHidden() { m_flags &= ~2u; }
    uint8_t m_pad1[0x54 - 0x3c];
    GuiSubColor m_sub;
    uint8_t m_pad2[0x1f0 - 0x55];
    GuiCtrl();
    ~GuiCtrl();
};

struct GuiBar {
    virtual void Slot00();
    virtual void SetRect(const GuiRect* pRect);
    GuiRect m_rect;
    uint8_t m_pad0[0x38 - 0x14];
    uint32_t m_flags;
    void SetHidden() { m_flags &= ~2u; }
    uint8_t m_pad1[0x1dc - 0x3c];
    uint32_t m_barFlags;
    uint8_t m_pad2[0x22c - 0x1e0];
    GuiBar();
    ~GuiBar();
};

struct CListHelper {
    uint8_t m_data[0x10];
    CListHelper();
};

struct GuiManager {};

struct GuiPanelBase {
    uint8_t m_data[0xd0];
    GuiPanelBase(GuiManager* pMgr);
    virtual ~GuiPanelBase();
    void SetVisible(int32_t bVis);
    void LoadLayout(const CResRef& res);
    void BindControl(void* pCtrl, const CExoString& name, int32_t bFlag);
    void BringToFront(void* pCtrl);
};

struct GuiHudMeterPanel : public GuiPanelBase {
    GuiCtrl m_c0;
    GuiCtrl m_c1;
    GuiCtrl m_c2;
    GuiCtrl m_c3;
    GuiCtrl m_c4;
    GuiBar m_b0;
    GuiBar m_b1;
    GuiBar m_b2;
    GuiBar m_b3;
    GuiCtrl m_c5;
    GuiCtrl m_c6;
    GuiCtrl m_c7;
    int32_t m_1904;
    int32_t m_1908;
    int32_t m_190c;
    double m_1910;
    int32_t m_1918;
    double m_1920;
    CListHelper m_1928;
    int32_t m_1938;
    int32_t m_193c;

    void UpdateBars();
    GuiHudMeterPanel(GuiManager* pMgr);
};

GuiHudMeterPanel::GuiHudMeterPanel(GuiManager* pMgr)
    : GuiPanelBase(pMgr),
      m_1908(1),
      m_190c(0),
      m_1910(1.0),
      m_1918(0),
      m_1920(2.0)
{
    SetVisible(0);
    m_1938 = 1;
    LoadLayout("layout");
    m_193c = -2;

    BindControl(&m_c5, "c0", 1);
    BindControl(&m_c0, "c1", 1);
    BindControl(&m_c1, "c2", 1);
    BindControl(&m_b0, "c3", 1);
    BindControl(&m_b1, "c4", 1);
    BindControl(&m_b2, "c5", 1);
    BindControl(&m_b3, "c6", 1);
    BindControl(&m_c6, "c7", 1);
    BindControl(&m_c7, "c8", 1);
    BindControl(&m_c2, "c9", 1);
    BindControl(&m_c3, "c10", 1);
    BindControl(&m_c4, "c11", 1);

    m_c2.m_sub.SetParams(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_c2.SetRect(&m_b0.m_rect);

    m_c3.m_sub.SetParams(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_c3.SetRect(&m_b1.m_rect);

    m_c4.m_sub.SetParams(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_c4.SetRect(&m_b3.m_rect);

    m_c6.m_sub.SetParams(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_c6.SetRect(&m_b0.m_rect);

    m_c7.m_sub.SetParams(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    m_c7.SetRect(&m_b1.m_rect);

    m_b0.m_barFlags &= ~0x20u;
    m_b1.m_barFlags &= ~0x20u;
    m_b3.m_barFlags &= ~0x20u;

    UpdateBars();

    GuiRect rc = m_b1.m_rect;
    m_b2.SetRect(&rc);

    if (m_b2.m_flags & 1) {
        BringToFront(&m_b2);
    }

    m_c1.SetHidden();
    m_1904 = m_b0.m_rect.w;
}
