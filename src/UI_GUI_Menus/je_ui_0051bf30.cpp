// Function: je_ui_0051bf30
// Address:  0x0051bf30 (445 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:46:40.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bf30
/*
 * Notes:
 * CGuiLoadScreen::Render (UI_GUI_Menus.cpp) renders a full-screen background control (used for loading/splash screens) inside a dedicated GUI render frame and viewport.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiLoadScreen instance: +0x10 short m_nWidth, +0x12 short m_nHeight, +0x18 CExoString m_sBackgroundResRef (12 bytes), +0x24 CGuiControl* m_pBackgroundControl (allocated at size 0x1f0; contains CGuiBorderInfo m_border at +0xf0).
 * - fAlpha ([esp+0x104]): float alpha/fade parameter forwarded to CGuiControl::Render (vtable +0x2c).
 * 
 * Algorithm & Side Effects:
 * Begins a GUI render frame (0x5da2b0) and opens a viewport from (0, 0) to (m_nWidth, m_nHeight) with clear color (0, 0, 0), clear flag 0, and depth 1.0f (0x5da590). If BeginGuiViewport succeeds and m_pBackgroundControl is null, it lazily allocates a 0x1f0-byte CGuiControl and initializes it via vtable +0x70 with a full-screen CGuiRect, default CGuiTextInfo (0x38 bytes, CExoString at +0x00), and CGuiBorderInfo (0x58 bytes) using fill texture "800x600back", style 2, inner offset 1.0f, and white color (1, 1, 1). It then updates the border fill texture to m_sBackgroundResRef (0x526b70, force=0), renders the control, closes the viewport (0x5da890), and ends the frame (0x5da410).
 * 
 * Codegen:
 * Avoiding raw char[] arrays in local structs prevents a spurious /GS cookie, keeping the exact 0xf0 frame. Implicit CResRef conversions for "800x600back" and m_sBackgroundResRef reproduce exact temporary construction order and SEH states 0..1.
 */

struct Vector3 {
    float x, y, z;
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CGuiRect {
    int left;
    int top;
    int width;
    int height;
    CGuiRect(int l, int t, int w, int h) : left(l), top(t), width(w), height(h) {}
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocId;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    unsigned int m_nResRef[4];

    CResRef();
    CResRef(const char* pName);
    CResRef(const CExoString& sName);
};

class CGuiTextInfo {
public:
    CExoString m_sText;
    int m_nFields[11];

    CGuiTextInfo();
};

class CGuiBorderInfo {
public:
    int m_nFields[22];

    CGuiBorderInfo(
        const CResRef& resCorner,
        const CResRef& resEdge,
        const CResRef& resFill,
        int nFillStyle,
        int nDimension,
        float fInnerOffset,
        const Vector3& vColor,
        int bPulsing);

    void SetFillTexture(const CResRef& resFill, int bForce);
};

class CGuiControl {
public:
    int m_nPad004[59];
    CGuiBorderInfo m_border;
    int m_nPad148[42];

    CGuiControl();

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void Render(float fAlpha);
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void Init(const CGuiRect& rect, const CGuiTextInfo& textInfo, const CGuiBorderInfo& borderInfo);
};

void __cdecl BeginGuiFrame();
int __cdecl BeginGuiViewport(int x, int y, int w, int h, const Vector3& vClearColor, int bClear, float fDepth);
void __cdecl EndGuiViewport();
void __cdecl EndGuiFrame();

class CGuiLoadScreen {
public:
    int m_nPad00[4];
    short m_nWidth;
    short m_nHeight;
    int m_nPad14;
    CExoString m_sBackgroundResRef;
    CGuiControl* m_pBackgroundControl;

    void Render(float fAlpha);
};

void CGuiLoadScreen::Render(float fAlpha) {
    BeginGuiFrame();

    if (BeginGuiViewport(0, 0, m_nWidth, m_nHeight, Vector3(0.0f, 0.0f, 0.0f), 0, 1.0f)) {
        if (m_pBackgroundControl == 0) {
            m_pBackgroundControl = new CGuiControl();

            m_pBackgroundControl->Init(
                CGuiRect(0, 0, m_nWidth, m_nHeight),
                CGuiTextInfo(),
                CGuiBorderInfo(CResRef(), CResRef(), "800x600back", 2, 0, 1.0f, Vector3(1.0f, 1.0f, 1.0f), 0));
        }

        m_pBackgroundControl->m_border.SetFillTexture(m_sBackgroundResRef, 0);
        m_pBackgroundControl->Render(fAlpha);
        EndGuiViewport();
    }

    EndGuiFrame();
}
