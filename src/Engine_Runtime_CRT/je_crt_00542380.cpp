// Function: je_crt_00542380
// Address:  0x00542380 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:35:32.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542380
/*
 * Notes:
 * CGuiStyleScreen::PopulateAllSlots populates all combat style slot widgets on the style management screen once the screen is ready and an active player exists.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiStyleScreen`, exposing virtual `IsReady()` at vtable `+0x40` (slot 16), `int m_bDeferredPopulate` at `+0x182c`, and `int m_bPopulated` at `+0x1848`.
 * - Stack argument (`__thiscall`, `ret 0x4`): `int bForce` (unused).
 * - Global `g_pClientApp` holds `CClientWorldManager*` at `+0xa0` (`GetActivePlayer()`).
 * 
 * Algorithm & Side Effects:
 * - Calls virtual `IsReady()`; if false, sets `m_bDeferredPopulate = 1` and returns early.
 * - Default-constructs a local 16-byte `CEmptyResRef` (an unreferenced CResRef left over in the original implementation).
 * - Queries `g_pClientApp->m_pWorldManager->GetActivePlayer()`; if non-null, calls `SelectTabIndex(-1)`, iterates `RefreshStyleSlot(i)` for `i = 0..9`, and then explicitly calls `RefreshStyleSlot(0)`, `RefreshStyleSlot(1)`, `RefreshStyleSlot(2)`, and `RefreshStyleSlot(3)` for the four quick-slot tabs.
 * - Calls `FlushDisplayBuffers()` and marks `m_bPopulated = 1`.
 * 
 * Compiler Codegen:
 * - The local 16-byte `char[16]` `CEmptyResRef` triggers `/GS` stack cookie protection (`sub esp, 0x14`); keeping the four trailing `RefreshStyleSlot(0..3)` calls explicit matches the exact 54-instruction sequence and `esi`/`edi` coloring.
 */

#include "je_common.h"

class CPlayerCharacter;

class CClientWorldManager {
public:
    CPlayerCharacter* GetActivePlayer();
};

class CClientApp {
public:
    unsigned char m_pad[0xa0];
    CClientWorldManager* m_pWorldManager;
};

extern CClientApp* g_pClientApp;

class CEmptyResRef {
public:
    char m_resRef[16];
    CEmptyResRef();
};

extern void FlushDisplayBuffers();

class CGuiStyleScreen {
public:
    virtual ~CGuiStyleScreen();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnResize();
    virtual void OnFocus();
    virtual void OnBlur();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void OnMouseMove();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnButtonPress();
    virtual int IsReady();

    void SelectTabIndex(int nTab);
    void RefreshStyleSlot(int nSlot);
    void PopulateAllSlots(int bForce);

    unsigned char m_padA[0x1828];
    int m_bDeferredPopulate;
    unsigned char m_padB[0x18];
    int m_bPopulated;
};

void CGuiStyleScreen::PopulateAllSlots(int bForce) {
    if (!IsReady()) {
        m_bDeferredPopulate = 1;
        return;
    }

    CEmptyResRef cUnusedRef;
    if (g_pClientApp->m_pWorldManager->GetActivePlayer() != 0) {
        SelectTabIndex(-1);
        for (int i = 0; i < 10; ++i) {
            RefreshStyleSlot(i);
        }
        RefreshStyleSlot(0);
        RefreshStyleSlot(1);
        RefreshStyleSlot(2);
        RefreshStyleSlot(3);
    }

    FlushDisplayBuffers();
    m_bPopulated = 1;
}
