// Function: je_ui_0043f990
// Address:  0x0043f990 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:54:32.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f990
/*
 * Notes:
 * Function: CActionQueueController::UpdateTimers(int bForceExpire)
 * Subsystem: Gameplay / Combat Action Queue & HUD Feedback (UI)
 * 
 * Role: Advances or forcefully expires two countdown timers governing queued combat/UI actions, pruning type-0x0e entries from the embedded ring buffer queue and resetting the player HUD feedback state to 200 (0xc8) when either timer expires.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CActionQueueController instance:
 *   - +0x00: CGameActor* m_pOwner (virtual IsPlayerControlled() at vtable +0x28).
 *   - +0x04: int m_nPrimaryTimer.
 *   - +0x08: int m_nSecondaryTimer.
 *   - +0x0c: int m_bPrimaryActive.
 *   - +0x10: int m_bSecondaryActive.
 *   - +0x14: CActionRingQueue m_actionQueue (MarkEntriesForRemoval at 0x004362d0, GetCount at 0x00435b50).
 * - bForceExpire (int): Non-zero zeroes both timers immediately.
 * - Global g_pGameApp (0x0076c924) -> +0xac (CUIManager*) -> +0x0c (CFeedbackState*) -> +0x08 (int m_nStateValue).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if both m_bSecondaryActive and m_bPrimaryActive are zero.
 * 2. If bForceExpire is non-zero, clears m_nPrimaryTimer and m_nSecondaryTimer to 0.
 * 3. Decrements each active timer while > 0.
 * 4. When m_bPrimaryActive && m_nPrimaryTimer <= 0: calls m_actionQueue.MarkEntriesForRemoval(0x0e, 0, 0, 1), clears m_bPrimaryActive, and if m_pOwner->IsPlayerControlled() sets feedback state to 200.
 * 5. When m_bSecondaryActive && m_nSecondaryTimer <= 0: if m_actionQueue.GetCount() <= 1 and owner is player-controlled, sets feedback state to 200; then clears m_bSecondaryActive.
 * 
 * Compiler Notes:
 * MSVC 7.1 /G7 keeps zero in edi across the function and reuses the initial load of m_bSecondaryActive in ecx until the first method call.
 */

struct CFeedbackState {
    unsigned char m_pad00[0x8];
    int m_nStateValue;
};

struct CUIManager {
    unsigned char m_pad00[0xc];
    CFeedbackState* m_pFeedbackState;
};

struct CGameApp {
    unsigned char m_pad00[0xac];
    CUIManager* m_pUIManager;
};

extern CGameApp* g_pGameApp;

struct CGameActor {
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
    virtual int IsPlayerControlled();
};

struct CActionRingQueue {
    int GetCount();
    void MarkEntriesForRemoval(int nType, int bMatchSubType, int nSubType, int bAll);
};

class CActionQueueController {
public:
    CGameActor* m_pOwner;
    int m_nPrimaryTimer;
    int m_nSecondaryTimer;
    int m_bPrimaryActive;
    int m_bSecondaryActive;
    CActionRingQueue m_actionQueue;

    void UpdateTimers(int bForceExpire);
};

void CActionQueueController::UpdateTimers(int bForceExpire) {
    if (!m_bSecondaryActive && !m_bPrimaryActive) {
        return;
    }

    if (bForceExpire) {
        m_nPrimaryTimer = 0;
        m_nSecondaryTimer = 0;
    }

    if (m_nPrimaryTimer > 0 && m_bPrimaryActive) {
        m_nPrimaryTimer--;
    }

    if (m_nSecondaryTimer > 0 && m_bSecondaryActive) {
        m_nSecondaryTimer--;
    }

    if (m_nPrimaryTimer <= 0 && m_bPrimaryActive) {
        m_actionQueue.MarkEntriesForRemoval(0xe, 0, 0, 1);
        m_bPrimaryActive = 0;
        if (m_pOwner->IsPlayerControlled()) {
            g_pGameApp->m_pUIManager->m_pFeedbackState->m_nStateValue = 200;
        }
    }

    if (m_nSecondaryTimer <= 0 && m_bSecondaryActive) {
        if (m_actionQueue.GetCount() <= 1 && m_pOwner->IsPlayerControlled()) {
            g_pGameApp->m_pUIManager->m_pFeedbackState->m_nStateValue = 200;
        }
        m_bSecondaryActive = 0;
    }
}
