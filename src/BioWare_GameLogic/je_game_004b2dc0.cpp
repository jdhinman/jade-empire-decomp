// Function: je_game_004b2dc0
// Address:  0x004b2dc0 (2123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:09:50.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2dc0
/*
 * Notes:
 * CArea::LoadAreaResources(int nParam1, int nParam2) (0x004b2dc0, 2,123 bytes, __thiscall, ret 0x8) orchestrates loading all game-object categories, pathfinding geometry, HUD panels, and global/area-specific audio banks during a Jade Empire area transition.
 * 
 * Key struct layouts and globals:
 * - CArea: +0x08 m_oidSelf (uint32_t), +0x0c m_resAreaName (CResRef, 16 B), +0x20 m_resRef (CResRef, 16 B), +0x244 m_pPathfinder (CAreaPathfinder*, 0x1c B allocated via operator new).
 * - CClientExoApp (g_pClientExoApp): +0xa0 m_pInternal (CClientExoAppInternal*), +0xb4 m_pPanelManager (CGuiPanelManager*).
 * - CGameCreature: +0x08 m_oidSelf, +0x20 m_resRef.
 * - CAudioSystem (g_pAudioSystem): +0x70 m_sAreaDataDir (CExoString).
 * - g_bUseFastLoad (global int): selects fast-load path vs progressive loading-bar path.
 * 
 * Algorithm and side effects:
 * 1. Loads 9 object categories in fixed order {0x4, 0x8, 0x9, 0xb, 0xc, 0xd, 0xe, 0xf, 0x2}. When g_bUseFastLoad != 0, calls LoadObjectTypeFast(type, 0) without progress updates; otherwise calls LoadObjectType(type, 1) and steps loading screen panel 0x41 + RenderLoadingFrame(0, 1) after each category.
 * 2. Fetches the controlled player creature via m_pInternal->GetControlledCreature(), calls SetArea(nParam2), and registers both the player and this CArea via m_pInternal->RegisterObject(&resRef, oid, 1).
 * 3. Calls FinalizeAreaGeometry(), constructs m_pPathfinder = new CAreaPathfinder(this), steps loading progress, and yields once with KERNEL32!Sleep(0).
 * 4. Creates HUD panels 0x27 and 0x44, initializes/refreshes HUD panels, shows panel 0x27 via virtual SetVisible(1) (+0x3c), and lazily creates panel 0x21 if absent.
 * 5. Sets CSoundManager volume scale to 0.9f (0x3f666666), formats "HD0:\\Data\\%s\\" from m_resAreaName into g_pAudioSystem->m_sAreaDataDir, steps loading progress, and loads wave+sound bank pairs for "FOOTSTEPS", "BODYFALLS", and "AMBIENTCREATURE".
 * 6. Copies m_resRef into a CExoString and loads area-specific bank pairs: "J05PLCE" for j04_scholar/j05_throne, "J04ARENABRNZ" for j04_arena_silv, "J04NECRP" for j04_lotus/j06_outercourt, and "J04LOTUS" for j04_necropolis, followed by a final loading-bar step.
 * 
 * Compiler codegen notes:
 * Scoped named CExoString locals for each LoadWaveBank/LoadSoundBank call share a single 12-byte stack slot inside the 0x24-byte SEH frame while emitting lea+push (instead of reusing ctor eax), and local oid/internal caches around the two RegisterObject calls lock MSVC 7.1's exact scratch-register phase across all 572 instructions.
 */

#include "je_common.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class CResRefLocal {
public:
    int m_nData[4];
    const char* CStr() const;
};

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szText);
    CExoStringLocal(const CResRefLocal& res);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    int operator==(const char* szOther) const;
};

extern void FormatExoString(CExoStringLocal* pOut, const char* szFmt, ...);
extern void RenderLoadingFrame(int nParam1, int nParam2);

class CGuiPanelBase {
public:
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
    virtual void SetVisible(int bVisible);

    void StepProgress();
};

class CGuiPanelManager {
public:
    CGuiPanelBase* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int nFlags);
    void InitHudPanels();
    void RefreshPanels();
};

class CGameCreature {
public:
    int m_nPad00[2];
    uint32_t m_oidSelf;
    int m_nPad0C[5];
    CResRefLocal m_resRef;

    void SetArea(int nAreaArg);
};

class CClientExoAppInternal {
public:
    CGameCreature* GetControlledCreature();
    void RegisterObject(CResRefLocal* pResRef, uint32_t oid, int bFlag);
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientExoAppInternal* m_pInternal;
    int m_nPadA4[4];
    CGuiPanelManager* m_pPanelManager;
};

extern CClientExoApp* g_pClientExoApp;

class CSoundManager {
public:
    void SetVolumeScale(float fScale);
    void LoadWaveBank(const CExoStringLocal& sName, int bFlag);
    void LoadSoundBank(const CExoStringLocal& sName, int bFlag);
};

extern CSoundManager* g_pSoundManager;

class CAudioSystem {
public:
    int m_nPad00[28];
    CExoStringLocal m_sAreaDataDir;
};

extern CAudioSystem* g_pAudioSystem;
extern int g_bUseFastLoad;

class CArea;

class CAreaPathfinder {
public:
    int m_nPad00[7];
    CAreaPathfinder(CArea* pArea);
};

class CArea {
public:
    int m_nPad00[2];
    uint32_t m_oidSelf;
    CResRefLocal m_resAreaName;
    int m_nPad1C;
    CResRefLocal m_resRef;
    int m_nPad30[133];
    CAreaPathfinder* m_pPathfinder;

    void LoadObjectTypeFast(int nType, int bFlag);
    void LoadObjectType(int nType, int bFlag);
    void FinalizeAreaGeometry();

    inline void StepLoadingProgress() {
        if (g_pClientExoApp->m_pPanelManager->GetPanel(0x41) != 0) {
            g_pClientExoApp->m_pPanelManager->GetPanel(0x41)->StepProgress();
            RenderLoadingFrame(0, 1);
        }
    }

    void LoadAreaResources(int nParam1, int nParam2);
};

void CArea::LoadAreaResources(int nParam1, int nParam2) {
    if (g_bUseFastLoad != 0) {
        LoadObjectTypeFast(0x4, 0);
        LoadObjectTypeFast(0x8, 0);
        LoadObjectTypeFast(0x9, 0);
        LoadObjectTypeFast(0xb, 0);
        LoadObjectTypeFast(0xc, 0);
        LoadObjectTypeFast(0xd, 0);
        LoadObjectTypeFast(0xe, 0);
        LoadObjectTypeFast(0xf, 0);
        LoadObjectTypeFast(0x2, 0);
    } else {
        LoadObjectType(0x4, 1);
        StepLoadingProgress();
        LoadObjectType(0x8, 1);
        StepLoadingProgress();
        LoadObjectType(0x9, 1);
        StepLoadingProgress();
        LoadObjectType(0xb, 1);
        StepLoadingProgress();
        LoadObjectType(0xc, 1);
        StepLoadingProgress();
        LoadObjectType(0xd, 1);
        StepLoadingProgress();
        LoadObjectType(0xe, 1);
        StepLoadingProgress();
        LoadObjectType(0xf, 1);
        StepLoadingProgress();
        LoadObjectType(0x2, 1);
        StepLoadingProgress();
    }

    CGameCreature* pPlayer = g_pClientExoApp->m_pInternal->GetControlledCreature();
    pPlayer->SetArea(nParam2);
    uint32_t oidPlayer = pPlayer->m_oidSelf;
    CClientExoAppInternal* pInt1 = g_pClientExoApp->m_pInternal;
    pInt1->RegisterObject(&pPlayer->m_resRef, oidPlayer, 1);
    uint32_t oidArea = m_oidSelf;
    CClientExoAppInternal* pInt2 = g_pClientExoApp->m_pInternal;
    pInt2->RegisterObject(&m_resRef, oidArea, 1);

    FinalizeAreaGeometry();

    m_pPathfinder = new CAreaPathfinder(this);
    StepLoadingProgress();

    Sleep(0);

    g_pClientExoApp->m_pPanelManager->CreatePanel(0x27, 0);
    g_pClientExoApp->m_pPanelManager->CreatePanel(0x44, 0);
    g_pClientExoApp->m_pPanelManager->InitHudPanels();
    g_pClientExoApp->m_pPanelManager->RefreshPanels();
    g_pClientExoApp->m_pPanelManager->GetPanel(0x27)->SetVisible(1);

    if (g_pClientExoApp->m_pPanelManager->GetPanel(0x21) == 0) {
        g_pClientExoApp->m_pPanelManager->CreatePanel(0x21, 0);
    }

    g_pSoundManager->SetVolumeScale(0.9f);

    CExoStringLocal sAreaDataDir;
    FormatExoString(&sAreaDataDir, "HD0:\\Data\\%s\\", m_resAreaName.CStr());
    g_pAudioSystem->m_sAreaDataDir = sAreaDataDir;

    StepLoadingProgress();

    {
        CExoStringLocal sBank("FOOTSTEPS");
        g_pSoundManager->LoadWaveBank(sBank, 1);
    }
    {
        CExoStringLocal sBank("FOOTSTEPS");
        g_pSoundManager->LoadSoundBank(sBank, 1);
    }
    {
        CExoStringLocal sBank("BODYFALLS");
        g_pSoundManager->LoadWaveBank(sBank, 1);
    }
    {
        CExoStringLocal sBank("BODYFALLS");
        g_pSoundManager->LoadSoundBank(sBank, 1);
    }
    {
        CExoStringLocal sBank("AMBIENTCREATURE");
        g_pSoundManager->LoadWaveBank(sBank, 1);
    }
    {
        CExoStringLocal sBank("AMBIENTCREATURE");
        g_pSoundManager->LoadSoundBank(sBank, 1);
    }

    CExoStringLocal sAreaTag(m_resRef);
    if (sAreaTag == "j04_scholar" || sAreaTag == "j05_throne") {
        {
            CExoStringLocal sBank("J05PLCE");
            g_pSoundManager->LoadWaveBank(sBank, 1);
        }
        {
            CExoStringLocal sBank("J05PLCE");
            g_pSoundManager->LoadSoundBank(sBank, 1);
        }
    } else if (sAreaTag == "j04_arena_silv") {
        {
            CExoStringLocal sBank("J04ARENABRNZ");
            g_pSoundManager->LoadWaveBank(sBank, 1);
        }
        {
            CExoStringLocal sBank("J04ARENABRNZ");
            g_pSoundManager->LoadSoundBank(sBank, 1);
        }
    } else if (sAreaTag == "j04_lotus" || sAreaTag == "j06_outercourt") {
        {
            CExoStringLocal sBank("J04NECRP");
            g_pSoundManager->LoadWaveBank(sBank, 1);
        }
        {
            CExoStringLocal sBank("J04NECRP");
            g_pSoundManager->LoadSoundBank(sBank, 1);
        }
    } else if (sAreaTag == "j04_necropolis") {
        {
            CExoStringLocal sBank("J04LOTUS");
            g_pSoundManager->LoadWaveBank(sBank, 1);
        }
        {
            CExoStringLocal sBank("J04LOTUS");
            g_pSoundManager->LoadSoundBank(sBank, 1);
        }
    }

    StepLoadingProgress();
}
