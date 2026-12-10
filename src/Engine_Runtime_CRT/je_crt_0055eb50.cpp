// Function: je_crt_0055eb50
// Address:  0x0055eb50 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:30:24.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055eb50
/*
 * Notes:
 * CPanelLoadGame::OnStartLoad (Engine_Runtime_CRT.cpp, 0x0055eb50, 297 bytes) allocates and initializes a 0x6C-byte SLoadGameRequest structure, switches the GUI to the loading/save-list panel 0x41, configures the save list widget state, copies the selected slot indices into the request, and submits the load request to g_pAppManager.
 * 
 * Parameters & Key Struct Offsets:
 * - SLoadGameRequest (0x6C bytes, allocated via operator new): m_nType (+0x00 = 1), m_nSaveSlot (+0x04, init -1, set from widget +0x1098), m_nField08 (+0x08 = -1), m_nField0C (+0x0C = 0), m_nField10 (+0x10 = -1), m_nField14..+0x1C (= 0), m_bField20 (+0x20 = 0), m_nSubSlot (+0x60, init -1, set from widget +0x109C), m_nField64/+0x68 (= 0).
 * - g_pAppManager->m_pGuiManager (+0xB4) -> m_pSaveLoadPanel (+0x8C) -> m_pSaveList (+0x104): CSaveListWidget exposing SetActive(1), SetLocked(0), SetTitleStrRef(0x29B), SetSelection(-1, 1), m_nSelectedSlot (+0x1098), and m_nSelectedSubSlot (+0x109C).
 * - nArg1, nArg2 (int32_t): unused UI callback event parameters (ret 0x08).
 * 
 * Algorithm & Side Effects:
 * Constructs a heap-allocated SLoadGameRequest with default sentinel values, displays GUI panel 0x41 via ShowPanel(0x41, 0), configures the save list widget (active, unlocked, title StrRef 0x29B, cleared selection -1 with refresh), copies m_nSelectedSlot and m_nSelectedSubSlot into the request, and submits it via g_pAppManager->SubmitLoadRequest(pReq, 0).
 * 
 * Compiler Codegen Notes:
 * Inlining the SLoadGameRequest constructor lets MSVC 7.1 (/O2) cache 0 in ebx and -1 in edi, emit the exact null-check guard around operator new, and reuse ebx/edi across all widget calls and SubmitLoadRequest with zero stack frame overhead.
 */

#include "je_common.h"

struct SLoadGameRequest {
    int32_t m_nType;
    int32_t m_nSaveSlot;
    int32_t m_nField08;
    int32_t m_nField0C;
    int32_t m_nField10;
    int32_t m_nField14;
    int32_t m_nField18;
    int32_t m_nField1C;
    uint8_t m_bField20;
    uint8_t m_pad21[0x3F];
    int32_t m_nSubSlot;
    int32_t m_nField64;
    int32_t m_nField68;

    SLoadGameRequest() {
        m_nField10 = -1;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 0;
        m_bField20 = 0;
        m_nSaveSlot = -1;
        m_nField08 = -1;
        m_nField0C = 0;
        m_nSubSlot = -1;
        m_nType = 1;
        m_nField64 = 0;
        m_nField68 = 0;
    }
};

class CSaveListWidget {
public:
    uint8_t m_pad00[0x1098];
    int32_t m_nSelectedSlot;
    int32_t m_nSelectedSubSlot;

    void SetActive(int32_t bActive);
    void SetLocked(int32_t bLocked);
    void SetTitleStrRef(int32_t nStrRef);
    void SetSelection(int32_t nIndex, int32_t bRefresh);
};

class CSaveLoadPanel {
public:
    uint8_t m_pad00[0x104];
    CSaveListWidget* m_pSaveList;
};

class CGuiManager {
public:
    uint8_t m_pad00[0x8C];
    CSaveLoadPanel* m_pSaveLoadPanel;

    void ShowPanel(int32_t nPanelId, int32_t nFlag);
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;

    void SubmitLoadRequest(SLoadGameRequest* pReq, int32_t nFlag);
};

extern CAppManager* g_pAppManager;

class CPanelLoadGame {
public:
    void OnStartLoad(int32_t nArg1, int32_t nArg2);
};

void CPanelLoadGame::OnStartLoad(int32_t nArg1, int32_t nArg2) {
    SLoadGameRequest* pReq = new SLoadGameRequest();
    g_pAppManager->m_pGuiManager->ShowPanel(0x41, 0);
    g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->SetActive(1);
    g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->SetLocked(0);
    g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->SetTitleStrRef(0x29B);
    g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->SetSelection(-1, 1);
    pReq->m_nSaveSlot = g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->m_nSelectedSlot;
    pReq->m_nSubSlot = g_pAppManager->m_pGuiManager->m_pSaveLoadPanel->m_pSaveList->m_nSelectedSubSlot;
    g_pAppManager->SubmitLoadRequest(pReq, 0);
}
