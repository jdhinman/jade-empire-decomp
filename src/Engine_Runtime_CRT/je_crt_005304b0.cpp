// Function: je_crt_005304b0
// Address:  0x005304b0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:49.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005304b0
/*
 * Notes:
 * Subsystem & Role:
 * UI panel activation helper CPanelItem::ShowAndLoad. Activates the panel via virtual slot 15 (vtable offset +0x3C, SetActive(1)) and then populates its display with the specified item data via LoadItemData (0x0052FB50).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelItem* with virtual void SetActive(int) at vtable +0x3C (slot 15).
 * - pItemData ([esp+0x08] after save): void* data pointer forwarded to LoadItemData.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and calls virtual SetActive(1) through [esi]->vftable[15].
 * 2. Reloads pItemData and this, calls LoadItemData(pItemData), and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 11 instructions of the MSVC 7.1 /O2 virtual-then-direct __thiscall sequence cleanly.
 */

class CPanelItem {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void SetActive(int bActive);

    void LoadItemData(void* pItemData);
    void ShowAndLoad(void* pItemData);
};

void CPanelItem::ShowAndLoad(void* pItemData) {
    SetActive(1);
    LoadItemData(pItemData);
}
