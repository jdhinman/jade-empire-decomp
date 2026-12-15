// Function: je_crt_00520ca0
// Address:  0x00520ca0 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:28:19.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520ca0
/*
 * Notes:
 * CGuiProgressBar::Load(CResGFF* pRes, CResStruct* pStruct) deserializes a GUI progress bar control from a BioWare Aurora GFF struct (GUI resource) and delegates base-class loading to CGuiControl::Load.
 * 
 * Layout & Parameters:
 * - `this` (ECX): CGuiProgressBar inheriting CGuiControl, with `m_rcExtent` at +0x04, `m_nMaxValue` (int) at +0x98, `m_nCurValue` (int) at +0x9c, `m_bStartFromLeft` (1-bit unsigned bitfield) at +0xa0, `m_Border` (CGuiBorder, 0xc4 bytes) at +0xa4, and `m_Progress` (CGuiBorder) at +0x168.
 * - `pRes` ([esp+0x38]) and `pStruct` ([esp+0x3c]): GFF resource reader and active struct node.
 * 
 * Algorithm & Side Effects:
 * 1. Loads the outer `BORDER` and inner `PROGRESS` sub-elements via virtual `CGuiBorder::Load` (vtable +0x10), each passed a scoped 12-byte `CExoString` constructed from the literal tag.
 * 2. Reads `MAXVALUE` (default 0); if changed and non-negative, stores `m_nMaxValue` and invokes vtable +0x04 (`UpdateExtent(&m_rcExtent)`).
 * 3. Reads `CURVALUE` (default 0), clamps it to `[0, m_nMaxValue]`, and if changed stores `m_nCurValue` and invokes vtable +0x6c (`UpdateProgressExtent(&m_rcExtent, 0)`).
 * 4. Reads `STARTFROMLEFT` (BYTE, default 1) into an unsigned 32-bit value; if it differs from bit 0 of offset +0xa0, updates `m_bStartFromLeft` and calls vtable +0x04.
 * 5. Calls `CGuiControl::Load(pRes, pStruct)` to load common control properties.
 * 
 * Codegen Notes:
 * Scoped `CExoString` locals (12 bytes each: `m_sString`, `m_nBufferLength`, `m_nAllocatorId`) produce the exact 0x1c local frame, EH states 0/1, and `lea edx, [esp+0x10]; push edx` address passing instead of forwarding constructor EAX. Promoting `ReadFieldBYTE` to `unsigned int` matches the `movzx ecx, al` bitfield compare-and-mask sequence.
 */

struct CResStruct;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString(const char* szSource);
    ~CExoString();
};

class CResGFF {
public:
    unsigned char ReadFieldBYTE(CResStruct* pStruct, char* szFieldID, int& bSuccess, unsigned char nDefault);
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
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void Load(CResGFF* pRes, CResStruct* pStruct, const CExoString& sFieldName);

    unsigned char m_pad04[0xc0];
};

class CGuiControl {
public:
    virtual void vfn0();
    virtual void UpdateExtent(CGuiExtent* pExtent);
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void UpdateProgressExtent(CGuiExtent* pExtent, int bForce);

    void Load(CResGFF* pRes, CResStruct* pStruct);

    CGuiExtent m_rcExtent;          // +0x04
    unsigned char m_pad14[0x84];    // +0x14 .. +0x97
};

class CGuiProgressBar : public CGuiControl {
public:
    int m_nMaxValue;                // +0x98
    int m_nCurValue;                // +0x9c
    unsigned int m_bStartFromLeft : 1; // +0xa0
    CGuiBorder m_Border;            // +0xa4
    CGuiBorder m_Progress;          // +0x168

    void Load(CResGFF* pRes, CResStruct* pStruct);
};

void CGuiProgressBar::Load(CResGFF* pRes, CResStruct* pStruct) {
    int bSuccess;

    {
        CExoString sBorder("BORDER");
        m_Border.Load(pRes, pStruct, sBorder);
    }
    {
        CExoString sProgress("PROGRESS");
        m_Progress.Load(pRes, pStruct, sProgress);
    }

    int nMaxValue = pRes->ReadFieldINT(pStruct, "MAXVALUE", bSuccess, 0);
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0) {
        m_nMaxValue = nMaxValue;
        UpdateExtent(&m_rcExtent);
    }

    int nCurValue = pRes->ReadFieldINT(pStruct, "CURVALUE", bSuccess, 0);
    if (nCurValue < 0) {
        nCurValue = 0;
    } else if (nCurValue > m_nMaxValue) {
        nCurValue = m_nMaxValue;
    }
    if (m_nCurValue != nCurValue) {
        m_nCurValue = nCurValue;
        UpdateProgressExtent(&m_rcExtent, 0);
    }

    unsigned int bStartFromLeft = pRes->ReadFieldBYTE(pStruct, "STARTFROMLEFT", bSuccess, 1);
    if (m_bStartFromLeft != bStartFromLeft) {
        m_bStartFromLeft = bStartFromLeft;
        UpdateExtent(&m_rcExtent);
    }

    CGuiControl::Load(pRes, pStruct);
}
