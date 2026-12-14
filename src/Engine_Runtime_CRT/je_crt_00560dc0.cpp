// Function: je_crt_00560dc0
// Address:  0x00560dc0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:50:16.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560dc0
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiMenuControl::OnControlActivated` (VA 0x00560dc0, 36 bytes) in `Engine_Runtime_CRT.cpp`. UI event callback invoked on a menu/control object that resolves the active GUI notification/status bar through its host panel's virtual context accessor and displays localized string reference `0x1fc1f` (`130079`) via `je_crt_005523d0`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CGuiMenuControl*`): Control object; offset `+0x28` holds `CGuiPanelHost* m_pHost`.
 * - `nParam1` (`[esp+0x4]`, `uint32_t`), `nParam2` (`[esp+0x8]`, `uint32_t`): Standard 2-argument GUI callback parameters, unused by this handler and cleaned on return (`ret 0x8`).
 * - `CGuiPanelHost` vtable slot 0 (`+0x00`, `GetGuiContext()`): Returns `CGuiContext*`.
 * - `CGuiContext + 0x8c` (`m_pSubSystem`, `CGuiSubSystem*`): Intermediate GUI subsystem pointer.
 * - `CGuiSubSystem + 0x1a8` (`m_pNotificationBar`, `CGuiNotificationBar*`): Nullable target widget pointer.
 * 
 * Algorithm & Side Effects:
 * - Calls `m_pHost->GetGuiContext()` via vtable slot 0, dereferences `+0x8c` and `+0x1a8` to obtain `pBar`, and tests `pBar != NULL`.
 * - If non-null, calls `pBar->ShowStringRef(0x1fc1f)` (`0x005523d0`, `__thiscall`, callee cleans 4 bytes). If null, exits cleanly via `ret 0x8`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Chaining `m_pHost->GetGuiContext()->m_pSubSystem->m_pNotificationBar` directly into `ecx` avoids any callee-saved register spills and emits the exact 10-instruction, 36-byte sequence.
 */

#include "je_common.h"

class CGuiNotificationBar {
public:
    void ShowStringRef(uint32_t nStrRef);
};

struct CGuiSubSystem {
    uint8_t m_pad00[0x1a8];
    CGuiNotificationBar* m_pNotificationBar;
};

struct CGuiContext {
    uint8_t m_pad00[0x8c];
    CGuiSubSystem* m_pSubSystem;
};

class CGuiPanelHost {
public:
    virtual CGuiContext* GetGuiContext();
};

class CGuiMenuControl {
public:
    uint8_t m_pad00[0x28];
    CGuiPanelHost* m_pHost;

    void OnControlActivated(uint32_t nParam1, uint32_t nParam2);
};

void CGuiMenuControl::OnControlActivated(uint32_t nParam1, uint32_t nParam2) {
    CGuiNotificationBar* pBar = m_pHost->GetGuiContext()->m_pSubSystem->m_pNotificationBar;
    if (pBar) {
        pBar->ShowStringRef(0x1fc1f);
    }
}
