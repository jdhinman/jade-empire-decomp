// Function: je_ui_005730b0
// Address:  0x005730b0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:49.830Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005730b0
/*
 * Notes:
 * Options-panel confirm handler. The first stack argument is unused; the second is the GUI event code. The handler runs only when the event is the click code 1 or the relocated confirm sentinel whose address is compared as an immediate. On match it loads the container pointer at this+0x28, calls vtable slot 0 with selector 1 to obtain a MenuPanel, and invokes ResetState (0x0051bf00) on that panel. It then calls OnBackPressed (0x00572f40) on the options panel itself, which either prompts to save dirty settings or fades the panel closed. Non-confirm events return immediately with no side effects. The container and returned panel are not null-checked. Mods that remap confirm input must preserve both the numeric 1 path and the sentinel-address path, because keyboard/gamepad confirm often arrives as the sentinel rather than 1.
 */

#include "je_common.h"

struct MenuPanel {
    void ResetState();
};
struct MenuContainer {
    virtual MenuPanel* GetPanel(int index);
};
extern int g_msgAddr;
struct OptionsPanel {
    char pad[0x28];
    MenuContainer* m_pContainer;
    void OnBackPressed();
    void OnConfirmEvent(int nUnused, int nEvent);
};
void OptionsPanel::OnConfirmEvent(int nUnused, int nEvent) {
    if (nEvent == 1 || nEvent == (int)&g_msgAddr) {
        m_pContainer->GetPanel(1)->ResetState();
        OnBackPressed();
    }
}
