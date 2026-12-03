// Function: je_crt_00554ea0
// Address:  0x00554ea0 (568 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:54.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554ea0
/*
 * Notes:
 * GuiItemPanel::sub_00554ea0 (VA 0x00554EA0, 568 bytes, 168 instructions, MSVC .NET 2003 __thiscall member function with 0 stack args and /EHsc SEH frame of 0x40 bytes) populates and configures a filtered item listbox panel from the active player entity's inventory container.
 * 
 * Struct layout & offsets on GuiItemPanel (this in ECX/ESI):
 * - +0x00: vtable pointer; vtable+0x08 (slot 2) RefreshWidget(GuiWidget*, int32_t) updates the embedded header/panel widget at +0x39c.
 * - +0x0c: int32_t m_nWidth, used to horizontally center m_widget when m_nFilterMode == 2 via signed integer division (m_nWidth - rect.w) / 2.
 * - +0xd4: int32_t m_nFilterMode (1..4) controlling both layout centering (mode 2) and the item category switch filter.
 * - +0x110: uint32_t m_nFlags; bit 1 (mask 0x2) is cleared when m_nFilterMode == 2.
 * - +0x39c: embedded GuiWidget m_widget (vtable+0x04 SetRect(const GuiRect*), followed immediately at +0x3a0 by 16-byte GuiRect {x, y, w, h}).
 * - +0x850: embedded GuiListBox m_listBox (SetItems(&itemList, 1, 0, 1, 1) and SelectItem(0, 0)).
 * - +0xd9c: embedded GuiSubControl m_subControl (Reset()).
 * 
 * Behavior, ABI & codegen rationale:
 * The function constructs two 12-byte RAII objects (a1 at esp+0x34, a2 at esp+0x28; EH states 0 and 1) with external constructor/destructor, followed by two 12-byte BioWare-style PointerArray (CExoArrayList) locals (unusedList at esp+0x1c, itemList at esp+0x10; EH states 2 and 3). Because unusedList.m_pElement remains zero throughout the function, MSVC /O2 eliminates its normal-path destructor null-check and collapses EH transitions 1..3 into a single byte write (state 3) and 2->0 on exit, while preserving the 12-byte zero initialization required for exception unwinding. After acquiring the active entity through g_pAppManager->m_pPlayerManager (+0xa0) and iterating entity->GetContainer() (vtable+0x78) via GetFirstItem/GetNextItem, each item's uint8_t category is filtered against m_nFilterMode (case 1: cat==6, case 2: include all, case 3: cat==8, case 4: cat==7; out-of-range modes skip insertion). Matching items are wrapped via CreateEntry(item) and appended to itemList using an inlined array-add helper with an assertion at line 0x77c (1916) when count > capacity and doubling growth via (cap != 0 ? cap * 2 : 16). Finally, it resets m_subControl, binds itemList to m_listBox, refreshes m_widget, selects index 0, and registers panel event callbacks for IDs 0x0e and 0x1a. Edge cases: an empty inventory container skips the loop cleanly and passes an empty PointerArray to SetItems without heap allocation; if itemList allocated storage, its destructor frees m_pElement via operator delete[] before unwinding a2 and a1.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct LocalObj12 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;
    LocalObj12();
    ~LocalObj12();
};

struct PointerArray {
    int32_t m_nNum;
    int32_t m_nAllocatedSize;
    void **m_pElement;

    PointerArray() : m_nNum(0), m_nAllocatedSize(0), m_pElement(0) {}
    ~PointerArray() {
        if (m_pElement != 0) {
            delete[] m_pElement;
        }
    }
    void Allocate(int32_t size);
    void Add(void *elem) {
        if (m_nNum > m_nAllocatedSize) {
            g_pAssertSystem->logger->Report(0x77c, g_szAssertFile, 0);
        }
        if (m_nNum == m_nAllocatedSize) {
            Allocate(m_nAllocatedSize != 0 ? m_nAllocatedSize * 2 : 16);
        }
        m_pElement[m_nNum] = elem;
        m_nNum++;
    }
};

struct InventoryItem {
    uint8_t GetCategory();
};

struct ItemContainer {
    InventoryItem *GetFirstItem();
    InventoryItem *GetNextItem();
};

struct GameEntity {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual ItemContainer *GetContainer();
};

struct PlayerManager {
    GameEntity *GetActiveEntity();
};

struct AppManager {
    uint8_t pad00[0xa0];
    PlayerManager *m_pPlayerManager;
};

extern AppManager *g_pAppManager;

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct GuiWidget {
    virtual void vfn_00();
    virtual void SetRect(const GuiRect *rect);
    GuiRect m_rect;
};

struct GuiListBox {
    void SetItems(PointerArray *items, int32_t a, int32_t b, int32_t c, int32_t d);
    void SelectItem(int32_t index, int32_t notify);
};

struct GuiSubControl {
    void Reset();
};

extern void OnPanelEventA();
extern void OnPanelEventB();

struct GuiItemPanel {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void RefreshWidget(GuiWidget *widget, int32_t flag);

    uint8_t pad04[0x08];
    int32_t m_nWidth;
    uint8_t pad10[0xc4];
    int32_t m_nFilterMode;
    uint8_t padD8[0x38];
    uint32_t m_nFlags;
    uint8_t pad114[0x288];
    GuiWidget m_widget;
    uint8_t pad3B0[0x4a0];
    GuiListBox m_listBox;
    uint8_t pad851[0x54b];
    GuiSubControl m_subControl;

    void *CreateEntry(InventoryItem *item);
    void RegisterEvent(int32_t eventId, GuiItemPanel *target, void (*handler)());
    void sub_00554ea0();
};

void GuiItemPanel::sub_00554ea0() {
    LocalObj12 a1;
    LocalObj12 a2;
    PointerArray unusedList;
    PointerArray itemList;

    GameEntity *entity = g_pAppManager->m_pPlayerManager->GetActiveEntity();
    InventoryItem *item = entity->GetContainer()->GetFirstItem();

    if (m_nFilterMode == 2) {
        m_nFlags &= ~2u;
        GuiRect rect = m_widget.m_rect;
        rect.x = (m_nWidth - rect.w) / 2;
        m_widget.SetRect(&rect);
    }

    while (item != 0) {
        uint8_t cat = item->GetCategory();
        int32_t include = 0;
        switch (m_nFilterMode) {
        case 1: include = (cat == 6); break;
        case 2: include = 1; break;
        case 3: include = (cat == 8); break;
        case 4: include = (cat == 7); break;
        }
        if (include != 0) {
            void *entry = CreateEntry(item);
            itemList.Add(entry);
        }
        item = entity->GetContainer()->GetNextItem();
    }

    m_subControl.Reset();
    m_listBox.SetItems(&itemList, 1, 0, 1, 1);
    RefreshWidget(&m_widget, 0);
    m_listBox.SelectItem(0, 0);
    RegisterEvent(0x0e, this, OnPanelEventA);
    RegisterEvent(0x1a, this, OnPanelEventB);
}
