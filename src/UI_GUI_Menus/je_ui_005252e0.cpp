// Function: je_ui_005252e0
// Address:  0x005252e0 (454 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:53:07.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005252e0
/*
 * Notes:
 * CGuiListBox::Load deserializes a GUI list-box control's configuration from a GFF layout structure, loading its border, optional scrollbar, layout flags, padding, color, base control fields, and prototype item template.
 * 
 * Parameters & Class Layout:
 * - this (CGuiListBox*, derived from CGuiControl): m_cBorder (CGuiBorder at +0xB0, virtual Load at vtable +0x10); m_cScrollBar (CGuiScrollBar at +0x238, m_nWidth at +0x244, m_pParent at +0x260, virtual Load at vtable +0x38); packed bitfield flags at +0x514 (bit 3 = m_bLeftScrollBar, bit 5 = m_bLooping); m_vColor (Vector at +0x528).
 * - pRes (CResGFF*), pStruct (CResStruct*): GFF reader and control struct.
 * 
 * Algorithm:
 * 1. Loads the "BORDER" sub-object via m_cBorder.Load(pRes, pStruct, sBorder).
 * 2. Binds m_cScrollBar.m_pParent = this and, if the "SCROLLBAR" sub-struct exists via CResGFF::GetStruct (0x00651960), loads it via m_cScrollBar.Load.
 * 3. Reads "LEFTSCROLLBAR" (BYTE, default 1) and calls SetLeftScrollBar, which updates bit 3 of +0x514 and triggers UpdateScrollBarLayout(m_cScrollBar.m_nWidth, 1) (0x005202D0) on change.
 * 4. Reads "PADDING" (INT, default 0) -> SetPadding (0x00523BD0); reads "COLOR" (VECTOR, default 0,0,0) into m_vColor; reads "LOOPING" (BYTE, default 0) into bit 5 of +0x514 via SetLooping.
 * 5. Delegates remaining base fields to CGuiControl::LoadBase (0x00520750) and prototype item loading to LoadProtoItem (0x005250A0).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) overlaps the scoped CExoString("BORDER") and CExoString("SCROLLBAR") slots under two SEH unwind states, packs cScrollStruct into the dead pStruct parameter slot, caches &m_cScrollBar in ebp via inline LoadChild, and uses inline SetLooping(unsigned int) to match the exact bitfield shift/xor register allocation.
 */

struct Vector
{
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szString);
    ~CExoString();
    const char* CStr() const;
};

struct CResStruct
{
    int m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

class CResGFF
{
public:
    int GetStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szLabel);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* szLabel, int& bSuccess, unsigned char nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int& bSuccess, int nDefault);
    Vector ReadFieldVECTOR(CResStruct* pStruct, const char* szLabel, int& bSuccess, const Vector& vDefault);
};

class CGuiBorder
{
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void Load(CResGFF* pRes, CResStruct* pStruct, const CExoString& sFieldName);

    unsigned char m_pad04[0x184];
};

class CGuiControl;

class CGuiScrollBar
{
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void Load(CResGFF* pRes, CResStruct* pStruct);

    unsigned char m_pad04[0x08];
    int m_nWidth;
    unsigned char m_pad10[0x18];
    CGuiControl* m_pParent;
    unsigned char m_pad2C[0x2b0];

    void LoadChild(CGuiControl* pParent, CResGFF* pRes, CResStruct* pStruct, const CExoString& sName)
    {
        CResStruct cScrollStruct;
        m_pParent = pParent;
        if (pRes->GetStruct(&cScrollStruct, pStruct, sName.CStr()))
        {
            Load(pRes, &cScrollStruct);
        }
    }
};

class CGuiControl
{
public:
    unsigned char m_pad00[0xb0];
    CGuiBorder m_cBorder;
    CGuiScrollBar m_cScrollBar;

    void LoadBase(CResGFF* pRes, CResStruct* pStruct);
    void UpdateScrollBarLayout(int nWidth, int bForce);
};

class CGuiListBox : public CGuiControl
{
public:
    unsigned int m_bBit0 : 1;
    unsigned int m_bBit1 : 1;
    unsigned int m_bBit2 : 1;
    unsigned int m_bLeftScrollBar : 1;
    unsigned int m_bBit4 : 1;
    unsigned int m_bLooping : 1;
    unsigned char m_pad518[0x10];
    Vector m_vColor;

    void SetPadding(int nPadding);
    void LoadProtoItem(CResGFF* pRes, CResStruct* pStruct);
    void Load(CResGFF* pRes, CResStruct* pStruct);

    void SetLooping(unsigned int bLoop)
    {
        m_bLooping = bLoop;
    }

    void SetLeftScrollBar(unsigned int bLeft)
    {
        if (m_bLeftScrollBar != bLeft)
        {
            m_bLeftScrollBar = bLeft;
            UpdateScrollBarLayout(m_cScrollBar.m_nWidth, 1);
        }
    }
};

void CGuiListBox::Load(CResGFF* pRes, CResStruct* pStruct)
{
    {
        CExoString sBorder("BORDER");
        m_cBorder.Load(pRes, pStruct, sBorder);
    }

    {
        CExoString sScrollBar("SCROLLBAR");
        m_cScrollBar.LoadChild(this, pRes, pStruct, sScrollBar);
    }

    int bSuccess;
    SetLeftScrollBar(pRes->ReadFieldBYTE(pStruct, "LEFTSCROLLBAR", bSuccess, 1));
    SetPadding(pRes->ReadFieldINT(pStruct, "PADDING", bSuccess, 0));
    m_vColor = pRes->ReadFieldVECTOR(pStruct, "COLOR", bSuccess, Vector());
    SetLooping(pRes->ReadFieldBYTE(pStruct, "LOOPING", bSuccess, 0));

    LoadBase(pRes, pStruct);
    LoadProtoItem(pRes, pStruct);
}
