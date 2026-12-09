// Function: je_ui_0056ff50
// Address:  0x0056ff50 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:41:19.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056ff50
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiOptionsMenu::OnRevertOptions` (0x0056ff50, 243 bytes) is a `__thiscall` UI event callback in `UI_GUI_Menus.cpp`. When the player cancels or reverts changes in the options screen, it triggers a button/panel fade animation, restores the saved `CGameOptions` snapshot back into the global client application, synchronizes live camera and engine settings, closes the options sub-screens, and returns to the parent menu when no overlay is active.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `EDI`): `CGuiOptionsMenu*` with `m_pPanelHolder` at `+0x28` (vtable slot 0 `GetPanel()`) and saved options snapshot `m_cSavedOptions` at `+0x22f4`.
 * - `pSender` (`void*`), `nEvent` (`int32_t`): Standard 2-argument GUI callback parameters (`ret 0x8`), unused by the handler body.
 * - `g_pClientExoApp` (0x0076c924): `+0xa0` `m_pClientState`, `+0xb4` `m_pGuiManager` (`+0x88` `m_nActiveOverlay`), `+0x604` embedded `CGameOptions m_cOptions` (`+0x1bc` `m_nAudioSetting`, `+0x1c0` `m_nCameraSensitivity`).
 * - `g_pExoBase` (0x0076c588): `+0x10` `m_pIni`.
 * - `CClientArea` (`+0x117c` `m_pCamera`) -> `CPlayerCamera` (`+0x14` `m_pSettings`) -> `CCameraSettings` (`+0xa8` `m_fSensitivity`).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves control `0x6a` from the menu panel (`0x0055d9f0`) and starts its fade animation at `+0x80` (`0x0052a640`) with parameters `(1.0f, 0.0f, 0.05f, 0.5f, 0, 1)`.
 * 2. Copies `m_cSavedOptions` back into `g_pClientExoApp->m_cOptions` (`0x00594170`) and applies the options (`0x00594d30`).
 * 3. Safely traverses `m_pClientState -> GetCurrentArea() (0x00424700) -> m_pCamera -> m_pSettings`; if all pointers are non-NULL, converts `m_nCameraSensitivity` via `fild`/`fstp` into `m_fSensitivity`.
 * 4. Applies `m_nAudioSetting` via `g_pExoBase->m_pIni` (`0x00659c80`).
 * 5. Closes GUI screens `0xd` and `0x7` (`0x005613a0`), and if `m_pGuiManager->m_nActiveOverlay == 0`, opens screen `0x8` with flag `0` (`0x005653b0`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - All four pointer dereferences in the live-camera update chain are guarded against NULL so reverting options from the main menu (outside gameplay) is safe.
 * - Because `OnRevertOptions` and `CGuiManager::OpenScreen` share identical 8-byte stack cleanup (`ret 0x8`) and void return type, MSVC 7.1 `/O2` rewrites the final call into an in-place tail call (`mov [esp+8], 0; mov [esp+4], 8; jmp 0x5653b0`) after popping `edi` and `esi`.
 */

class CGuiAnimation {
public:
    void StartAnimation(float fStart, float fEnd, float fRate, float fDuration, int32_t nMode, int32_t bActive);
};

class CGuiControl {
public:
    uint8_t       m_pad00[0x80];
    CGuiAnimation m_cAnimation;
};

class CGuiPanel {
public:
    CGuiControl* GetControlById(int32_t nControlId);
};

class CGuiPanelHolder {
public:
    virtual CGuiPanel* GetPanel();
};

class CCameraSettings {
public:
    uint8_t m_pad00[0xa8];
    float   m_fSensitivity;
};

class CPlayerCamera {
public:
    uint8_t          m_pad00[0x14];
    CCameraSettings* m_pSettings;
};

class CClientArea {
public:
    uint8_t        m_pad00[0x117c];
    CPlayerCamera* m_pCamera;
};

class CClientState {
public:
    CClientArea* GetCurrentArea();
};

class CGameOptions {
public:
    uint8_t m_pad00[0x1bc];
    int32_t m_nAudioSetting;
    int32_t m_nCameraSensitivity;

    void CopyFrom(const CGameOptions* pSource);
    void ApplyOptions();
};

class CGuiManager {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nActiveOverlay;

    void CloseScreen(int32_t nScreenId);
    void OpenScreen(int32_t nScreenId, int32_t bImmediate);
};

class CClientExoApp {
public:
    uint8_t       m_pad00[0xa0];
    CClientState* m_pClientState;
    uint8_t       m_padA4[0x10];
    CGuiManager*  m_pGuiManager;
    uint8_t       m_padB8[0x54c];
    CGameOptions  m_cOptions;
};

class CExoIni {
public:
    void ApplySetting(int32_t nValue);
};

class CExoBase {
public:
    uint8_t  m_pad00[0x10];
    CExoIni* m_pIni;
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;

class CGuiOptionsMenu {
public:
    uint8_t          m_pad00[0x28];
    CGuiPanelHolder* m_pPanelHolder;
    uint8_t          m_pad2c[0x22c8];
    CGameOptions     m_cSavedOptions;

    void OnRevertOptions(void* pSender, int32_t nEvent);
};

void CGuiOptionsMenu::OnRevertOptions(void* pSender, int32_t nEvent) {
    CGuiPanel* pPanel = m_pPanelHolder->GetPanel();
    CGuiControl* pControl = pPanel->GetControlById(0x6a);
    pControl->m_cAnimation.StartAnimation(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);

    CGameOptions* pOptions = &g_pClientExoApp->m_cOptions;
    pOptions->CopyFrom(&m_cSavedOptions);
    pOptions->ApplyOptions();

    CClientState* pState = g_pClientExoApp->m_pClientState;
    if (pState != 0) {
        CClientArea* pArea = pState->GetCurrentArea();
        if (pArea != 0) {
            CPlayerCamera* pCamera = pArea->m_pCamera;
            if (pCamera != 0) {
                CCameraSettings* pSettings = pCamera->m_pSettings;
                if (pSettings != 0) {
                    pSettings->m_fSensitivity = (float)pOptions->m_nCameraSensitivity;
                }
            }
        }
    }

    g_pExoBase->m_pIni->ApplySetting(pOptions->m_nAudioSetting);

    g_pClientExoApp->m_pGuiManager->CloseScreen(0xd);
    g_pClientExoApp->m_pGuiManager->CloseScreen(0x7);
    if (g_pClientExoApp->m_pGuiManager->m_nActiveOverlay == 0) {
        g_pClientExoApp->m_pGuiManager->OpenScreen(0x8, 0);
    }
}
