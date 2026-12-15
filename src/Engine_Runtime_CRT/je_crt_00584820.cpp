// Function: je_crt_00584820
// Address:  0x00584820 (463 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:01:43.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00584820
/*
 * Notes:
 * CGuiPanel::CreateEntryButton creates and configures a 0x514-byte CGuiButton control populated from row nRowId of the 12th global rules 2DA table (**g_ppRules2DAList[12]).
 * 
 * Parameters and key fields:
 * - this (CGuiPanel*): m_pTemplateButton at +0x1110 supplies template layout/style subobjects (+0x0c parent, +0x98, +0x15c, +0x1f0) for CreateControl.
 * - nRowId (unsigned short): zero-based row index into the rules 2DA; also stored in pButton->m_nTag (+0x4c).
 * - CGuiButton: m_rect (+0x04, 16-byte CGuiRect), m_nTag (+0x4c), m_field230 (+0x230, text metrics), m_field28c (+0x28c, label StrRef), m_bField510 (+0x510, initialized to 1).
 * 
 * Algorithm:
 * Fetches 2DA table 12 via bounds-checked operator[] (asserting at exobase.h line 0x72b if m_nNum <= 12). Reads col 2 (int), col 5 (icon CExoString), and col 6 (label StrRef), copies the icon string, allocates and constructs CGuiButton, initializes it via vtable+0x74 (CreateControl with type 25, flags 0), sets m_bField510 = 1 and label StrRef, resizes m_rect.m_nHeight from m_field230.GetTextHeight(-1) via SetExtent (vtable+0x04), assigns m_nTag = nRowId, passes both icon strings by value to SetIconTextures, registers event callback 0x1d, and returns pButton.
 * 
 * Codegen notes:
 * SEH unwind tracks sIconName, sHiliteIcon, operator new(0x514) exception cleanup, and the two by-value CExoString arguments to SetIconTextures.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnknown;

    CExoString();
    CExoString(const CExoString& sSource);
    ~CExoString();
};

class CResHelper {
public:
    virtual ~CResHelper();
    unsigned char m_pad04[0x18];
};

class C2DATable {
public:
    virtual ~C2DATable();
    virtual void Unknown04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class C2DA : public CResHelper, public C2DATable {
public:
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class C2DAList {
public:
    int m_nField00;
    int m_nNum;
    int m_nAlloc;
    C2DA** m_pElements;

    C2DA* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

extern C2DAList** g_ppRules2DAList;

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiTextField {
    void SetStrRef(int nStrRef);
    int GetTextHeight(int nMaxWidth);
};

class CGuiPanel;

typedef void (*GuiEventCallback)(CGuiPanel* pPanel, int nParam);
extern void OnEntryButtonEvent(CGuiPanel* pPanel, int nParam);

class CGuiButton {
public:
    CGuiRect m_rect;                 // +0x04
    unsigned char m_pad14[0x38];
    int m_nTag;                      // +0x4c
    unsigned char m_pad50[0x48];
    unsigned char m_field98[0xc4];   // +0x98
    unsigned char m_field15c[0x94];  // +0x15c
    unsigned char m_field1f0[0x40];  // +0x1f0
    CGuiTextField m_field230;        // +0x230
    unsigned char m_pad231[0x5b];
    CGuiTextField m_field28c;        // +0x28c
    unsigned char m_pad28d[0x283];
    int m_bField510;                 // +0x510

    CGuiButton();

    virtual ~CGuiButton();
    virtual void SetExtent(CGuiRect* pRect);         // +0x04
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
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void CreateControl(void* pArg1, void* pArg2, void* pArg3, int nParent, int nType, int nFlags); // +0x74

    void SetIconTextures(CExoString sNormal, CExoString sHilite, int nFlags);
    void AddEventCallback(int nEventId, CGuiPanel* pTarget, GuiEventCallback pCallback);
};

struct CGuiTemplateControl {
    unsigned char m_pad00[0x0c];
    int m_nParent;                   // +0x0c
    unsigned char m_pad10[0x88];
    unsigned char m_field98[0xc4];   // +0x98
    unsigned char m_field15c[0x94];  // +0x15c
    unsigned char m_field1f0[0x10];  // +0x1f0
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x1110];
    CGuiTemplateControl* m_pTemplateButton;

    CGuiButton* CreateEntryButton(unsigned short nRowId);
};

CGuiButton* CGuiPanel::CreateEntryButton(unsigned short nRowId) {
    C2DA* p2DA = (**g_ppRules2DAList)[12];
    CExoString sIconName;
    int nUnusedInt;
    int nNameStrRef;

    p2DA->GetINTEntry(nRowId, 2, &nUnusedInt);
    p2DA->GetCExoStringEntry(nRowId, 5, &sIconName);
    p2DA->GetINTEntry(nRowId, 6, &nNameStrRef);

    CExoString sHiliteIcon(sIconName);

    CGuiTemplateControl* pTemplate = m_pTemplateButton;
    CGuiButton* pButton = new CGuiButton();
    pButton->CreateControl(&pTemplate->m_field15c, &pTemplate->m_field98, &pTemplate->m_field1f0, pTemplate->m_nParent, 25, 0);
    pButton->m_bField510 = 1;
    pButton->m_field28c.SetStrRef(nNameStrRef);

    CGuiRect rect = pButton->m_rect;
    rect.m_nHeight = pButton->m_field230.GetTextHeight(-1);
    pButton->SetExtent(&rect);

    pButton->m_nTag = nRowId;
    pButton->SetIconTextures(sIconName, sHiliteIcon, 0);
    pButton->AddEventCallback(0x1d, this, OnEntryButtonEvent);

    return pButton;
}
