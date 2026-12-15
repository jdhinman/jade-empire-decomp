// Function: je_ui_00520280
// Address:  0x00520280 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:33:56.944Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520280
/*
 * Notes:
 * Copies properties and synchronizes an embedded polymorphic sub-element from a source GUI widget into `this` (`CGuiWidget::CopyFrom`, `UI_GUI_Menus.cpp`, VA 0x00520280, 69 bytes, __thiscall void).
 * 
 * Parameters & layout:
 * - `this` (ECX): Destination `CGuiWidget` with vtable slot 29 (+0x74) `CopyProperties(void*, void*, int)` and an embedded polymorphic `CGuiSubElement m_subElement` at +0x238.
 * - `pContext` ([esp+4]): Context pointer forwarded as the first argument to `CopyProperties`.
 * - `pSource` ([esp+8]): Source `CGuiWidget*` providing `&pSource->m_nData108` (+0x108), `uint8_t m_bFlag518` (+0x518), and `&pSource->m_subElement` (+0x238, with `m_nFieldData` at +0x23c).
 * 
 * Algorithm & side effects:
 * - Zero-extends `pSource->m_bFlag518` to `int` and calls virtual `this->CopyProperties(pContext, &pSource->m_nData108, pSource->m_bFlag518)`.
 * - Tail-calls `m_subElement.SyncFrom(&pSrcSub->m_nFieldData, pSrcSub)` through `m_subElement`'s vtable slot 27 (+0x6c), passing `&this->m_subElement` in ECX.
 * 
 * Codegen details:
 * - Caching `CGuiSubElement* pSrcSub = &pSource->m_subElement` in a local pointer (held in `eax`) lets MSVC 7.1 `/O2` pop `edi`/`esi`, overwrite `[esp+8]` with `eax` and `[esp+4]` with `eax+4`, and emit the sibling tail jump `jmp DWORD PTR [edx+0x6c]`.
 */

#include "je_common.h"

class CGuiSubElement {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void SyncFrom(void* pFieldData, CGuiSubElement* pSource);

    uint32_t m_nFieldData;
};

class CGuiWidget {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void CopyProperties(void* pContext, void* pData108, int bFlag);

    unsigned char m_pad004[0x104];
    uint32_t m_nData108;
    unsigned char m_pad10C[0x12c];
    CGuiSubElement m_subElement;
    unsigned char m_pad240[0x2d8];
    uint8_t m_bFlag518;

    void CopyFrom(void* pContext, CGuiWidget* pSource);
};

void CGuiWidget::CopyFrom(void* pContext, CGuiWidget* pSource) {
    CopyProperties(pContext, &pSource->m_nData108, pSource->m_bFlag518);
    CGuiSubElement* pSrcSub = &pSource->m_subElement;
    m_subElement.SyncFrom(&pSrcSub->m_nFieldData, pSrcSub);
}
