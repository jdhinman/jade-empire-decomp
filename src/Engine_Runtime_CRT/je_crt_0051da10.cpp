// Function: je_crt_0051da10
// Address:  0x0051da10 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:18:22.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051da10
/*
 * Notes:
 * CGuiContainer::RemoveChild(CGuiElement* pElement) detaches and removes a child UI element from a GUI container while keeping the focus stack and modal element count synchronized. It returns 0 immediately if pElement is null or if FindChild(pElement) returns -1. If the element is also present in the focus stack (FindFocusEntry(pElement) != -1), it either calls PopFocus() when the element is at the top of m_aFocusStack (at +0x3c, index == m_nCount - 1) or removes it directly via m_aFocusStack.DelIndex(nFocusIndex). It then invokes the element's virtual detachment hook OnDetached() at vtable slot 14 (+0x38), removes the entry from the primary child list m_aChildren (+0x30) via DelIndex(nChildIndex), decrements the 8-bit m_nModalCount counter (+0x14) if bit 0x04 is set in pElement->m_nFlags (+0x48), and calls RefreshContainer() before returning 1. MSVC 7.1 keeps this in esi, pElement in edi, and nChildIndex in ebx (pushed lazily after the null check), using separate inline early-return epilogues for both failure paths.
 */

class CGuiElement {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void OnDetached();

    unsigned char m_pad04[0x44];
    unsigned char m_nFlags;
};

class CGuiElementArray {
public:
    int m_nCount;
    int m_nCapacity;
    CGuiElement** m_pElements;

    void DelIndex(int nIndex);
};

class CGuiContainer {
public:
    unsigned char m_pad00[0x14];
    unsigned char m_nModalCount;
    unsigned char m_pad15[0x1b];
    CGuiElementArray m_aChildren;
    CGuiElementArray m_aFocusStack;

    int FindChild(CGuiElement* pElement);
    int FindFocusEntry(CGuiElement* pElement);
    void PopFocus();
    void RefreshContainer();
    int RemoveChild(CGuiElement* pElement);
};

int CGuiContainer::RemoveChild(CGuiElement* pElement) {
    if (!pElement) {
        return 0;
    }
    int nChildIndex = FindChild(pElement);
    if (nChildIndex == -1) {
        return 0;
    }
    int nFocusIndex = FindFocusEntry(pElement);
    if (nFocusIndex != -1) {
        if (nFocusIndex == m_aFocusStack.m_nCount - 1) {
            PopFocus();
        } else {
            m_aFocusStack.DelIndex(nFocusIndex);
        }
    }
    pElement->OnDetached();
    m_aChildren.DelIndex(nChildIndex);
    if (pElement->m_nFlags & 0x04) {
        --m_nModalCount;
    }
    RefreshContainer();
    return 1;
}
