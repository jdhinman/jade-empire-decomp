// Function: je_ui_00535610
// Address:  0x00535610 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:45:05.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535610
/*
 * Notes:
 * This UI panel refresh routine synchronizes a row or grid of UI icon slots with the entries stored in an attached item container. It queries m_pContainer323C->GetCount() (at +0x323c) and loops from 0 to nCount - 1. On each iteration it fetches CItem* pItem from the container pointer array starting at offset +0x1c, constructs an empty 16-byte CResRef, and if pItem is non-null, copies the item icon resource reference from offset +0x14 via GetResRef() and CResRef::operator=. It then indexes the 0x38c-byte UI slot array at m_pSlots3230 (+0x3230) and, if the slot pointer is non-null, updates its sub-widget at offset +0x100 via SetResRef(resRef, 0). Modders customizing inventory, style, or quickslot UI panels can hook SetResRef or adjust slot stride 0x38c.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString() : m_sString(0), m_nBufferLength(0), m_nPad08(0) {}
    ~CExoString() {
        if (m_sString) {
            delete[] m_sString;
        }
    }
};

struct CResRef {
    char m_szResRef[16];

    CResRef();
    CResRef operator=(const CResRef& rhs);
};

struct CItem {
    char m_pad0[0x14];
    CResRef m_resRef14;

    CResRef GetResRef() const { return m_resRef14; }
};

struct CItemContainer {
    char m_pad0[0x1c];
    CItem* m_pItems[1];

    int32_t GetCount() const;
};

struct CSlotSub {
    void SetResRef(const CResRef& resRef, int32_t nFlag);
};

struct CSlot {
    char m_pad0[0x100];
    CSlotSub m_sub100;
    char m_pad101[0x38c - 0x101];
};

struct CUIView {
    char m_pad0[0x3230];
    CSlot* m_pSlots3230;
    char m_pad3234[8];
    CItemContainer* m_pContainer323C;

    void RefreshSlots();
};

void CUIView::RefreshSlots() {
    CExoString sUnused;
    int32_t nCount = m_pContainer323C->GetCount();
    for (int32_t i = 0; i < nCount; ++i) {
        CItem* pItem = m_pContainer323C->m_pItems[i];
        CResRef resRef;
        if (pItem != 0) {
            resRef = pItem->GetResRef();
        }
        CSlot* pSlot = &m_pSlots3230[i];
        if (pSlot != 0) {
            pSlot->m_sub100.SetResRef(resRef, 0);
        }
    }
}
