// Function: je_crt_0052d2a0
// Address:  0x0052d2a0 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:09:26.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d2a0
/*
 * Notes:
 * CGuiMenuPanel::OnUpdate performs deferred first-frame initialization and layout synchronization for a GUI menu panel once its backing screen manager reports ready, configuring the viewport camera, updating highlight/entry state, and optionally populating a screen-level subtitle widget.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiMenuPanel*`, `ecx`):
 *   - `vtable+0x3c`: `SetHighlightMode(int32_t bEnabled)` invoked with `(m_nPanelFlags >> 1) & 1`.
 *   - `+0x28`: `CGuiPanelHost* m_pHost` (virtual `GetScreenManager()` at `vtable+0x00`).
 *   - `+0x48`: `uint32_t m_nPanelFlags` (bit 1 controls highlight mode).
 *   - `+0xc8`: `int32_t m_bInitialized` (set to `1`).
 *   - `+0xe0`: `int32_t m_bHasSubtitle` (set to `1` when subtitle text is shown; triggers `UpdateSubtitleState(1)`).
 *   - `+0xf4`: `int32_t m_bPendingRefresh` (guard checked on entry, cleared to `0` at end).
 *   - `+0xf8`: `CPanelResetHelper m_ResetState` (`Reset()`).
 *   - `+0xfc`: `CExoString12 m_sSubtitleText` (12-byte string with copy constructor and non-trivial destructor).
 * - Globals: `g_nActiveScreenIndex` (`0x76cbd8`) indexing 48-byte (`0x30`) `g_aScreenTable[]` entries (`m_nScreenType` at `+0x14`, checked against `0x31`).
 * 
 * Algorithm and codegen notes:
 * - Returns immediately if `!m_bPendingRefresh` or `!m_pHost->GetScreenManager()->IsSceneReady()`.
 * - Resets `m_ResetState`, calls `ConfigureViewport(1, 0.5f, 0.5f, CVector(0.0f, 0.0f, 0.0f))`, marks `m_bInitialized = 1`, updates highlight mode, and calls `RefreshEntries()` and `RefreshSelection()`.
 * - On screen type `0x31`, looks up widget `0x31` via cached `CGuiScreenManager* pMgr` (keeping `call [eax]` ahead of `push 0x31`), and when `m_sSubtitleText.GetLength() > 0 && pWidget`, passes `m_sSubtitleText` by value (emitting the 4-byte `mov [esp+0x18], esp` slot due to `~CExoString12()`), shows the widget, and sets `m_bHasSubtitle = 1`.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CExoString12 {
public:
    uint32_t m_aData[3];
    CExoString12(const CExoString12& other);
    ~CExoString12();
    int32_t GetLength();
};

class CPanelResetHelper {
public:
    uint32_t m_nValue;
    void Reset();
};

class CGuiTextWidget {
public:
    void SetText(CExoString12 sText);
    void ShowWidget();
};

class CGuiScreenManager {
public:
    int32_t IsSceneReady();
    void ConfigureViewport(int32_t bEnable, float fCenterX, float fCenterY, CVector vOffset);
    CGuiTextWidget* FindWidgetById(int32_t nControlId);
};

class CGuiPanelHost {
public:
    virtual CGuiScreenManager* GetScreenManager() { return 0; }
};

struct CScreenTableEntry {
    uint8_t m_pad00[0x14];
    int32_t m_nScreenType;
    uint8_t m_pad18[0x18];
};

extern int32_t g_nActiveScreenIndex;
extern CScreenTableEntry g_aScreenTable[];

class CGuiMenuPanel {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void SetHighlightMode(int32_t bEnabled) {}

    uint8_t m_pad04[0x24];
    CGuiPanelHost* m_pHost;
    uint8_t m_pad2C[0x1c];
    uint32_t m_nPanelFlags;
    uint8_t m_pad4C[0x7c];
    int32_t m_bInitialized;
    uint8_t m_padCC[0x14];
    int32_t m_bHasSubtitle;
    uint8_t m_padE4[0x10];
    int32_t m_bPendingRefresh;
    CPanelResetHelper m_ResetState;
    CExoString12 m_sSubtitleText;

    void RefreshEntries();
    void RefreshSelection();
    void UpdateSubtitleState(int32_t bVisible);
    void OnUpdate(int32_t nUnused);
};

void CGuiMenuPanel::OnUpdate(int32_t nUnused) {
    if (!m_bPendingRefresh) {
        return;
    }

    if (!m_pHost->GetScreenManager()->IsSceneReady()) {
        return;
    }

    m_ResetState.Reset();
    m_pHost->GetScreenManager()->ConfigureViewport(1, 0.5f, 0.5f, CVector(0.0f, 0.0f, 0.0f));

    m_bInitialized = 1;
    SetHighlightMode((m_nPanelFlags >> 1) & 1);
    RefreshEntries();
    RefreshSelection();

    if (g_aScreenTable[g_nActiveScreenIndex].m_nScreenType == 0x31) {
        CGuiScreenManager* pMgr = m_pHost->GetScreenManager();
        CGuiTextWidget* pWidget = pMgr->FindWidgetById(0x31);
        if (m_sSubtitleText.GetLength() > 0 && pWidget) {
            pWidget->SetText(m_sSubtitleText);
            pWidget->ShowWidget();
            m_bHasSubtitle = 1;
        }
    }

    m_bPendingRefresh = 0;
    if (m_bHasSubtitle) {
        UpdateSubtitleState(1);
    }
}
