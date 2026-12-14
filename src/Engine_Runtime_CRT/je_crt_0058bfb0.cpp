// Function: je_crt_0058bfb0
// Address:  0x0058bfb0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:49:15.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bfb0
/*
 * Notes:
 * CGuiInspectPanel::OnSelectionChanged (VA 0x0058bfb0, 29 bytes) is a `__thiscall` UI selection callback in `Engine_Runtime_CRT.cpp` that queries the currently selected item from the sender list widget via vtable slot 18 (+0x48) and, if non-NULL, copies the item's 32-bit identifier at offset +0x4C into the panel's selected-item field at offset +0x2484.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the parent GUI panel (`CGuiInspectPanel`), storing `m_nSelectedItemId` at offset +0x2484.
 * - `pWidget` (`[esp+0x4]`, `CGuiListWidget*`): Sender list widget whose vtable exposes `GetSelectedItem()` at offset +0x48.
 * - `nEventParam` (`[esp+0x8]`, `int`): Second callback argument (unused in this handler; 8 bytes cleaned via `ret 0x8`).
 * - `CGuiListItem`: Stores the 32-bit item ID (`m_nItemId`) at offset +0x4C.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi`, loads `pWidget` into `ecx`, and calls `pWidget->GetSelectedItem()` (`vtable+0x48`).
 * 2. If the returned `CGuiListItem*` (`eax`) is non-NULL, reads `[eax+0x4C]` and stores it to `[esi+0x2484]`.
 * 3. Restores `esi` and returns via `ret 0x8`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, it emits 11 compact instructions with no stack frame beyond `push esi`.
 */

struct CGuiListItem {
    unsigned char m_pad00[0x4c];
    int m_nItemId; // +0x4c
};

class CGuiListWidget {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual CGuiListItem* GetSelectedItem() = 0; // +0x48
};

class CGuiInspectPanel {
public:
    unsigned char m_pad00[0x2484];
    int m_nSelectedItemId; // +0x2484

    void OnSelectionChanged(CGuiListWidget* pWidget, int nEventParam);
};

void CGuiInspectPanel::OnSelectionChanged(CGuiListWidget* pWidget, int nEventParam) {
    CGuiListItem* pItem = pWidget->GetSelectedItem();
    if (pItem != 0) {
        m_nSelectedItemId = pItem->m_nItemId;
    }
}
