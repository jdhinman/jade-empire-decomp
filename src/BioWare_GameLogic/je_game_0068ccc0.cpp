// Function: je_game_0068ccc0
// Address:  0x0068ccc0 (605 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:21.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068ccc0
/*
 * Notes:
 * Purpose: GameController::sub_0068ccc0 delegates to the base event handler (je_game_0068a5d0) and, when handled, updates the game overlay (je_game_00682460) and checks whether the overlay timer at GameManager+0x434 equals 0.0f. When the timer is zero, it displays UI panel 0x42 via AppRoot->m_pGuiManager (AppRoot+0xB4), populates it with TLK string reference 0x1D28A (119434) using a 5.0-second display duration (UIPanel+0x74) and 0.5-second fade (je_game_00513cd0), dynamically resizes both the panel and its embedded child text component (UIPanel+0xD4) via vtable slot 1 (+0x04) based on border padding (UIPanel+0x1C4, +5 px) and measured text height (UIPanel+0x230), fetches TLK entry 0x1D28A from AppRoot->m_pTlkTable (AppRoot+0xBC, clearing flag at +0x0C) to trigger voiceover playback (je_game_00681db0) and a notification sound effect (je_crt_0066f2f0, channel -1), starts a 2.0-second timer on GameManager+0x448, resets subsystem state at GameManager+0x20E88, and clears pause state via je_game_006823c0(0).
 * 
 * Key struct layouts & ABI/codegen notes: Standard __thiscall (1 stack arg, ret 0x4, 0x50 local frame) with MSVC /EHsc SEH frame tracking four destructor states: LocText (20B: 12B BioString + strRef at +0x0C + flag=1 at +0x10, state 0), TlkEntry (16B: 12B BioString + voiceId at +0x0C, state 1), unnamed temporary BioString for voice (state 2, passed via ctor return eax), and a block-scoped BioString for sound (state 3, reusing slot -0x5C while taking its address via lea). Using an inline 4-arg UIRect constructor matches the right-to-left evaluation order (bottom in eax, right in ecx) before setting child extent. Edge cases: returns false immediately if the base handler returns false, and skips panel/audio setup while still returning true if the overlay timer at +0x434 is non-zero or NaN (fucompp + test ah, 0x44 + jp).
 */

#include "je_common.h"

struct BioString {
    char* data;
    uint32_t length;
    uint32_t capacity;
    BioString();
    BioString(uint32_t id);
    BioString(const char* str);
    ~BioString();
    void Assign(const char* str);
};

struct LocText {
    BioString text;
    uint32_t strRef;
    int32_t flag;
    LocText() : flag(1) {}
};

struct TlkEntry {
    BioString text;
    uint32_t voiceId;
};

struct UIRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    UIRect() {}
    UIRect(int32_t l, int32_t t, int32_t r, int32_t b) : left(l), top(t), right(r), bottom(b) {}
};

struct UIBorder {
    int32_t GetPadding();
};

struct UITextLayout {
    int32_t MeasureHeight(int32_t maxWidth);
};

struct UIComponent {
    virtual void Destroy();
    virtual void SetExtent(const UIRect* rect);
};

struct UIPanel : UIComponent {
    UIRect m_rect;
    uint8_t m_pad14[0x60];
    float m_fDisplayDuration;
    uint8_t m_pad78[0x5C];
    UIComponent m_childText;
    uint8_t m_padD8[0xEC];
    UIBorder m_border;
    uint8_t m_pad1C5[0x6B];
    UITextLayout m_textLayout;

    void SetText(const LocText* loc);
    void SetFadeTime(float seconds);
};

struct GuiManager {
    void ShowPanel(int32_t panelId, int32_t flag);
    UIPanel* GetPanel(int32_t panelId);
};

struct TlkTable {
    uint8_t m_pad00[0x0C];
    uint8_t m_bUseAlt;
    void Fetch(uint32_t strRef, TlkEntry* outEntry, int32_t arg3, int32_t arg4);
};

struct AppRoot {
    uint8_t m_pad00[0xB4];
    GuiManager* m_pGuiManager;
    uint8_t m_padB8[0x04];
    TlkTable* m_pTlkTable;
};

struct SubSystem448 {
    void StartTimer(float duration, int32_t flag);
};

struct SubSystem20E88 {
    void ResetState();
};

struct GameManager {
    uint8_t m_pad00[0x434];
    float m_fOverlayTimer;
    uint8_t m_pad438[0x10];
    SubSystem448 m_sub448;
    uint8_t m_pad449[0x20A3F];
    SubSystem20E88 m_sub20E88;

    void UpdateOverlay();
    void PlayVoice(const BioString& voice);
    void PlaySound(const BioString& sound, int32_t channel);
    void SetPauseState(int32_t state);
};

extern AppRoot* g_pApp;
extern GameManager* g_pGame;

struct GameController {
    bool HandleBaseEvent(int32_t arg);
    bool sub_0068ccc0(int32_t arg);
};

bool GameController::sub_0068ccc0(int32_t arg) {
    bool handled = HandleBaseEvent(arg);
    if (handled) {
        g_pGame->UpdateOverlay();
        if (g_pGame->m_fOverlayTimer == 0.0f) {
            g_pApp->m_pGuiManager->ShowPanel(0x42, 0);
            UIPanel* panel = g_pApp->m_pGuiManager->GetPanel(0x42);
            UIRect panelRect = panel->m_rect;
            LocText locText;
            locText.strRef = 0x1D28A;
            locText.text.Assign("");
            panel->SetText(&locText);
            panel->m_fDisplayDuration = 5.0f;
            panel->SetFadeTime(0.5f);
            int32_t pad = panel->m_border.GetPadding() + 5;
            panelRect.bottom = panel->m_textLayout.MeasureHeight(-1) + pad * 2;
            panel->SetExtent(&panelRect);
            UIRect childRect(pad, pad, panelRect.right - pad, panelRect.bottom - pad);
            UIComponent* child = &panel->m_childText;
            child->SetExtent(&childRect);
            TlkEntry entry;
            TlkTable* tlk = g_pApp->m_pTlkTable;
            tlk->m_bUseAlt = 0;
            tlk->Fetch(0x1D28A, &entry, 0, 0);
            g_pGame->PlayVoice(BioString(entry.voiceId));
            {
                BioString soundName("gui_notify");
                g_pGame->PlaySound(soundName, -1);
            }
            g_pGame->m_sub448.StartTimer(2.0f, 1);
            g_pGame->m_sub20E88.ResetState();
            g_pGame->SetPauseState(0);
        }
    }
    return handled;
}
