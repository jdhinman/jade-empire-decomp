// Function: je_ui_0051fe90
// Address:  0x0051fe90 (459 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:57:54.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fe90
/*
 * Notes:
 * CGuiScrollBar::Load deserializes a GUI scroll bar control from a GFF resource struct (CResGFF* pGFF, CResStruct* pStruct) in the Aurora UI subsystem.
 * 
 * Control layout and fields:
 * - +0x004 (16 B): CGuiExtent m_extent passed to virtual SetExtent (vtable slot 1) whenever scroll metrics change.
 * - +0x098: int m_nMaxValue (GFF "MAXVALUE"); ignored if unchanged or negative; clears bit 1 of +0xb0 and refreshes extent.
 * - +0x09c: int m_nCurValue (GFF "CURVALUE"); clamped to [0, m_nMaxValue] and triggers SetExtent.
 * - +0x0a0: int m_nVisibleValue (GFF "VISIBLEVALUE"); if changed, negative values or zero when m_nMaxValue != 0 fall back to 1; triggers SetExtent.
 * - +0x0b0: bitfield flags — bit 0 (m_bDrawMode) loaded from GFF BYTE "DRAWMODE", bit 1 (m_bCached) cleared on max-value updates.
 * - +0x0b4, +0x178, +0x210: embedded sub-elements for BORDER, THUMB, and DIR, loaded via virtual slot 4 (+0x10) with implicit CExoString(const char*) temporaries.
 * 
 * Finally delegates to base CGuiControl::Load(pGFF, pStruct). In MSVC 7.1, passing string literals implicitly to const CExoString& preserves the exact lea/push stack-slot addressing (reusing the 12-byte CExoString slot for BORDER and DIR, with a second slot for THUMB) and 3-state EH frame, while bitfield writes emit the exact xor/and/xor mask sequence.
 */

class CResStruct;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szStr);
    ~CExoString();
};

class CResGFF {
public:
    int ReadFieldINT(CResStruct* pStruct, char* szLabel, int& bSuccess, int nDefault);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, char* szLabel, int& bSuccess, unsigned char nDefault);
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiSubElement {
public:
    virtual ~CGuiSubElement();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void Load(CResGFF* pGFF, CResStruct* pStruct, const CExoString& sTag);
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void SetExtent(CGuiExtent* pExtent);

    CGuiExtent m_extent;            // 0x004
    unsigned char m_pad14[0x84];    // 0x014..0x097

    void Load(CResGFF* pGFF, CResStruct* pStruct);
};

class CGuiScrollBar : public CGuiControl {
public:
    int m_nMaxValue;                // 0x098
    int m_nCurValue;                // 0x09c
    int m_nVisibleValue;            // 0x0a0
    unsigned char m_padA4[0x0c];    // 0x0a4..0x0af
    unsigned int m_bDrawMode : 1;   // 0x0b0 bit 0
    unsigned int m_bCached : 1;     // 0x0b0 bit 1
    CGuiSubElement m_border;        // 0x0b4
    unsigned char m_padB8[0xc0];    // 0x0b8..0x177
    CGuiSubElement m_thumb;         // 0x178
    unsigned char m_pad17C[0x94];   // 0x17c..0x20f
    CGuiSubElement m_dir;           // 0x210

    void Load(CResGFF* pGFF, CResStruct* pStruct);
};

void CGuiScrollBar::Load(CResGFF* pGFF, CResStruct* pStruct) {
    int bSuccess;

    m_border.Load(pGFF, pStruct, "BORDER");
    m_dir.Load(pGFF, pStruct, "DIR");
    m_thumb.Load(pGFF, pStruct, "THUMB");

    int nMaxValue = pGFF->ReadFieldINT(pStruct, "MAXVALUE", bSuccess, 0);
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0) {
        m_bCached = 0;
        m_nMaxValue = nMaxValue;
        SetExtent(&m_extent);
    }

    int nCurValue = pGFF->ReadFieldINT(pStruct, "CURVALUE", bSuccess, 0);
    if (nCurValue < 0) {
        nCurValue = 0;
    } else if (nCurValue > m_nMaxValue) {
        nCurValue = m_nMaxValue;
    }
    m_nCurValue = nCurValue;
    SetExtent(&m_extent);

    int nVisibleValue = pGFF->ReadFieldINT(pStruct, "VISIBLEVALUE", bSuccess, 0);
    if (m_nVisibleValue != nVisibleValue) {
        if (nVisibleValue < 0 || (nVisibleValue == 0 && m_nMaxValue != 0)) {
            m_nVisibleValue = 1;
        } else {
            m_nVisibleValue = nVisibleValue;
        }
    }
    SetExtent(&m_extent);

    m_bDrawMode = pGFF->ReadFieldBYTE(pStruct, "DRAWMODE", bSuccess, 0);
    CGuiControl::Load(pGFF, pStruct);
}
