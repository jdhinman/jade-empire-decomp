// Function: je_crt_00568960
// Address:  0x00568960 (524 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:53:57.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00568960
/*
 * Notes:
 * CGuiSavePanel::OnSaveConfirm (VA 0x00568960, Engine_Runtime_CRT.cpp) handles confirmation of a save-game operation from the save menu, validating the selected slot, checking disk capacity, constructing a 0xf8-byte CSaveJob, displaying the progress overlay, and executing the save.
 * 
 * Event and slot validation: returns early unless nEventId matches 1 or the secondary activation event ID. Queries the active CGuiSaveSlot from m_lstSlots (+0x4b4); if null or IsValidSlot (vtable +0x48) fails, re-enables owner input at +0x28 and returns.
 * 
 * Disk check and job setup: disables owner input, calls CheckDiskFull(&pSlot->m_sName4CC, 1), and shows error StrRef 0x1fce5 if full. Otherwise heap-allocates a 0xf8-byte CSaveJob under SEH state 0, passes the slot name by value to SetSaveName(), populates m_nVersion94 (+0x94), m_nPlayTime64 (+0x64 from g_pWorldState+0xd640), and sets m_bFlagF4 (+0xf4) to 1.
 * 
 * Progress UI and write: opens GUI panel 0x41, configures timeout 0x1e, disables cancellation, sets progress (-1, 1) and message StrRef 0x29b, renders a frame via RenderFrame(0, g_nRenderFlag == 0), invokes g_pSaveManager->WriteSave(pJob, 0), re-enables cancellation on panel 0x41, and renders a final frame.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const CExoString& rhs);
};

class CGuiSaveSlot {
public:
    uint8_t m_pad04[0x4c8];
    CExoString m_sName4CC;    // 0x4cc

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11();
    virtual int32_t IsValidSlot(); // +0x48 (index 18)
};

class CGuiSaveList {
public:
    CGuiSaveSlot* GetSelectedSlot();
};

class CGuiOwner {
public:
    void SetInputEnabled(int32_t bEnabled);
};

class CSaveJob {
public:
    uint8_t m_pad00[0x64];
    uint32_t m_nPlayTime64;   // 0x64
    uint8_t m_pad68[0x2c];
    uint32_t m_nVersion94;    // 0x94
    uint8_t m_pad98[0x5c];
    uint8_t m_bFlagF4;        // 0xf4
    uint8_t m_padF5[0x03];    // total 0xf8

    CSaveJob();
    void SetSaveName(CExoString sName);
};

class CGuiProgressPanel {
public:
    void SetTimeout(int32_t nVal);
    void SetCancelable(int32_t bCancelable);
    void SetProgress(int32_t nCur, int32_t nMax);
    void SetMessageStrRef(int32_t nStrRef);
};

class CGuiManager {
public:
    void OpenPanel(int32_t nPanelId, int32_t nFlag);
    CGuiProgressPanel* FindPanel(int32_t nPanelId);
};

class CGameApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

class CWorldState {
public:
    uint8_t m_pad0000[0xd640];
    uint32_t m_nPlayTimeD640;
};

class CSaveManager {
public:
    void WriteSave(CSaveJob* pJob, int32_t nFlag);
};

int32_t __cdecl CheckDiskFull(CExoString* pName, int32_t bFlag);
void __cdecl RenderFrame(int32_t nFlag1, int32_t bFlag2);

extern int32_t g_EventSentinel;
extern uint32_t g_nSaveVersion;
extern CWorldState* g_pWorldState;
extern CGameApp* g_pGameApp;
extern int32_t g_nRenderFlag;
extern CSaveManager* g_pSaveManager;

class CGuiSavePanel {
public:
    uint8_t m_pad000[0x28];
    CGuiOwner* m_pOwner28;    // 0x028
    uint8_t m_pad02C[0x488];
    CGuiSaveList m_lstSlots;  // 0x4b4

    void ShowErrorStrRef(int32_t nStrRef);
    void OnSaveConfirm(void* pControl, uint32_t nEventId);
};

void CGuiSavePanel::OnSaveConfirm(void* pControl, uint32_t nEventId) {
    if (nEventId != 1 && nEventId != (uint32_t)&g_EventSentinel) {
        return;
    }

    CGuiSaveSlot* pSlot = m_lstSlots.GetSelectedSlot();
    if (pSlot == 0 || !pSlot->IsValidSlot()) {
        m_pOwner28->SetInputEnabled(1);
        return;
    }

    m_pOwner28->SetInputEnabled(0);
    if (CheckDiskFull(&pSlot->m_sName4CC, 1)) {
        ShowErrorStrRef(0x1fce5);
        return;
    }

    CSaveJob* pJob = new CSaveJob();
    pJob->SetSaveName(pSlot->m_sName4CC);
    pJob->m_nVersion94 = g_nSaveVersion;
    pJob->m_nPlayTime64 = g_pWorldState->m_nPlayTimeD640;
    pJob->m_bFlagF4 = 1;

    g_pGameApp->m_pGuiManager->OpenPanel(0x41, 0);
    g_pGameApp->m_pGuiManager->FindPanel(0x41)->SetTimeout(0x1e);
    g_pGameApp->m_pGuiManager->FindPanel(0x41)->SetCancelable(0);
    g_pGameApp->m_pGuiManager->FindPanel(0x41)->SetProgress(-1, 1);
    g_pGameApp->m_pGuiManager->FindPanel(0x41)->SetMessageStrRef(0x29b);
    RenderFrame(0, g_nRenderFlag == 0);
    g_pSaveManager->WriteSave(pJob, 0);
    g_pGameApp->m_pGuiManager->FindPanel(0x41)->SetCancelable(1);
    RenderFrame(0, g_nRenderFlag == 0);
}
