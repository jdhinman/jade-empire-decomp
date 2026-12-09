// Function: je_game_00448900
// Address:  0x00448900 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:56.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448900
/*
 * Notes:
 * CInputQueue::QueueInputEvent (0x00448900, 200 bytes) enqueues a typed input action into one of two fixed-size 7-entry buffers in the BioWare Aurora Engine input subsystem, with special-case routing for an active GUI panel and dialog-mode confirmation.
 * 
 * Parameters & Key Offsets:
 * - Takes int nType (input event category: +/-1, +/-3 route to primary queue; +/-2 route to secondary queue) and int nAction (action code, with 9999 / 0x270f denoting an empty slot).
 * - Reads g_pGameApp->m_bDialogActive (+0x48) and g_pGameApp->m_pGuiManager (+0xb4)->GetPanel(0x3d) (0x0055d9f0).
 * - CInputQueue fields: int m_bDialogConfirmPending (+0x1c), SQueuedInput m_aPrimary[7] (+0x24..+0x5b, 8 bytes/entry: {m_nType, m_nAction}), and SQueuedInput m_aSecondary[7] (+0x5c..+0x93).
 * 
 * Algorithm & Side Effects:
 * 1. If nAction == 14, GUI panel 0x3d exists, and nType == 1, calls CGuiPanel::HandleAction() (0x005e5400) on panel 0x3d and returns immediately without enqueuing.
 * 2. Scans slots i = 0..6:
 *    - For nType in {1, -1, 3, -3}, if m_aPrimary[i].m_nAction == 9999, writes m_nAction and m_nType into m_aPrimary[i] and returns.
 *    - For nType in {2, -2}, if g_pGameApp->m_bDialogActive is non-zero and nAction == 0, sets m_bDialogConfirmPending = 1 (continuing loop); otherwise if m_aSecondary[i].m_nAction == 9999, writes m_nAction and m_nType into m_aSecondary[i] and returns.
 * 3. Silently drops the input if all 7 slots of the selected queue are full.
 * 
 * Codegen Notes:
 * The two adjacent 7x8-byte arrays let MSVC 7.1 walk a single stride-8 pointer (`ecx = &m_aPrimary[0].m_nAction`) and access `m_aSecondary[i].m_nAction` via `[ecx+0x38]`, hoisting the sentinel `0x270f` into `edx` and compiling with `/G7` (`add eax, 1`).
 */

#include "je_common.h"

struct CGuiPanel {
    void HandleAction();
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
};

struct CGameApp {
    uint8_t m_pad00[0x48];
    int m_bDialogActive;       // +0x48
    uint8_t m_pad4C[0x68];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CGameApp* g_pGameApp;

struct SQueuedInput {
    int m_nType;
    int m_nAction;
};

class CInputQueue {
public:
    uint8_t m_pad00[0x1C];
    int m_bDialogConfirmPending;     // +0x1C
    uint8_t m_pad20[0x04];
    SQueuedInput m_aPrimary[7];      // +0x24 .. +0x5B
    SQueuedInput m_aSecondary[7];    // +0x5C .. +0x93

    void QueueInputEvent(int nType, int nAction);
};

void CInputQueue::QueueInputEvent(int nType, int nAction) {
    if (nAction == 14 && g_pGameApp->m_pGuiManager->GetPanel(0x3D) != 0 && nType == 1) {
        g_pGameApp->m_pGuiManager->GetPanel(0x3D)->HandleAction();
        return;
    }

    for (int i = 0; i < 7; i++) {
        if (nType == 1 || nType == -1 || nType == 3 || nType == -3) {
            if (m_aPrimary[i].m_nAction == 9999) {
                m_aPrimary[i].m_nAction = nAction;
                m_aPrimary[i].m_nType = nType;
                return;
            }
        } else if (nType == 2 || nType == -2) {
            if (g_pGameApp->m_bDialogActive != 0) {
                if (nAction == 0) {
                    m_bDialogConfirmPending = 1;
                }
            } else if (m_aSecondary[i].m_nAction == 9999) {
                m_aSecondary[i].m_nAction = nAction;
                m_aSecondary[i].m_nType = nType;
                return;
            }
        }
    }
}
