// Function: je_ui_00573240
// Address:  0x00573240 (1108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:36:49.593Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573240
/*
 * Notes:
 * UI_GUI_Menus.cpp — InGameMenu::OnControlEvent(UIControl* control, uint32_t eventType) (CPanelMenu::OnSelectButton, VA 0x00573240, 1108 bytes). Dispatches button-press and selection events for the in-game pause/main menu panel, routing control IDs to panel transitions, save-game availability checks, and quit-confirmation dialogs. Calling convention & registers: __thiscall (this in ECX -> ESI, 2 stack args control and eventType, ret 0x8) with MSVC EH frame (sub esp, 0x0c for local MenuString in case 0x3d5d), preserving EBP (=1), ESI (this), and EDI (g_pAppManager across the switch, later msgBox). Struct layouts & offsets: InGameMenu holds MenuOwner* m_pOwner at +0x28 (vtable slot 0 GetGuiManager); UIControl holds virtual IsEnabled() at vtable +0x48 and uint32_t m_nControlId at +0x298; AppManager (g_pAppManager) holds ClientInternal* m_pClientInternal at +0xA0 (-> GameModule* at +0x120 -> uint8_t m_bFlag2AAE0 at +0x2AAE0), GuiManager* m_pGuiMan at +0xB4, AudioSubSystem m_audioSub at +0xDC, and uint32_t m_nFieldED48 at +0xED48; GuiManager holds void* m_pActiveModal at +0x88; Panel holds EventDispatcher at +0x2C4, ButtonControl m_btnOk at +0x550, ButtonControl m_btnCancel at +0x814, and uint32_t m_nField1090 at +0x1090. Control ID routing & invariants: ignores events other than 1 or &g_Singleton and disabled controls. Cases 0x84/0x85/0x95/0x96/0x97 check menu/sub lock flags, optionally close panel 8 if no modal is active, and open target panels 0x9/0x69/0xb/0xc/0xd via a shared OpenPanel tail. Case 0x3d5d validates save state via CheckSaveGameState; on failure opens panel 7 (asserting at line 0x263, StrRef 0x1FE54, single-button mode), otherwise opens loading panel 0x41, sets loading text, renders a frame while m_nFieldED48=1, updates panel 0x41, clears g_Singleton, resets audio params (-1, -1), and resets g_pAudioManager3. Case 0x67d4 opens quit-confirmation panel 7 (asserting at line 0x243, StrRefs 0x8980/0x8981 and 0x406D or 0xA67C, callbacks 5/9/0x29) when unlocked, or falls back to owner panel 0x4E with callback 5. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: qualifying m_pGuiMan as GuiManager* volatile acts as a cast-free CSE barrier so c2 caches g_pAppManager in EDI, keeps noModal in ECX, and reloads [edi+0xb4] across all five ClosePanel/OpenPanel cases; caching GuiManager* pOwnerGui = m_pOwner->GetGuiManager() before GetPanel(0x4e) schedules call [eax] ahead of push 0x4e at L162 for a 285/285 (100%) match.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* expr);
};

struct AssertSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    AssertLogger* m_pLogger;
};

struct MenuString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    MenuString(const char* text);
    ~MenuString();
};

struct ButtonControl {
    void SetStrRef(uint32_t strRef);
};

struct EventDispatcher {
    void RegisterCallback(uint32_t eventId, void* target, void (*callback)());
};

struct Panel {
    uint8_t m_pad00[0x2c4];
    EventDispatcher m_dispatcher;
    uint8_t m_pad2c5[0x550 - 0x2c5];
    ButtonControl m_btnOk;
    uint8_t m_pad551[0x814 - 0x551];
    ButtonControl m_btnCancel;
    uint8_t m_pad815[0x1090 - 0x815];
    uint32_t m_nField1090;

    void SetMessageStrRef(uint32_t strRef);
    void SetSingleButtonMode(int32_t mode);
    void RegisterPanelCallback(uint32_t eventId, void* target, void (*callback)());
    void SetStatusText(const MenuString& text);
};

struct GuiManager {
    uint8_t m_pad00[0x88];
    void* m_pActiveModal;
    void* GetActiveModal() { return m_pActiveModal; }

    void ClosePanel(uint32_t panelId);
    void OpenPanel(uint32_t panelId, int32_t param);
    Panel* GetPanel(uint32_t panelId);
    void UpdatePanel(uint32_t panelId);
};

struct GameModule {
    uint8_t m_pad00[0x2aae0];
    uint8_t m_bFlag2AAE0;
};

struct ClientInternal {
    uint8_t m_pad00[0x120];
    GameModule* m_pModule;
};

struct AudioSubSystem {
    void SetParamA(int32_t val);
    void SetParamB(int32_t val);
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    ClientInternal* m_pClientInternal;
    uint8_t m_padA4[0x10];
    GuiManager* volatile m_pGuiMan;
    GuiManager* GetGuiManager() { return m_pGuiMan; }
    uint8_t m_padB8[0xdc - 0xb8];
    AudioSubSystem m_audioSub;
    uint8_t m_padDD[0xed48 - 0xdd];
    uint32_t m_nFieldED48;
};

struct AudioManager {
    uint8_t m_pad00[0xdc];
    AudioSubSystem m_sub;
    void ResetState(int32_t val);
};

struct GlobalSingleton {
    void Clear();
};

struct MenuOwner {
    virtual GuiManager* GetGuiManager();
};

struct UIControl {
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
    virtual int32_t IsEnabled();

    uint8_t m_pad04[0x294];
    uint32_t m_nControlId;
};

extern AppManager* g_pAppManager;
extern AssertSystem* g_pAssertSystem;
extern AudioManager* g_pAudioManager3;
extern GlobalSingleton g_Singleton;

extern int32_t g_nMenuLockFlag;
extern int32_t g_nSubLockFlag;

extern const char g_szAssertFile[];
extern const char g_szSaveCheckA[];
extern const char g_szSaveCheckB[];
extern const char g_szLoadingText[];

extern void CallbackQuit();

extern "C" int32_t CheckSaveGameState(const char* a, const char* b, int32_t c, int32_t d, int32_t e);
extern "C" void RefreshDisplayFrame(int32_t a, int32_t b);

struct InGameMenu {
    uint8_t m_pad00[0x28];
    MenuOwner* m_pOwner;

    void OnControlEvent(UIControl* control, uint32_t eventType);
};

void InGameMenu::OnControlEvent(UIControl* control, uint32_t eventType) {
    if (eventType != 1 && eventType != (uint32_t)&g_Singleton) {
        return;
    }

    if (!control->IsEnabled()) {
        return;
    }

    uint32_t controlId = control->m_nControlId;
    int32_t noModal = (g_pAppManager->m_pGuiMan->GetActiveModal() == 0);

    switch (controlId) {
        case 0x84:
            if (g_nMenuLockFlag != 1) {
                if (noModal) {
                    g_pAppManager->m_pGuiMan->ClosePanel(8);
                }
                g_pAppManager->m_pGuiMan->OpenPanel(0x9, 0);
            }
            break;

        case 0x85:
            if (g_nMenuLockFlag != 1) {
                if (noModal) {
                    g_pAppManager->m_pGuiMan->ClosePanel(8);
                }
                g_pAppManager->m_pGuiMan->OpenPanel(0x69, 0);
            }
            break;

        case 0x95:
            if (g_nMenuLockFlag != 1 && g_nSubLockFlag == 0) {
                if (noModal) {
                    g_pAppManager->m_pGuiMan->ClosePanel(8);
                }
                g_pAppManager->m_pGuiMan->OpenPanel(0xb, 0);
            }
            break;

        case 0x96:
            if (g_nMenuLockFlag != 1) {
                if (noModal) {
                    g_pAppManager->m_pGuiMan->ClosePanel(8);
                }
                g_pAppManager->m_pGuiMan->OpenPanel(0xc, 0);
            }
            break;

        case 0x97:
            if (g_nMenuLockFlag != 1) {
                if (noModal) {
                    g_pAppManager->m_pGuiMan->ClosePanel(8);
                }
                g_pAppManager->m_pGuiMan->OpenPanel(0xd, 0);
            }
            break;

        case 0x3d5d:
            if (CheckSaveGameState(g_szSaveCheckA, g_szSaveCheckB, 0, 0, 1)) {
                g_pAppManager->m_pGuiMan->OpenPanel(7, 0);
                Panel* msgBox = g_pAppManager->m_pGuiMan->GetPanel(7);
                if (msgBox == 0) {
                    g_pAssertSystem->m_pLogger->Report(0x263, g_szAssertFile, 0);
                }
                msgBox->SetMessageStrRef(0x1fe54);
                msgBox->SetSingleButtonMode(1);
            } else {
                g_pAppManager->m_pGuiMan->OpenPanel(0x41, 0);
                { MenuString statusText(g_szLoadingText); g_pAppManager->GetGuiManager()->GetPanel(0x41)->SetStatusText(statusText); }
                g_pAppManager->m_pGuiMan->GetPanel(0x41)->m_nField1090 = 0;
                g_pAppManager->m_nFieldED48 = 1;
                RefreshDisplayFrame(0, 1);
                g_pAppManager->m_pGuiMan->UpdatePanel(0x41);
                g_pAppManager->m_nFieldED48 = 0;
            }
            g_Singleton.Clear();
            g_pAppManager->m_audioSub.SetParamA(-1);
            g_pAppManager->m_audioSub.SetParamA(-1);
            g_pAudioManager3->ResetState(0);
            break;

        case 0x67d4:
            if (g_nMenuLockFlag == 0 && g_nSubLockFlag == 0) {
                g_pAppManager->m_pGuiMan->OpenPanel(7, 0);
                Panel* msgBox = g_pAppManager->m_pGuiMan->GetPanel(7);
                if (msgBox == 0) {
                    g_pAssertSystem->m_pLogger->Report(0x243, g_szAssertFile, 0);
                }
                msgBox->m_btnOk.SetStrRef(0x8980);
                msgBox->m_btnCancel.SetStrRef(0x8981);
                GameModule* mod = g_pAppManager->m_pClientInternal->m_pModule;
                if (mod != 0 && mod->m_bFlag2AAE0 != 0) {
                    msgBox->SetMessageStrRef(0x406d);
                } else {
                    msgBox->SetMessageStrRef(0xa67c);
                }
                msgBox->m_dispatcher.RegisterCallback(5, this, CallbackQuit);
                msgBox->m_dispatcher.RegisterCallback(9, this, CallbackQuit);
                msgBox->m_dispatcher.RegisterCallback(0x29, this, CallbackQuit);
            } else {
                m_pOwner->GetGuiManager()->OpenPanel(0x4e, 0);
                GuiManager* pOwnerGui = m_pOwner->GetGuiManager();
                Panel* altPanel = pOwnerGui->GetPanel(0x4e);
                altPanel->RegisterPanelCallback(5, this, CallbackQuit);
            }
            break;
    }
}
