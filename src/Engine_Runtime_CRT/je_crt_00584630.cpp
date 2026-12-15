// Function: je_crt_00584630
// Address:  0x00584630 (481 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:19:12.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00584630
/*
 * Notes:
 * CGuiPanel::CreateSecondaryListItemFrom2DA(CRowRef* pRowId) constructs and configures a 0x514-byte CGuiListButton widget from a row in 2DA table #12 using the panel's secondary button template.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiPanel holding CGuiTemplateProto* m_pButtonTemplate at +0x1110 (template fields: m_nStyleFlags at +0x0C, m_borderData at +0x98, m_highlightData at +0x15C, m_fillData at +0x1F0).
 * - pRowId: pointer to a 16-bit 2DA row index wrapper (GetRow() returns unsigned short).
 * - Returns: heap-allocated CGuiListButton* (0x514 bytes: CGuiExtent at +0x04, m_nRowId at +0x4C, CGuiTextMetrics at +0x230, CGuiTextField at +0x28C, m_bActive at +0x510).
 * 
 * Behavior:
 * 1. Indexes g_pRulesManager->m_p2DATables[12] via bounds-checked operator[] (asserting at ../commoninclude\exobase.h:1835 via g_pExoBase->m_pDebug).
 * 2. Reads column 2 (int), column 5 (CExoString icon name via C2DAStringTable::GetCExoStringEntry at vtable+0x0C), and column 6 (int StrRef), then copies the icon name string.
 * 3. Allocates CGuiListButton via operator new(0x514), initializes it via InitFromTemplate (vtable+0x74) with type 0x19, sets m_bActive = 1 and text StrRef, adjusts extent height via m_textMetrics.GetHeight(-1) and SetExtent (vtable+0x04), stores m_nRowId, passes both icon strings by value to SetIconTextures, and registers event callback 0x1D (OnSecondaryListButtonSelected).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) uses a 0x34-byte frame with 4 EH states; CRowRef::GetRow() preserves the 16-bit load + movzx sequence and edi/ebp register allocation.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolIndex;

    CExoString();
    CExoString(const CExoString& sOther);
    ~CExoString();
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DAStringTable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual int GetCExoStringEntry(int nRow, int nColumn, CExoString* pOut);
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DAStringTable m_stringTable;

    int GetINTEntry(int nRow, int nColumn, int* pOut);
};

template <typename T>
struct CExoArrayListWithVTable {
    unsigned char m_pad00[0x04];
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

struct CRulesManager {
    CExoArrayListWithVTable<C2DA*>* m_p2DATables;
};

extern CRulesManager* g_pRulesManager;

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiTextField {
    void SetStrRef(int nStrRef);
};

struct CGuiTextMetrics {
    int GetHeight(int nWrapWidth);
};

struct CGuiTemplateProto {
    unsigned char m_pad00[0x0c];
    int m_nStyleFlags;
    unsigned char m_pad10[0x88];
    unsigned char m_borderData[0xc4];
    unsigned char m_highlightData[0x94];
    unsigned char m_fillData[0x10];
};

class CGuiPanel;

class CGuiListButton {
public:
    CGuiListButton();

    virtual void VFunc00();
    virtual void SetExtent(CGuiExtent* pExtent);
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
    virtual void InitFromTemplate(void* pHighlight, void* pBorder, void* pFill, int nFlags, int nType, int nExtra);

    void SetIconTextures(CExoString sNormal, CExoString sSelected, int nFlag);
    void RegisterEventCallback(int nEventId, CGuiPanel* pTarget, void (*pfnCallback)(void*, void*));

    CGuiExtent m_extent;
    unsigned char m_pad14[0x38];
    int m_nRowId;
    unsigned char m_pad50[0x1e0];
    CGuiTextMetrics m_textMetrics;
    unsigned char m_pad231[0x5b];
    CGuiTextField m_textField;
    unsigned char m_pad28D[0x283];
    int m_bActive;
}; // size = 0x514

extern void OnSecondaryListButtonSelected(void* pPanel, void* pButton);

class CGuiPanel {
public:
    unsigned char m_pad00[0x1110];
    CGuiTemplateProto* m_pButtonTemplate;

    struct CRowRef { unsigned short m_nRow; unsigned short GetRow() const { return m_nRow; } };
    CGuiListButton* CreateSecondaryListItemFrom2DA(CRowRef* pRowId);
};

CGuiListButton* CGuiPanel::CreateSecondaryListItemFrom2DA(CRowRef* pRowId) {
    C2DA* p2DA = (*g_pRulesManager->m_p2DATables)[12];
    CExoString sIconName;
    int nUnusedCol;
    p2DA->GetINTEntry(pRowId->GetRow(), 2, &nUnusedCol);
    p2DA->m_stringTable.GetCExoStringEntry(pRowId->GetRow(), 5, &sIconName);
    int nStrRef;
    p2DA->GetINTEntry(pRowId->GetRow(), 6, &nStrRef);
    CExoString sIconCopy(sIconName);

    CGuiTemplateProto* pTemplate = m_pButtonTemplate;
    CGuiListButton* pButton = new CGuiListButton();
    pButton->InitFromTemplate(&pTemplate->m_highlightData, &pTemplate->m_borderData, &pTemplate->m_fillData, pTemplate->m_nStyleFlags, 0x19, 0);
    pButton->m_bActive = 1;
    pButton->m_textField.SetStrRef(nStrRef);

    CGuiExtent extent = pButton->m_extent;
    extent.m_nHeight = pButton->m_textMetrics.GetHeight(-1);
    pButton->SetExtent(&extent);

    pButton->m_nRowId = pRowId->GetRow();
    pButton->SetIconTextures(sIconName, sIconCopy, 0);
    pButton->RegisterEventCallback(0x1d, this, OnSecondaryListButtonSelected);
    return pButton;
}
