// Function: je_crt_00549cf0
// Address:  0x00549cf0 (401 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:11:50.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00549cf0
/*
 * Notes:
 * CGuiTextListPanel::PopulateFromStrRefs rebuilds an Aurora UI scrollable list box from a list of TLK string references (StrRefs).
 * 
 * Parameters & Layout:
 * - `this` (ECX): CGuiTextListPanel with embedded CGuiListBox at `+0xAFC` and prototype CGuiProtoControl* at `+0x1020`.
 * - `pStrRefList`: `CExoArrayList<uint32_t>*` (count `+0x0`, capacity `+0x4`, elements `+0x8`).
 * - Each `0x1F0`-byte `CGuiLabel` stores `CGuiExtent` at `+0x04`, `CGuiTextRenderer` at `+0x15C`, and `CGuiTextField` at `+0x1B8`.
 * 
 * Algorithm & Side Effects:
 * Clears `m_listBox`, fetches prototype metadata via `m_pProtoControl->GetProtoData()` (vtable `+0x40`), and pre-sizes a local `CExoArrayList<CGuiLabel*>`. For each StrRef, it allocates a `CGuiLabel`, initializes it from `&pProtoData->m_extent` and `pProtoData` (vtable `+0x6C`), sets its localized text via `m_textField.SetStrRef`, recalculates its height via `m_textRenderer.GetTextHeight(-1)`, and applies the updated `CGuiExtent` (vtable `+0x04`). Finally, it transfers ownership into `m_listBox.SetItems(&itemList, 1, 0, 0, 1)`.
 * 
 * Edge Cases & Codegen:
 * Empty lists skip the loop cleanly. Inlined `CExoArrayList::operator[]` asserts via `exobase.h:1835`; `GetSize()` preserves MSVC 7.1's EAX allocation and SEH unwind states (0 for `itemList`, 1 for `new CGuiLabel`).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int line, const char* file, int condition);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() : m_nNumElements(0), m_nArraySize(0), m_pElements(0) {}
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void SetSize(int nNewSize);
    int GetSize() const { return m_nNumElements; }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiProtoData {
    int m_nType;
    CGuiExtent m_extent;
};

class CGuiProtoControl {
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
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual CGuiProtoData* GetProtoData();
};

class CGuiTextRenderer {
public:
    uint8_t m_pad00[0x5c];
    int GetTextHeight(int nMaxWidth);
};

class CGuiTextField {
public:
    void SetStrRef(uint32_t nStrRef);
};

class CGuiLabel {
public:
    CGuiExtent m_extent;
    uint8_t m_pad14[0x148];
    CGuiTextRenderer m_textRenderer;
    CGuiTextField m_textField;
    uint8_t m_pad1b9[0x37];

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
    virtual void InitFromProto(CGuiExtent* pExtent, CGuiProtoData* pProtoData);
};

class CGuiListBox {
public:
    void Clear();
    void SetItems(CExoArrayList<CGuiLabel*>* pItems, int bScrollToTop, int bPreserveSelection, int bKeepFocus, int bTakeOwnership);
};

class CGuiTextListPanel {
public:
    uint8_t m_pad0000[0xafc];
    CGuiListBox m_listBox;
    uint8_t m_pad0afd[0x523];
    CGuiProtoControl* m_pProtoControl;

    void PopulateFromStrRefs(CExoArrayList<uint32_t>* pStrRefList);
};

void CGuiTextListPanel::PopulateFromStrRefs(CExoArrayList<uint32_t>* pStrRefList) {
    m_listBox.Clear();
    CGuiProtoData* pProtoData = m_pProtoControl->GetProtoData();

    CExoArrayList<CGuiLabel*> itemList;
    itemList.SetSize(pStrRefList->GetSize());

    int nCount = pStrRefList->m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        CGuiLabel* pLabel = new CGuiLabel();
        pLabel->InitFromProto(&pProtoData->m_extent, pProtoData);
        pLabel->m_textField.SetStrRef((*pStrRefList)[i]);
        itemList[i] = pLabel;

        CGuiExtent extent = pLabel->m_extent;
        extent.m_nHeight = pLabel->m_textRenderer.GetTextHeight(-1);
        pLabel->SetExtent(&extent);
    }

    m_listBox.SetItems(&itemList, 1, 0, 0, 1);
}
