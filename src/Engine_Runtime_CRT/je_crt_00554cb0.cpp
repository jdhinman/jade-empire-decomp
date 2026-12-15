// Function: je_crt_00554cb0
// Address:  0x00554cb0 (484 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:22:32.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554cb0
/*
 * Notes:
 * CGuiListPanel::CreateListItem(const CItemEntry* pEntry) allocates and configures a 0x514-byte CGuiListItem widget from 2DA table index 12 and the panel's template layout.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CGuiListPanel*`): owning GUI list panel holding `m_pTemplate` (`CGuiTemplate*` at `+0xd74`, with sub-layouts at `+0x0c`, `+0xa8`, `+0x16c`, and `+0x230`).
 * - Stack argument (`ret 0x4`): `pEntry` (`const CItemEntry*`), exposing a 16-bit row ID `m_nId` at `+0x00` via `GetId()`.
 * - `CGuiListItem` (`sizeof == 0x514`): `m_rect` (`CGuiRect` at `+0x04..+0x13`), `m_nItemId` (`int` at `+0x4c`), `m_textSub` (`+0x230`), `m_textField` (`+0x28c`), and `m_bActive` (`int` at `+0x510`).
 * 
 * Algorithm & Side Effects:
 * - Fetches `(*g_pRules->m_p2DArrays)[12]` (inlined bounds check asserting `exobase.h` line 1835) and reads column 2 (`nVal2`), column 5 (`sIcon` via `m_table` vtable `+0x0c`), and column 6 (`nStrRef`).
 * - Copies `sIcon` into `sIconCopy`, allocates `new CGuiListItem()`, and initializes it via virtual slot `+0x74` (`InitFromTemplate`) with height `0x19` and flag `0`.
 * - Marks `m_bActive = 1`, sets the display text via `m_textField.SetTextByStrRef(nStrRef)`, recomputes `rect.m_nHeight = m_textSub.GetTextHeight(-1) + 7`, and applies it via `SetExtent(rect)` (vtable `+0x04`).
 * - Stores `m_nItemId = pEntry->m_nId`, passes `sIcon` and `sIconCopy` by value to `SetIcons(..., 0)`, registers `OnListItemSelected` for event `0x1d`, and returns `pItem`.
 * 
 * Codegen Notes:
 * - Inline `CItemEntry::GetId()` returning `uint16_t` produces the exact `mov ax, [edi]; movzx reg, ax` sequence and `edi`/`ebp` allocation, while two local 12-byte `CExoString` objects, `new`, and two by-value `CExoString` parameters generate a 4-state SEH frame (`sub esp, 0x34`).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoStringObj();
    CExoStringObj(const CExoStringObj& other);
    ~CExoStringObj();
};

class C2DATable {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoStringObj* psValue);
};

class C2DA {
public:
    unsigned char m_pad00[0x1c];
    C2DATable m_table;

    int GetINTEntry(int nRow, int nCol, int* pnValue);
};

class C2DAManager {
public:
    unsigned char m_pad00[0x4];
    int m_nCount;
    int m_nAllocated;
    C2DA** m_pElements;

    C2DA*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRules {
public:
    C2DAManager* m_p2DArrays;
};

extern CRules* g_pRules;

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextSub {
public:
    unsigned char m_pad00[0x5c];

    int GetTextHeight(int nWidth);
};

class CGuiTextField {
public:
    unsigned char m_pad00[0x284];

    void SetTextByStrRef(int nStrRef);
};

class CGuiTemplate {
public:
    unsigned char m_pad00[0xc];
    int m_nField0c;
    unsigned char m_pad10[0x98];
    unsigned char m_fieldA8[0xc4];
    unsigned char m_field16c[0xc4];
    unsigned char m_field230[0x10];
};

class CGuiListPanel;
typedef void (*GuiItemCallback)(CGuiListPanel* pPanel, int nEvent);
extern void OnListItemSelected(CGuiListPanel* pPanel, int nEvent);

class CGuiListItem {
public:
    virtual void VSlot00();
    virtual void SetExtent(const CGuiRect& rect);
    virtual void VSlot02(); virtual void VSlot03(); virtual void VSlot04(); virtual void VSlot05();
    virtual void VSlot06(); virtual void VSlot07(); virtual void VSlot08(); virtual void VSlot09();
    virtual void VSlot10(); virtual void VSlot11(); virtual void VSlot12(); virtual void VSlot13();
    virtual void VSlot14(); virtual void VSlot15(); virtual void VSlot16(); virtual void VSlot17();
    virtual void VSlot18(); virtual void VSlot19(); virtual void VSlot20(); virtual void VSlot21();
    virtual void VSlot22(); virtual void VSlot23(); virtual void VSlot24(); virtual void VSlot25();
    virtual void VSlot26(); virtual void VSlot27(); virtual void VSlot28();
    virtual void InitFromTemplate(void* pField230, void* pFieldA8, void* pField16C, int nField0c, int nHeight, int bFlag);

    CGuiRect m_rect;
    unsigned char m_pad14[0x38];
    int m_nItemId;
    unsigned char m_pad50[0x1e0];
    CGuiTextSub m_textSub;
    CGuiTextField m_textField;
    int m_bActive;

    CGuiListItem();
    void SetIcons(CExoStringObj sIcon, CExoStringObj sIconAlt, int bFlag);
    void RegisterHandler(int nEventId, CGuiListPanel* pTarget, GuiItemCallback pfnCallback);
};

struct CItemEntry {
    uint16_t m_nId;

    uint16_t GetId() const { return m_nId; }
};

class CGuiListPanel {
public:
    unsigned char m_pad00[0xd74];
    CGuiTemplate* m_pTemplate;

    CGuiListItem* CreateListItem(const CItemEntry* pEntry);
};

CGuiListItem* CGuiListPanel::CreateListItem(const CItemEntry* pEntry) {
    C2DA* p2DA = (*g_pRules->m_p2DArrays)[12];
    CExoStringObj sIcon;

    int nVal2;
    p2DA->GetINTEntry(pEntry->GetId(), 2, &nVal2);
    p2DA->m_table.GetCExoStringEntry(pEntry->GetId(), 5, &sIcon);
    int nStrRef;
    p2DA->GetINTEntry(pEntry->GetId(), 6, &nStrRef);

    CExoStringObj sIconCopy(sIcon);
    CGuiTemplate* pTemplate = m_pTemplate;
    CGuiListItem* pItem = new CGuiListItem();

    pItem->InitFromTemplate(
        pTemplate->m_field230,
        pTemplate->m_fieldA8,
        pTemplate->m_field16c,
        pTemplate->m_nField0c,
        0x19,
        0);
    pItem->m_bActive = 1;
    pItem->m_textField.SetTextByStrRef(nStrRef);

    CGuiRect rect = pItem->m_rect;
    rect.m_nHeight = pItem->m_textSub.GetTextHeight(-1) + 7;
    pItem->SetExtent(rect);

    pItem->m_nItemId = pEntry->m_nId;
    pItem->SetIcons(sIcon, sIconCopy, 0);
    pItem->RegisterHandler(0x1d, this, OnListItemSelected);

    return pItem;
}
