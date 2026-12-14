// Function: je_ui_00529db0
// Address:  0x00529db0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:17:49.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00529db0
/*
 * Notes:
 * CGuiListBox::AddControl(const CExoString& sResRef, int nIndex) creates a new UI control from a resource reference and inserts it into the list box's child control array at a specified index (or appends it to the end if nIndex is out of range). It first calls CreateGuiControl(sResRef.CStr(), "", 0, 0, 0) using CExoString::CStr() and an empty tag string. If creation fails (returns null), the inlined InsertControlInternal helper returns 0 and AddControl returns null. Otherwise, if 0 <= nIndex < m_aControls.m_nCount (at offset +0x64), it inserts the control at nIndex via m_aControls.Insert; otherwise it appends via m_aControls.Add. After insertion, it attaches the control to m_pParent (+0x5c) via virtual method SetParent(m_pParent, 3) at vtable slot 35 (+0x8c) and returns the created CGuiControl pointer. MSVC 7.1 keeps pControl in esi and this in edi, spills the address-taken copy pItem into the dead sResRef parameter slot [esp+0xc], and compiles the ternary return into neg eax / sbb eax, eax / and eax, esi on both the null and success exits.
 */

class CExoString {
public:
    const char* CStr() const;
};

class CGuiControl {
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
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void SetParent(void* pParent, int nMode);
};

class CGuiControlArray {
public:
    int m_nCount;
    int m_nCapacity;
    CGuiControl** m_pElements;

    void Insert(CGuiControl* const& pControl, int nIndex);
    void Add(CGuiControl* const& pControl);
};

extern "C" CGuiControl* CreateGuiControl(const char* szResRef, const char* szTag, int nParam1, int nParam2, int nParam3);

class CGuiListBox {
public:
    unsigned char m_pad00[0x5c];
    void* m_pParent;
    unsigned char m_pad60[0x04];
    CGuiControlArray m_aControls;

    __forceinline int InsertControlInternal(CGuiControl* pControl, int nIndex) {
        CGuiControl* pItem = pControl;
        if (!pControl) {
            return 0;
        }
        if (nIndex >= 0 && nIndex < m_aControls.m_nCount) {
            m_aControls.Insert(pItem, nIndex);
        } else {
            m_aControls.Add(pItem);
        }
        pControl->SetParent(m_pParent, 3);
        return 1;
    }

    CGuiControl* AddControl(const CExoString& sResRef, int nIndex);
};

CGuiControl* CGuiListBox::AddControl(const CExoString& sResRef, int nIndex) {
    CGuiControl* pControl = CreateGuiControl(sResRef.CStr(), "", 0, 0, 0);
    return InsertControlInternal(pControl, nIndex) ? pControl : 0;
}
