// Function: je_crt_004e9410
// Address:  0x004e9410 (500 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:42:09.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9410
/*
 * Notes:
 * Updates the player creature's low-health heartbeat audio and controller rumble feedback (`CreatureObject::UpdateLowHealthFeedback`, 500 B).
 * 
 * Guards: returns immediately if `g_pClientApp->GetGameWorld()->m_nPauseCount` (+0x1ec) > 0, `m_bIsPlayerControlled` (+0x588) is 0, or the active GUI screen (`m_pGuiManager->m_pActiveScreen`, +0x50) has `m_bShowHud` (+0xe0) == 0.
 * 
 * Algorithm & side effects:
 * - Computes `fHealthRatio = (float)(int)m_fCurrentHealth / (float)GetMaxHealth()`, truncating `m_fCurrentHealth` (+0x470) to int and dividing by unsigned max health from vtable +0xe0.
 * - When `fHealthRatio < 0.3f`: starts `"gui_heartbeat"` on `m_heartbeatSound` (+0x127c) if `m_bIsPlaying` (+0x1294) is 0, updates its `"health"` parameter (by-value 12-byte `ExoString`) with `fHealthRatio`, stops any active rumble (`m_nRumbleEffectId` >= 0 at +0x12d8), and starts rumble `27 - (int)(fHealthRatio * -10.0f)` via `m_pInputManager` (+0xc4).
 * - When `fHealthRatio >= 0.3f`: stops `m_heartbeatSound` and resets any active rumble to -1.
 * 
 * Codegen: inline `GetGameWorld()`/`GetGuiManager()` align prologue scratch allocation (`ecx`), and implicit `"health"` constructs `ExoString` directly in the stack argument slot.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString(const char* szText);
    ~ExoString();
};

struct SoundInstance {
    uint8_t m_pad00[0x18];
    uint32_t m_bIsPlaying;

    void Stop(int bImmediate);
};

struct SoundSystem {
    void PlaySound(SoundInstance* pSound, const ExoString* pName, int nChannel, int nParam1, int nParam2);
    void SetSoundParam(SoundInstance* pSound, ExoString sParamName, float fValue, int nFlag);
};

struct GameWorld {
    uint8_t m_pad000[0x1ec];
    uint32_t m_nPauseCount;
};

struct ActiveGuiScreen {
    uint8_t m_pad00[0xe0];
    uint32_t m_bShowHud;
};

struct GuiManager {
    uint8_t m_pad00[0x50];
    ActiveGuiScreen* m_pActiveScreen;
};

struct InputManager {
    void StopRumble(int nEffectId);
    void StartRumble(int nEffectId, int nParam1, int nParam2);
};

struct ClientApp {
    uint8_t m_pad00[0xa0];
    GameWorld* m_pGameWorld;
    uint8_t m_padA4[0x10];
    GuiManager* m_pGuiManager;
    uint8_t m_padB8[0x0c];
    InputManager* m_pInputManager;

    GameWorld* GetGameWorld() { return m_pGameWorld; }
    GuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern ClientApp* g_pClientApp;
extern SoundSystem* g_pSoundSystem;

struct CreatureObject {
    uint8_t m_pad000[0x46c];
    float m_fCurrentHealth;
    uint8_t m_pad474[0x588 - 0x474];
    uint32_t m_bIsPlayerControlled;
    uint8_t m_pad58c[0x127c - 0x58c];
    SoundInstance m_heartbeatSound;
    uint8_t m_pad1298[0x12d8 - 0x127c - sizeof(SoundInstance)];
    int32_t m_nRumbleEffectId;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual uint32_t GetMaxHealth();

    void UpdateLowHealthFeedback();
};

void CreatureObject::UpdateLowHealthFeedback() {
    if (g_pClientApp->GetGameWorld()->m_nPauseCount > 0) {
        return;
    }
    if (!m_bIsPlayerControlled) {
        return;
    }
    ActiveGuiScreen* pScreen = g_pClientApp->GetGuiManager()->m_pActiveScreen;
    if (pScreen && !pScreen->m_bShowHud) {
        return;
    }

    float fHealthRatio = (float)(int)m_fCurrentHealth / (float)GetMaxHealth();
    if (fHealthRatio < 0.3f) {
        if (!m_heartbeatSound.m_bIsPlaying) {
            ExoString sSound("gui_heartbeat");
            g_pSoundSystem->PlaySound(&m_heartbeatSound, &sSound, -1, 0, 0);
        }
        g_pSoundSystem->SetSoundParam(&m_heartbeatSound, "health", fHealthRatio, 0);
        if (m_nRumbleEffectId >= 0) {
            g_pClientApp->m_pInputManager->StopRumble(m_nRumbleEffectId);
        }
        m_nRumbleEffectId = 27 - (int)(fHealthRatio * -10.0f);
        g_pClientApp->m_pInputManager->StartRumble(m_nRumbleEffectId, 0, 1);
        return;
    }

    m_heartbeatSound.Stop(1);
    if (m_nRumbleEffectId >= 0) {
        g_pClientApp->m_pInputManager->StopRumble(m_nRumbleEffectId);
        m_nRumbleEffectId = -1;
    }
}
