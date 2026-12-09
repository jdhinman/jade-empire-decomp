// Function: je_crt_0040b560
// Address:  0x0040b560 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:28:49.852Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040b560
/*
 * Notes:
 * Dispatches per-frame input polling and event routing according to the active engine application mode (`CEngineApp::DispatchInputByMode`, `Engine_Runtime_CRT.cpp`, `__thiscall`, 0 stack args, called by main loop handlers `0x0040c3b0` and `0x0040ca50`).
 * 
 * Key struct offsets (`CEngineApp`):
 * - `+0x38`: `int m_nAppMode` (dispatched via a 7-entry jump table at `0x0040b61c` covering modes `0..6`; modes `3`, `4`, and `> 6` return immediately).
 * - `+0xa0`: `CGameState* m_pGameState` (holding `CMode2Handler*` at `+0x120` and 0-arg accessor `GetMode5Target()` at `0x00424700`).
 * - `+0xac`: `CMode0Wrapper*` (holding `CMode0Inner*` at `+0x08`).
 * - `+0xb4`: `CGuiManager* m_pGuiManager`.
 * - `+0xdc`: embedded `CInputManager m_inputManager` with mode-specific poll methods (`0x006677f0`, `0x00667420`, `0x00667810`, `0x006677d0`, `0x00667880`).
 * - `+0xd44c`: `int m_nTargetId` (sentinel `-1` when unset).
 * 
 * Switch dispatch behavior (in binary case layout order `2, 1, 0, 5, 6`):
 * - `case 2`: Polls via `PollMode2()` and forwards to `m_pGameState->m_pMode2Handler->HandleEvent(nEvent)` (`0x006825c0`).
 * - `case 1`: Polls via `PollMode1(m_nTargetId)` when `m_nTargetId != -1` else `PollMode1(-1)`, then forwards to `m_pGuiManager->HandleEvent(nEvent)` (`0x0051da90`).
 * - `case 0`: Polls via `PollMode0()` and forwards to `m_pMode0Wrapper->m_pInner->HandleEvent(nEvent)` (`0x00448fc0`).
 * - `case 5`: Polls via `PollMode5()`, pushes `nEvent`, fetches `m_pGameState->GetMode5Target()` (`0x00424700`, 0 stack args), and invokes `ProcessEvent(nEvent)` (`0x004f3b30`, 1 stack arg — inhibiting tail-call).
 * - `case 6`: Polls via `PollMode6()`; if `g_pActiveOverlay` (`0x0076c964`) is non-null, calls `HandleMode6Event(nEvent)` (`0x00409df0`), otherwise tail-calls `CleanupActiveOverlay()` (`0x004aa760`).
 * 
 * Compiler codegen notes:
 * - Ordering cases `2, 1, 0, 5, 6` reproduces the exact jump-table layout and 2-byte `mov edi, edi` table-alignment padding after the case-6 tail jump.
 */

struct CInputManager {
    int PollMode0();
    int PollMode1(int nTarget);
    int PollMode2();
    int PollMode5();
    int PollMode6();
};

struct CMode2Handler {
    void HandleEvent(int nEvent);
};

struct CMode5Target {
    void ProcessEvent(int nEvent);
};

struct CGameState {
    uint8_t m_aPad00[0x120];
    CMode2Handler* m_pMode2Handler; // +0x120

    CMode5Target* GetMode5Target();
};

struct CMode0Inner {
    void HandleEvent(int nEvent);
};

struct CMode0Wrapper {
    uint8_t m_aPad00[0x08];
    CMode0Inner* m_pInner; // +0x08
};

struct CGuiManager {
    void HandleEvent(int nEvent);
};

extern void* g_pActiveOverlay;
void CleanupActiveOverlay();

struct CEngineApp {
    uint8_t m_aPad00[0x38];
    int m_nAppMode;                 // +0x38
    uint8_t m_aPad3C[0x64];
    CGameState* m_pGameState;       // +0xa0
    uint8_t m_aPadA4[0x08];
    CMode0Wrapper* m_pMode0Wrapper; // +0xac
    uint8_t m_aPadB0[0x04];
    CGuiManager* m_pGuiManager;     // +0xb4
    uint8_t m_aPadB8[0x24];
    CInputManager m_inputManager;   // +0xdc
    uint8_t m_aPadDD[0xd36f];
    int m_nTargetId;                // +0xd44c

    void HandleMode6Event(int nEvent);
    void DispatchInputByMode();
};

void CEngineApp::DispatchInputByMode()
{
    switch (m_nAppMode) {
    case 2: {
        int nEvent = m_inputManager.PollMode2();
        m_pGameState->m_pMode2Handler->HandleEvent(nEvent);
        break;
    }
    case 1: {
        int nEvent;
        if (m_nTargetId != -1) {
            nEvent = m_inputManager.PollMode1(m_nTargetId);
        } else {
            nEvent = m_inputManager.PollMode1(-1);
        }
        m_pGuiManager->HandleEvent(nEvent);
        break;
    }
    case 0: {
        int nEvent = m_inputManager.PollMode0();
        m_pMode0Wrapper->m_pInner->HandleEvent(nEvent);
        break;
    }
    case 5: {
        int nEvent = m_inputManager.PollMode5();
        m_pGameState->GetMode5Target()->ProcessEvent(nEvent);
        break;
    }
    case 6: {
        int nEvent = m_inputManager.PollMode6();
        if (g_pActiveOverlay != 0) {
            HandleMode6Event(nEvent);
        } else {
            CleanupActiveOverlay();
        }
        break;
    }
    }
}
