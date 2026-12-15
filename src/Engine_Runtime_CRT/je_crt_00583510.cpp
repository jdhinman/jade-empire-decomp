// Function: je_crt_00583510
// Address:  0x00583510 (346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:56:02.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583510
/*
 * Notes:
 * CGuiDescriptionPanel::SetDescriptionStrRef (346 B, __thiscall, 1 stack arg, ret 0x4) clears a GUI description listbox, instantiates a new CGuiLabel from the panel's prototype item, populates it from a TLK string reference (or empty string when -1), resizes it to the wrapped text height, inserts it into the listbox, and toggles the listbox scrollbar visibility bit.
 * 
 * Parameters & Layout:
 * - `this` (CGuiDescriptionPanel*, ECX -> ESI): +0x1684 embedded `CGuiListBox m_cListBox` (EDI; `+0x04` 16-byte `CGuiExtent m_cExtent`, `+0x515` `uint8_t m_nScrollFlags`), +0x1ba8 `CGuiLabel* m_pProtoItem`.
 * - `CGuiLabel` (0x1f0 B, vtable): `+0x04` `CGuiExtent m_cExtent`, `+0x15c` `CGuiTextDisplay m_cTextDisplay`, `+0x1b8` `CGuiTextData m_cTextData`, vfunc +0x04 `SetExtent`, vfunc +0x6c `CopyFrom`.
 * - `nStrRef` (int, [esp+0x40]): TLK string reference (`-1` clears text via `CExoString("")`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_cListBox.ClearItems()`.
 * 2. Copies `cExtent = m_pProtoItem->m_cExtent`, allocates `pLabel = new CGuiLabel()` (SEH-guarded), and calls `pLabel->CopyFrom(&cExtent, pProto)`.
 * 3. Calls `pLabel->m_cTextData.SetStrRef(nStrRef)`; if `nStrRef == -1`, constructs a local `CExoString("")` and calls `SetText`.
 * 4. Computes `cExtent.m_nHeight = pLabel->m_cTextDisplay.CalculateHeight(-1)`, updates `pLabel->SetExtent(&cExtent)`, and inserts `&pLabel` via `m_cListBox.AddItem(&pLabel, 1, 1, 0, 0, 1)`.
 * 5. Sets bit 0x80 of `m_cListBox.m_nScrollFlags` if `cExtent.m_nHeight > m_cListBox.m_cExtent.m_nHeight`, else clears it (`&= 0x7f`).
 * 
 * Codegen: MSVC 7.1 emits a 0x24-byte SEH frame (`pLabel`, `new` temp, 12-byte `CExoString`, 16-byte `CGuiExtent`) and tail-duplicates the epilogue for the scrollbar flag branch.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nMemoryPool;

    CExoString(const char* sText);
    ~CExoString();
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextDisplay {
public:
    int CalculateHeight(int nMaxWidth);
};

class CGuiTextData {
public:
    void SetStrRef(int nStrRef);
    void SetText(const CExoString& sText);
};

class CGuiLabel {
public:
    CGuiExtent m_cExtent;
    unsigned char m_pad14[0x148];
    CGuiTextDisplay m_cTextDisplay;
    unsigned char m_pad15D[0x5b];
    CGuiTextData m_cTextData;
    unsigned char m_pad1B9[0x37];

    CGuiLabel();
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
    virtual void CopyFrom(CGuiExtent* pExtent, CGuiLabel* pTemplate);
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x04];
    CGuiExtent m_cExtent;
    unsigned char m_pad14[0x501];
    unsigned char m_nScrollFlags;

    void ClearItems();
    void AddItem(CGuiLabel** ppItem, int bArg1, int bArg2, int bArg3, int bArg4, int bArg5);
    void SetScrollBarVisible(int bVisible) {
        if (bVisible) {
            m_nScrollFlags |= 0x80;
        } else {
            m_nScrollFlags &= 0x7f;
        }
    }
};

class CGuiDescriptionPanel {
public:
    unsigned char m_pad00[0x1684];
    CGuiListBox m_cListBox;
    unsigned char m_pad1B9A[0x0c];
    CGuiLabel* m_pProtoItem;

    void SetDescriptionStrRef(int nStrRef);
};

void CGuiDescriptionPanel::SetDescriptionStrRef(int nStrRef) {
    m_cListBox.ClearItems();
    CGuiLabel* pProto = m_pProtoItem;
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->CopyFrom(&cExtent, pProto);
    pLabel->m_cTextData.SetStrRef(nStrRef);
    if (nStrRef == -1) {
        CExoString sEmpty("");
        pLabel->m_cTextData.SetText(sEmpty);
    }
    cExtent.m_nHeight = pLabel->m_cTextDisplay.CalculateHeight(-1);
    pLabel->SetExtent(&cExtent);
    m_cListBox.AddItem(&pLabel, 1, 1, 0, 0, 1);
    if (cExtent.m_nHeight > m_cListBox.m_cExtent.m_nHeight) {
        m_cListBox.SetScrollBarVisible(1);
    } else {
        m_cListBox.SetScrollBarVisible(0);
    }
}
