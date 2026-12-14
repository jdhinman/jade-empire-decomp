// Function: je_ui_0044c420
// Address:  0x0044c420 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:50:02.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044c420
/*
 * Notes:
 * Inserts a UI list entry into a panel in CUiListPanel::AddEntry, dispatching to the appropriate insertion handler based on the active player's current mode, updating the entry's slot index, and notifying listeners on success.
 * 
 * Parameters & Struct Layout:
 * - this (CUiListPanel* in ECX): callee-clean ret 0x10.
 * - pEntry (SUiEntry*): void* m_pData (+0x0), int m_nSlotIndex (+0x4), int m_nParam (+0x8).
 * - nArg1, nArg2 (int): insertion arguments forwarded to InsertEntryPrimary/InsertEntrySecondary; nUnused (int, unused).
 * - g_pAppManager (global CAppManager*): CGameObjectArray* m_pObjectArray (+0xa0); CGamePlayer::m_pModeController at +0x358.
 * 
 * Algorithm & Side Effects:
 * - Checks pEntry->m_pData != NULL; returns -1 if null.
 * - Queries g_pAppManager->m_pObjectArray->GetActivePlayer()->m_pModeController->GetMode().
 * - Calls InsertEntryPrimary (when mode == 1) or InsertEntrySecondary (otherwise), passing (pData, m_nSlotIndex, m_nParam, 0, nArg1, nArg2). Both methods were ICF-folded by the linker to the same VA.
 * - If the returned slot index is -1, returns -1; otherwise stores the slot in pEntry->m_nSlotIndex, calls NotifyEntryInserted(nResult), and returns nResult.
 * 
 * Compiler Codegen:
 * - Wrapping the null check and mode dispatch in do { ... if (nResult != -1) break; ... return -1; } while (0) keeps push ebp in the prologue, hoists all 6 shared argument pushes before the mode branch, and shares the single return -1 block across all three failure paths.
 */

#include "je_common.h"

struct SUiEntry {
    void* m_pData;
    int m_nSlotIndex;
    int m_nParam;
};

struct CModeController {
    int GetMode();
};

struct CGamePlayer {
    unsigned char m_pad00[0x358];
    CModeController* m_pModeController;
};

struct CGameObjectArray {
    CGamePlayer* GetActivePlayer();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CUiListPanel {
public:
    int InsertEntryPrimary(void* pData, int nSlot, int nParam, int nZero, int nArg1, int nArg2);
    int InsertEntrySecondary(void* pData, int nSlot, int nParam, int nZero, int nArg1, int nArg2);
    void NotifyEntryInserted(int nSlot);

    int AddEntry(SUiEntry* pEntry, int nArg1, int nArg2, int nUnused);
};

int CUiListPanel::AddEntry(SUiEntry* pEntry, int nArg1, int nArg2, int nUnused) {
    void* pData = pEntry->m_pData;
    int nResult;
    do {
        if (pData != NULL) {
            int nSlot = pEntry->m_nSlotIndex;
            if (g_pAppManager->m_pObjectArray->GetActivePlayer()->m_pModeController->GetMode() == 1) {
                nResult = InsertEntryPrimary(pData, nSlot, pEntry->m_nParam, 0, nArg1, nArg2);
                if (nResult != -1) {
                    break;
                }
            } else {
                nResult = InsertEntrySecondary(pData, nSlot, pEntry->m_nParam, 0, nArg1, nArg2);
                if (nResult != -1) {
                    break;
                }
            }
        }
        return -1;
    } while (0);
    pEntry->m_nSlotIndex = nResult;
    NotifyEntryInserted(nResult);
    return nResult;
}
