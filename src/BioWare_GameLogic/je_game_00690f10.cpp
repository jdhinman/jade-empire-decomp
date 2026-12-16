// Function: je_game_00690f10
// Address:  0x00690f10 (378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:30:16.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690f10
/*
 * Notes:
 * BioWare_GameLogic.cpp GUI widget factory dispatcher CGuiPanelBuilder::BuildWidgetByIndex at VA 0x00690f10 (436 bytes, 137 instructions; called by je_game_006888f0, je_game_006936b0, je_game_00693950, je_game_00693a30). Calling convention: __thiscall with `this` in ECX, 4 stack arguments (`int nIndex`, `void* pParent`, `int nFlags`, `int nParam`) callee-cleaned via `ret 0x10`, returning the created `CGuiWidget*` (or NULL) in EAX. Struct layouts: CGuiPanelBuilder holds `SGuiWidgetDesc* m_pWidgetDescs` at offset +0x20974; each `SGuiWidgetDesc` entry is 0x84 (132) bytes (`(nIndex * 33) * 4` via `shl 5; add; add; add`), with `unsigned int m_nWidgetType` at +0x44. `CGuiWidget` stores its back-pointer `SGuiWidgetDesc* m_pWidgetDesc` at +0xEC. Global `g_pGuiContext` holds a deferred widget pointer `m_pDeferredWidget` at +0x324. Dispatch table & callees: switches on `m_nWidgetType` (0..13 jump table): 0/13 -> je_game_0068fb40, 1 -> je_game_0068fda0, 2 -> je_game_0068fe70, 3 -> je_game_0068ff40, 5 -> je_game_00690010, 4 -> je_game_006900e0, 7 -> je_game_0068fc10, 8 -> je_game_0068fcd0, 9 -> je_game_006902a0, 11 -> je_game_0068e320; case 12 attaches `g_pGuiContext->m_pDeferredWidget` via je_game_00690ab0, clears `g_pGuiContext->m_pDeferredWidget` to NULL, and returns NULL; cases 6, 10, and >13 fall into default returning NULL. For any non-null created widget, writes `&m_pWidgetDescs[nIndex]` into `pWidget->m_pWidgetDesc`. Edge cases: `m_pWidgetDescs` is dereferenced without a null check and `nIndex` is not bounds-checked, so GUI layout mods must keep descriptor indices valid; widget factory callees may safely return NULL. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: leaving `CGuiWidget* pWidget` uninitialized before the switch (avoiding a callee-saved `ebx` spill) and using `pWidget = 0; break;` in both `case 12` and `default` (instead of early `return 0;`) causes the backend to place the shared post-switch null check directly after `case 0/13` (with cases 1..11 jumping back to it), constant-fold `if (pWidget != 0)` to false on `case 12`/`default`, and share `xor eax, eax` for both `g_pGuiContext->m_pDeferredWidget = 0` and the NULL return value.
 */

struct SGuiWidgetDesc {
    unsigned char m_pad00[0x44];
    unsigned int m_nWidgetType;
    unsigned char m_pad48[0x3C];
};

struct CGuiWidget {
    unsigned char m_pad00[0xEC];
    SGuiWidgetDesc* m_pWidgetDesc;
};

struct CGuiContext {
    unsigned char m_pad00[0x324];
    CGuiWidget* m_pDeferredWidget;
};

extern CGuiContext* g_pGuiContext;

class CGuiPanelBuilder {
public:
    unsigned char m_pad00[0x20974];
    SGuiWidgetDesc* m_pWidgetDescs;

    CGuiWidget* CreateDefaultWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateLabelWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateButtonWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateCheckBoxWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateSliderWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateScrollBarWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateListBoxWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateProgressBarWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateTextEditWidget(int nIndex, void* pParent, int nFlags, int nParam);
    CGuiWidget* CreateCustomWidget(int nIndex, void* pParent, int nFlags, int nParam);
    void AttachDeferredWidget(CGuiWidget* pDeferred, int nIndex);

    CGuiWidget* BuildWidgetByIndex(int nIndex, void* pParent, int nFlags, int nParam);
};

CGuiWidget* CGuiPanelBuilder::BuildWidgetByIndex(int nIndex, void* pParent, int nFlags, int nParam) {
    CGuiWidget* pWidget;
    switch (m_pWidgetDescs[nIndex].m_nWidgetType) {
    case 0:
    case 13:
        pWidget = CreateDefaultWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 1:
        pWidget = CreateLabelWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 2:
        pWidget = CreateButtonWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 3:
        pWidget = CreateCheckBoxWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 5:
        pWidget = CreateSliderWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 4:
        pWidget = CreateScrollBarWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 7:
        pWidget = CreateListBoxWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 8:
        pWidget = CreateProgressBarWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 9:
        pWidget = CreateTextEditWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 11:
        pWidget = CreateCustomWidget(nIndex, pParent, nFlags, nParam);
        break;
    case 12:
        AttachDeferredWidget(g_pGuiContext->m_pDeferredWidget, nIndex);
        g_pGuiContext->m_pDeferredWidget = 0;
        pWidget = 0;
        break;
    default:
        pWidget = 0;
        break;
    }

    if (pWidget != 0) {
        pWidget->m_pWidgetDesc = &m_pWidgetDescs[nIndex];
    }
    return pWidget;
}
