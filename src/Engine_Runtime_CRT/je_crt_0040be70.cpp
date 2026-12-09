// Function: je_crt_0040be70
// Address:  0x0040be70 (715 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:19:27.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040be70
/*
 * Notes:
 * Role & Subsystem:
 * CClientExoAppInternal::SetPauseState (__thiscall, 2 stack args, ret 0x8) in the client application / game loop subsystem. Transitions the client pause state, coordinating audio muting/pausing, dual render/simulation channels, pause overlay GUI screens, and global input capture.
 * 
 * Parameters & Key Struct Offsets:
 * - bPause ([esp+0xc]): target pause flag (non-zero to pause, 0 to resume).
 * - bUpdateGui ([esp+0x10]): whether to open/close pause GUI screen 0x3d and toggle banner 5 on screen 0x44.
 * - CClientExoAppInternal: m_bPaused (+0x3c), m_bPrevPaused (+0x40), m_bInCutscene (+0x48), m_pObjectMgr (+0xa0), m_pGuiManager (+0xb4), m_pSecondaryChan (+0xcc), m_pPrimaryChan (+0xd0), m_fSavedAudioVolume (+0xeba4).
 * - CAudioEngine::m_pSoundDevice (+0x1c8): virtual ISoundDevice interface with ResumeAll (+0x54), PauseAll (+0x58), SetVolume (+0xf8), and GetVolume (+0xfc).
 * 
 * Algorithm & Side Effects:
 * Guards unpausing during cutscenes (delegating to RequestUnpause(0,0) when the active area's +0x588 flag is clear) or when screen 0x5b is open. On pause entry, saves volume, pauses audio, and mutes to 0.0f; on state change, pauses or resumes both render channels and steps each twice by 1.0f. Updates m_bPaused, toggles screens 0x3d/0x44 (or restores volume/audio and calls OnAudioResumeHook on unpause), updates g_pInputSystem capture if GUI input capture (+0x88) is enabled, and mirrors m_bPaused into m_bPrevPaused.
 * 
 * Codegen Details:
 * Using an inline GetSoundDevice() getter on CAudioEngine causes MSVC 7.1 to load mov ecx,[eax+0x1c8] directly for all five virtual calls on ISoundDevice.
 */

#include "je_common.h"

extern void OnAudioResumeHook();

struct ISoundDevice {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void ResumeAll();          // +0x54 (slot 21)
    virtual void PauseAll();           // +0x58 (slot 22)
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void SetVolume(float fVol); // +0xf8 (slot 62)
    virtual float GetVolume();          // +0xfc (slot 63)
};

struct CActiveArea {
    unsigned char m_pad000[0x588];
    int m_bCanUnpauseBlock;            // 0x588
};

struct CAudioEngine {
    unsigned char m_pad000[0x1c8];
    ISoundDevice* m_pSoundDevice;      // 0x1c8

    ISoundDevice* GetSoundDevice() { return m_pSoundDevice; }
};

struct CGameObjectManager {
    CActiveArea* GetActiveArea();
    CAudioEngine* GetAudioEngine();
};

struct CGuiScreen {
    void ShowBanner(int nType, int nArg1, int nArg2, int nArg3, int nDuration);
    void HideBanner(int nType);
};

struct CGuiManager {
    unsigned char m_pad00[0x88];
    int m_bInputCaptureEnabled;        // 0x88

    CGuiScreen* GetScreen(int nScreenId);
    void OpenScreen(int nScreenId, int nParam);
    void CloseScreen(int nScreenId);
};

struct CRenderChannel {
    void Pause();
    void Resume();
    void Step(float fDelta);
};

struct CInputSystem {
    void ReleaseCapture(int nMode);
    void AcquireCapture();
};

extern CInputSystem* g_pInputSystem;

struct CClientExoAppInternal {
    unsigned char m_pad00[0x3c];
    int m_bPaused;                     // 0x3c
    int m_bPrevPaused;                 // 0x40
    unsigned char m_pad44[0x4];
    int m_bInCutscene;                 // 0x48
    unsigned char m_pad4c[0x54];
    CGameObjectManager* m_pObjectMgr;  // 0xa0
    unsigned char m_pada4[0x10];
    CGuiManager* m_pGuiManager;        // 0xb4
    unsigned char m_padb8[0x14];
    CRenderChannel* m_pSecondaryChan;  // 0xcc
    CRenderChannel* m_pPrimaryChan;    // 0xd0
    unsigned char m_padd4[0xead0];
    float m_fSavedAudioVolume;         // 0xeba4

    void RequestUnpause(int nArg0, int nArg1);
    void SetPauseState(int bPause, int bUpdateGui);
};

void CClientExoAppInternal::SetPauseState(int bPause, int bUpdateGui) {
    if (m_bInCutscene != 0) {
        if (!bPause) {
            if (m_pObjectMgr != 0 && m_pObjectMgr->GetActiveArea() != 0 && m_pObjectMgr->GetActiveArea()->m_bCanUnpauseBlock == 0) {
                RequestUnpause(0, 0);
            }
            return;
        }
    } else if (!bPause) {
        if (m_pGuiManager->GetScreen(0x5b) != 0) {
            return;
        }
    }

    if (bPause && m_bPaused == 0) {
        if (m_pObjectMgr != 0 && m_pObjectMgr->GetAudioEngine() != 0) {
            m_fSavedAudioVolume = m_pObjectMgr->GetAudioEngine()->GetSoundDevice()->GetVolume();
            m_pObjectMgr->GetAudioEngine()->GetSoundDevice()->PauseAll();
            m_pObjectMgr->GetAudioEngine()->GetSoundDevice()->SetVolume(0.0f);
        }
    }

    if (m_bPaused != bPause && m_pPrimaryChan != 0) {
        if (bPause) {
            m_pPrimaryChan->Pause();
            m_pPrimaryChan->Step(1.0f);
            m_pPrimaryChan->Step(1.0f);
            m_pSecondaryChan->Pause();
            m_pSecondaryChan->Step(1.0f);
            m_pSecondaryChan->Step(1.0f);
        } else {
            m_pPrimaryChan->Resume();
            m_pPrimaryChan->Step(1.0f);
            m_pPrimaryChan->Step(1.0f);
            m_pSecondaryChan->Resume();
            m_pSecondaryChan->Step(1.0f);
            m_pSecondaryChan->Step(1.0f);
        }
    }

    m_bPaused = bPause;
    if (bPause) {
        if (bUpdateGui) {
            if (m_pGuiManager->GetScreen(0x3d) == 0) {
                m_pGuiManager->OpenScreen(0x3d, 0);
            }
            if (m_pGuiManager->GetScreen(0x44) != 0) {
                m_pGuiManager->GetScreen(0x44)->ShowBanner(5, 0, 0, 0, -1);
            }
        }
    } else {
        if (m_pObjectMgr != 0 && m_pObjectMgr->GetAudioEngine() != 0 && m_pObjectMgr->GetAudioEngine()->m_pSoundDevice != 0) {
            m_pObjectMgr->GetAudioEngine()->GetSoundDevice()->SetVolume(m_fSavedAudioVolume);
            m_pObjectMgr->GetAudioEngine()->GetSoundDevice()->ResumeAll();
            OnAudioResumeHook();
        }
        if (m_pGuiManager->GetScreen(0x44) != 0) {
            m_pGuiManager->GetScreen(0x44)->HideBanner(5);
        }
        if (bUpdateGui) {
            if (m_pGuiManager->GetScreen(0x3d) != 0) {
                m_pGuiManager->CloseScreen(0x3d);
            }
        }
    }

    if (m_pGuiManager->m_bInputCaptureEnabled != 0 && g_pInputSystem != 0) {
        if (m_bPaused != 0) {
            g_pInputSystem->ReleaseCapture(0);
        } else {
            g_pInputSystem->AcquireCapture();
        }
    }
    m_bPrevPaused = m_bPaused;
}
