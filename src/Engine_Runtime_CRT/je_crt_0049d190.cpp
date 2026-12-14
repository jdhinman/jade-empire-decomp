// Function: je_crt_0049d190
// Address:  0x0049d190 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:27:55.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d190
/*
 * Notes:
 * CEventCallbackHandler::HandleResetCallback (VA 0x0049d190, 45 bytes) is a __thiscall callback in `Engine_Runtime_CRT.cpp` that resets a global subsystem controller reached through the root client application singleton and clears its leading state field.
 * 
 * Parameters and Layout:
 * - `this` (ECX), `nParam1` (`[esp+0x4]`), `nParam2` (`[esp+0x8]`): Unused callback parameters; the two 32-bit stack arguments are cleaned by the callee via `ret 0x8`.
 * - `g_pClientApp` (global pointer at VA 0x0076c924): Root client application instance (`CClientAppRoot*`).
 * - `g_pClientApp + 0xac`: Pointer to the subsystem manager (`CSubSystemManager*`).
 * - `m_pSubSystemManager + 0x14`: Pointer to the subsystem controller (`CSubSystemController*`).
 * - `m_pController + 0x00`: Leading 32-bit state flag (`m_nActiveFlag`), cleared to 0 after reset.
 * 
 * Algorithm and Side Effects:
 * 1. Traverses `g_pClientApp->m_pSubSystemManager->m_pController` and calls `CSubSystemController::ResetState()` (VA 0x00451af0).
 * 2. Re-traverses `g_pClientApp->m_pSubSystemManager->m_pController` after the call and stores `0` to `m_nActiveFlag` (`[ecx]`).
 * 3. Returns `0` (`xor eax, eax; ret 0x8`).
 * 
 * Compiler Codegen:
 * - Because `ResetState()` is an external call that could alias globals, MSVC 7.1 `/O2` reloads `g_pClientApp` into `edx` and re-traverses `+0xac` and `+0x14` without saving any callee-saved registers, matching all 10 instructions exactly.
 */

class CSubSystemController {
public:
    int m_nActiveFlag;

    void ResetState();
};

class CSubSystemManager {
public:
    unsigned char m_pad00[0x14];
    CSubSystemController* m_pController;
};

class CClientAppRoot {
public:
    unsigned char m_pad00[0xac];
    CSubSystemManager* m_pSubSystemManager;
};

extern CClientAppRoot* g_pClientApp;

class CEventCallbackHandler {
public:
    int HandleResetCallback(int nParam1, int nParam2);
};

int CEventCallbackHandler::HandleResetCallback(int nParam1, int nParam2) {
    g_pClientApp->m_pSubSystemManager->m_pController->ResetState();
    g_pClientApp->m_pSubSystemManager->m_pController->m_nActiveFlag = 0;
    return 0;
}
