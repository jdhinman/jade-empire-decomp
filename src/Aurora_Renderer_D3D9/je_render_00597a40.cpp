// Function: je_render_00597a40
// Address:  0x00597a40 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:41:31.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597a40
/*
 * Notes:
 * Configures overlay/HUD render states, renders an active in-game movie overlay from GUI panel 0x41 if playing, and flushes render pass scope 6.
 * 
 * Subsystem & Role:
 * Part of the rendering HUD/overlay pass pipeline (`RenderOverlayAndMoviePass`). Resets key Direct3D render and blend states before rendering any active GUI movie overlay and executing a scoped render flush.
 * 
 * Parameters & Globals:
 * - No parameters; returns `0`.
 * - Global `g_pClientExoApp` (`0x76c924`) -> `m_pInGameGui` (`+0xb4`), exposing `FindPanelById(int)` (`0x55d9f0`). Panel `0x41` holds `COverlayMoviePlayer* m_pMoviePlayer` at `+0x10dc` (methods `IsPlaybackActive` at `0x67e710`, `RenderFrame` at `0x67e780`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `BeginOverlayRenderPass()` (`0x5d4890`), `SetRenderStateValue(0x16, 2)` (`0x4a33d0`), `SetBlendRenderModes(0, 4, 4)` (`0x597590`), `SetRenderStateValue(0x91, 0)`, and `SetRenderStateValue(0x93, 0)`.
 * 2. Queries panel `0x41` from `m_pInGameGui`; if the panel exists, its `m_pMoviePlayer` is non-NULL, and `IsPlaybackActive()` returns non-zero, calls `RenderFrame()`.
 * 3. Constructs a 4-byte stack-local `CRenderFlushScope(6)` (`0x459930`), calls `Flush()` (`0x459970`), and returns `0`.
 * 
 * Edge Cases & Invariants:
 * - Re-queries `FindPanelById(0x41)` at each step of the short-circuiting guard chain, safely skipping rendering if the panel or movie player is absent or inactive.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates the 4-byte `CRenderFlushScope` via `push ecx` / `pop ecx` and batches stack cleanup for the four `__cdecl` render-state calls into a single `add esp, 0x24`.
 */

extern "C" {
    void BeginOverlayRenderPass();
    void SetRenderStateValue(int nState, int nValue);
    void SetBlendRenderModes(int nStage, int nSrcMode, int nDstMode);
}

class COverlayMoviePlayer {
public:
    int IsPlaybackActive();
    void RenderFrame();
};

class CGuiOverlayPanel {
public:
    unsigned char m_pad00[0x10dc];
    COverlayMoviePlayer* m_pMoviePlayer;
};

class CInGameGuiManager {
public:
    CGuiOverlayPanel* FindPanelById(int nPanelId);
};

struct CClientExoAppStub {
    unsigned char m_pad00[0xb4];
    CInGameGuiManager* m_pInGameGui;
};

extern CClientExoAppStub* g_pClientExoApp;

class CRenderFlushScope {
public:
    int m_nState;

    CRenderFlushScope(int nMode);
    void Flush();
};

int RenderOverlayAndMoviePass() {
    BeginOverlayRenderPass();
    SetRenderStateValue(0x16, 2);
    SetBlendRenderModes(0, 4, 4);
    SetRenderStateValue(0x91, 0);
    SetRenderStateValue(0x93, 0);

    if (g_pClientExoApp->m_pInGameGui->FindPanelById(0x41) &&
        g_pClientExoApp->m_pInGameGui->FindPanelById(0x41)->m_pMoviePlayer &&
        g_pClientExoApp->m_pInGameGui->FindPanelById(0x41)->m_pMoviePlayer->IsPlaybackActive()) {
        g_pClientExoApp->m_pInGameGui->FindPanelById(0x41)->m_pMoviePlayer->RenderFrame();
    }

    CRenderFlushScope flushScope(6);
    flushScope.Flush();
    return 0;
}
