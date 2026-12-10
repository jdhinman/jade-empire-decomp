// Function: je_game_004af570
// Address:  0x004af570 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:35:48.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004af570
/*
 * Notes:
 * CNWSMinigameManager::ShutdownMinigame (0x004AF570, 300 bytes, BioWare_GameLogic.cpp) tears down an active minigame session, closing its HUD panel, restoring main player visibility, freeing minigame sub-objects and entity arrays, clearing eight scene layers, and notifying the server app.
 * 
 * Parameters & Key Offsets:
 * - this (CNWSMinigameManager*, ecx -> esi): minigame runtime manager.
 *   - +0x1C4 m_pEntities (CMinigameEntity*): dynamically allocated array with virtual destructor, deleted via vector deleting destructor (`delete[]`).
 *   - +0x20C m_nEntityCount (int32_t): reset to zero alongside m_pEntities.
 *   - +0x244 m_pAudio (CMinigameAudio*): non-virtual destructor (0x004B5980) + free (0x006B2306).
 *   - +0x248 m_pController (CMinigameController*), +0x24C m_pHelper (CMinigameHelper*): polymorphic sub-objects destroyed via scalar deleting destructor (vtable +0x00 with flags=1).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* (GetMainPlayer at 0x00424700 -> CNWSCreature vtable +0xB0 SetHidden(0); NotifyMinigameEnded at 0x0042D270); +0xB4 CGuiManager* (ClosePanel at 0x005613A0).
 * - Internal callees: ResetState (0x004AE330), ClearLayer (0x004AD3A0), SetActiveFlag (0x004D8A50).
 * 
 * Algorithm & Side Effects:
 * 1. Closes GUI panel 0x1D and restores the main player creature via SetHidden(0).
 * 2. Deletes and nulls m_pAudio, calls ResetState(), deletes and nulls m_pEntities, and zeroes m_nEntityCount.
 * 3. Calls ClearLayer(id, 1) for layer IDs 2, 4, 8, 9, 11, 12, 13, and 14.
 * 4. Calls NotifyMinigameEnded(), SetActiveFlag(0), and deletes and nulls m_pController and m_pHelper.
 * 
 * Codegen Details:
 * - MSVC 7.1 caches zero in ebx across all null checks, zero-stores, and zero arguments, and emits the standard count-cookie check (`cmp [ecx-4], ebx; push 3; call [eax]`) for `delete[]` on a polymorphic array.
 */

typedef signed int int32_t;

class CGuiManager {
public:
    void ClosePanel(int32_t nPanelId);
};

class CNWSCreature {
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
    virtual void SetHidden(int32_t bHidden);
};

class CServerExoApp {
public:
    CNWSCreature* GetMainPlayer();
    void NotifyMinigameEnded();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CMinigameAudio {
public:
    ~CMinigameAudio();
};

class CMinigameEntity {
public:
    virtual ~CMinigameEntity();
};

class CMinigameController {
public:
    virtual ~CMinigameController();
};

class CMinigameHelper {
public:
    virtual ~CMinigameHelper();
};

class CNWSMinigameManager {
public:
    unsigned char m_pad00[0x1C4];
    CMinigameEntity* m_pEntities;
    unsigned char m_pad1C8[0x44];
    int32_t m_nEntityCount;
    unsigned char m_pad210[0x34];
    CMinigameAudio* m_pAudio;
    CMinigameController* m_pController;
    CMinigameHelper* m_pHelper;

    void ResetState();
    void ClearLayer(int32_t nLayerId, int32_t bForce);
    void SetActiveFlag(int32_t bActive);
    void ShutdownMinigame();
};

void CNWSMinigameManager::ShutdownMinigame() {
    g_pAppManager->m_pGuiManager->ClosePanel(0x1D);
    g_pAppManager->m_pServerExoApp->GetMainPlayer()->SetHidden(0);

    if (m_pAudio) {
        delete m_pAudio;
    }
    m_pAudio = 0;

    ResetState();

    if (m_pEntities) {
        delete[] m_pEntities;
    }
    m_pEntities = 0;
    m_nEntityCount = 0;

    ClearLayer(2, 1);
    ClearLayer(4, 1);
    ClearLayer(8, 1);
    ClearLayer(9, 1);
    ClearLayer(0xB, 1);
    ClearLayer(0xC, 1);
    ClearLayer(0xD, 1);
    ClearLayer(0xE, 1);

    g_pAppManager->m_pServerExoApp->NotifyMinigameEnded();
    SetActiveFlag(0);

    if (m_pController) {
        delete m_pController;
    }
    m_pController = 0;

    if (m_pHelper) {
        delete m_pHelper;
    }
    m_pHelper = 0;
}
