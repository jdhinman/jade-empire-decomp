// Function: je_ui_00529b70
// Address:  0x00529b70 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:52:03.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00529b70
/*
 * Notes:
 * CGuiTextWidget::InitializeTextSurface recreates and configures the underlying CTextRenderSurface for a GUI text widget from a bounding rectangle (pRect) and text style descriptor (pStyle). Key offsets on CGuiTextWidget are m_Rect (+0x04, 16-byte SGuiRect), m_pSurface (+0x58), and m_Style (+0x5c); STextStyle holds m_sText (+0x00, CExoString), m_FontResRef (+0x10, 16-byte CResRef), m_aColor (+0x20), and m_nAlignFlags (+0x30).
 * 
 * If m_pSurface is non-null, it is destroyed via its virtual deleting destructor. The method extracts pStyle->m_FontResRef into a 17-byte stack buffer (char szFont[17], sized for a 16-character CResRef plus null terminator, triggering MSVC's /GS security cookie and a 0x18-byte stack frame), constructs a new surface via CreateTextRenderSurface(pStyle->m_sText.CStr(), szFont, pStyle->m_aColor), copies the style via m_Style.CopyFrom(pStyle), and copies *pRect into m_Rect. If m_pSurface is non-null, it applies position (virtual slot 27 at +0x6c), dimensions (virtual slot 31 at +0x7c), and alignment (pStyle->m_nAlignFlags & 0x3f via virtual slot 8 at +0x20), and if m_pSurface, m_Rect.m_nHeight, and m_Rect.m_nWidth are all nonzero, triggers RefreshLayout(-1) via virtual slot 20 (+0x50).
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CExoStringStub {
    char* m_sString;
    unsigned int m_nBufferLength;
    const char* CStr() const;
};

struct CResRefStub {
    unsigned char m_aData[16];
    void CopyToCString(char* pOut) const;
};

struct STextStyle {
    CExoStringStub m_sText;
    unsigned char m_pad08[0x8];
    CResRefStub m_FontResRef;
    unsigned char m_aColor[0x10];
    unsigned char m_nAlignFlags;
};

class CTextRenderSurface {
public:
    virtual ~CTextRenderSurface();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7();
    virtual void SetAlignment(unsigned char nAlign);
    virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19();
    virtual void RefreshLayout(int nMaxLines);
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26();
    virtual void SetPosition(int nLeft, int nTop);
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual void SetDimensions(int nWidth, int nHeight);
};

extern CTextRenderSurface* CreateTextRenderSurface(const char* pText, const char* pFont, const void* pColor);

class CGuiTextStyleCopy {
public:
    void CopyFrom(const STextStyle* pStyle);
};

class CGuiTextWidget {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Rect;
    unsigned char m_pad14[0x44];
    CTextRenderSurface* m_pSurface;
    CGuiTextStyleCopy m_Style;

    void InitializeTextSurface(const SGuiRect* pRect, const STextStyle* pStyle);
};

void CGuiTextWidget::InitializeTextSurface(const SGuiRect* pRect, const STextStyle* pStyle) {
    if (m_pSurface) {
        delete m_pSurface;
    }

    char szFont[17];
    pStyle->m_FontResRef.CopyToCString(szFont);
    m_pSurface = CreateTextRenderSurface(pStyle->m_sText.CStr(), szFont, pStyle->m_aColor);
    m_Style.CopyFrom(pStyle);

    m_Rect = *pRect;

    if (m_pSurface) {
        m_pSurface->SetPosition(m_Rect.m_nLeft, m_Rect.m_nTop);
        m_pSurface->SetDimensions(m_Rect.m_nWidth, m_Rect.m_nHeight);
        m_pSurface->SetAlignment(pStyle->m_nAlignFlags & 0x3f);
        if (m_pSurface && m_Rect.m_nHeight && m_Rect.m_nWidth) {
            m_pSurface->RefreshLayout(-1);
        }
    }
}
