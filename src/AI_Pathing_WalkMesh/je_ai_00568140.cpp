// Function: je_ai_00568140
// Address:  0x00568140 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:46:24.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00568140
/*
 * Notes:
 * WalkMeshPanelController::sub_00568140 configures in-game UI panel 7 (walkmesh/debug panel) in Jade Empire Aurora/BioWare engine: opens panel 7 via AppServices->GuiManager, fetches UiPanel*, copies 12-byte UiTextParam title into SetTitle (copy-ctor + EH unwind with fs:0 cookie, dtor at end), wires three UiEventDispatcher callbacks at +0x2c4 (event 5 -> OnEvent5, 9 -> OnEvent9, 0x29/41 -> OnEvent41, each getting 'this' as target and a static handler addr), then SetVisible(1). __thiscall, this=WalkMeshPanelController* (m_pServices at +0x28), title passed by value on stack (ret 0xc). Callers: je_crt_00568210. For modders: panel 7 id, event ids 5/9/41 and title struct layout (3x uint32, likely string ptr/len/cap) are the hooks to retheme or intercept walkmesh UI; callbacks are static addrs so redirect via RegisterCallback args. MSVC 2003 codegen quirk documented: chained a->b()->c(imm) pushes imm before inner call, so second call needs a GuiManager* temp to get call-before-push order.
 */

#include "je_common.h"
struct UiTextParam {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    UiTextParam(const UiTextParam &other);
    ~UiTextParam();
};
struct UiEventDispatcher {
    void RegisterCallback(int32_t eventId, void *target, void *handler);
};
struct UiPanel {
    uint8_t m_pad00[0x2c4];
    UiEventDispatcher m_events;
    void SetTitle(UiTextParam title);
    void SetVisible(int32_t visible);
};
struct GuiManager {
    void OpenPanel(int32_t panelId, int32_t flag);
    UiPanel *GetPanel(int32_t panelId);
};
struct AppServices {
    virtual GuiManager *GetGuiManager();
};
extern void OnEvent5();
extern void OnEvent9();
extern void OnEvent41();
struct WalkMeshPanelController {
    uint8_t m_pad00[0x28];
    AppServices *m_pServices;
    void sub_00568140(UiTextParam title);
};
void WalkMeshPanelController::sub_00568140(UiTextParam title) {
    m_pServices->GetGuiManager()->OpenPanel(7, 0);
    GuiManager *gui = m_pServices->GetGuiManager();
    UiPanel *panel = gui->GetPanel(7);
    panel->SetTitle(title);
    panel->m_events.RegisterCallback(5, this, (void *)&OnEvent5);
    panel->m_events.RegisterCallback(9, this, (void *)&OnEvent9);
    panel->m_events.RegisterCallback(0x29, this, (void *)&OnEvent41);
    panel->SetVisible(1);
}
