// Function: je_crt_00520b30
// Address:  0x00520b30 (355 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:07:13.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520b30
/*
 * Notes:
 * CGuiSlider::Load deserializes a GUI slider widget from a GFF layout structure, loading its border/highlight/thumb visual sub-elements, reading and clamping its range/value fields, and delegating base control properties to CGuiControl::Load.
 * 
 * Parameters & Key Offsets:
 * - this (ECX / ESI): CGuiSlider* derived from CGuiControl.
 *   - +0x04: CGuiExtent m_cExtent (passed to virtual SetExtent at vtable +0x4).
 *   - +0xa8: int m_nMaxValue (maximum slider value).
 *   - +0xac: int m_nCurValue (current slider value).
 *   - +0xbc: CGuiBorder m_cBorder (size 0xc4).
 *   - +0x180: CGuiBorder m_cHilight (size 0xc4).
 *   - +0x244: CGuiBorder m_cThumb (size 0xc4).
 * - pRes ([esp+4]): CResGFF* resource reader.
 * - pStruct ([esp+8]): CResStruct* GFF struct node for this slider control.
 * 
 * Behavior & Side Effects:
 * 1. Invokes virtual Load(pRes, pStruct, name) (vtable +0x10) on m_cBorder ("BORDER"), m_cHilight ("HILIGHT"), and m_cThumb ("THUMB").
 * 2. Reads "MAXVALUE" (default 0). If the value differs from m_nMaxValue and is non-negative, updates m_nMaxValue and calls virtual SetExtent(&m_cExtent) to refresh thumb geometry.
 * 3. Reads "CURVALUE" (default 0), clamps it to [0, m_nMaxValue], stores it in m_nCurValue, and calls virtual SetExtent(&m_cExtent).
 * 4. Calls CGuiControl::Load(pRes, pStruct) to load common control attributes.
 * 
 * Compiler Codegen Notes:
 * - Implicit CExoString temporaries for "BORDER", "HILIGHT", and "THUMB" create /EHsc unwind states 0, 1, and 2 across a 0x1c-byte local frame (4-byte bSuccess plus two 12-byte CExoString temp slots, with "BORDER" and "HILIGHT" reusing the first slot).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString(const char* sSource);
    ~CExoString();
};

struct CResStruct {
    int m_nStructIndex;
};

class CResGFF {
public:
    int ReadFieldINT(CResStruct* pStruct, char* szFieldID, int& bSuccess, int nDefault);
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiBorder {
public:
    virtual ~CGuiBorder();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void Load(CResGFF* pRes, CResStruct* pStruct, const CExoString& sFieldName);

    unsigned char m_pad04[0xc0];
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void SetExtent(const CGuiExtent* pExtent);

    CGuiExtent m_cExtent;
    unsigned char m_pad14[0x94];

    void Load(CResGFF* pRes, CResStruct* pStruct);
};

class CGuiSlider : public CGuiControl {
public:
    int m_nMaxValue;
    int m_nCurValue;
    unsigned char m_padB0[0x0c];
    CGuiBorder m_cBorder;
    CGuiBorder m_cHilight;
    CGuiBorder m_cThumb;

    void Load(CResGFF* pRes, CResStruct* pStruct);
};

void CGuiSlider::Load(CResGFF* pRes, CResStruct* pStruct) {
    m_cBorder.Load(pRes, pStruct, "BORDER");
    m_cHilight.Load(pRes, pStruct, "HILIGHT");
    m_cThumb.Load(pRes, pStruct, "THUMB");

    int bSuccess;
    int nMaxValue = pRes->ReadFieldINT(pStruct, "MAXVALUE", bSuccess, 0);
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0) {
        m_nMaxValue = nMaxValue;
        SetExtent(&m_cExtent);
    }

    int nCurValue = pRes->ReadFieldINT(pStruct, "CURVALUE", bSuccess, 0);
    if (nCurValue < 0) {
        nCurValue = 0;
    } else if (nCurValue > m_nMaxValue) {
        nCurValue = m_nMaxValue;
    }
    m_nCurValue = nCurValue;
    SetExtent(&m_cExtent);

    CGuiControl::Load(pRes, pStruct);
}
