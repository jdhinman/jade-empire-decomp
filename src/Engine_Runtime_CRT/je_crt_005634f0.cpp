// Function: je_crt_005634f0
// Address:  0x005634f0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:28:20.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005634f0
/*
 * Notes:
 * GUI/event callback handler (`CGuiEventHandler::HandleButtonPress`) in `Engine_Runtime_CRT.cpp` (VA 0x005634f0, 40 bytes) that dispatches two sequential subsystem events (`0x24` followed by `0x7`) through the global application manager's subsystem pointer at offset `+0xb4`.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`, unused in body) taking two 32-bit stack parameters (`nControlId`, `nEventFlags`, both unused) and cleaning 8 bytes on return (`ret 0x8`). Dereferences the global `CAppManager* g_pAppManager` (VA 0x0076c924) and accesses the subsystem pointer `m_pAudioEventManager` at `CAppManager + 0xb4`.
 * 
 * Algorithm & side effects: First loads `g_pAppManager->m_pAudioEventManager` into `ECX` and invokes `TriggerAudioEvent(0x24)` (VA 0x005613a0). Because the first call may mutate global state, it reloads `g_pAppManager->m_pAudioEventManager` into `ECX` and invokes `TriggerAudioEvent(0x7)` (VA 0x005613a0), then returns `ret 0x8`.
 * 
 * Edge cases & invariants: Performs no null checks on `g_pAppManager` or `m_pAudioEventManager`; both must be initialized before this callback is invoked. Both parameters on the stack are ignored.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), the first dereference uses `mov eax, ds:<addr>; mov ecx, [eax+0xb4]` while the second uses `mov ecx, DWORD PTR ds:<addr>; mov ecx, [ecx+0xb4]`, avoiding callee-saved register spills across the first call. Sibling tail-call optimization is not applied to the second call because the caller cleans 8 bytes (`ret 0x8`) whereas the callee cleans 4 bytes.
 */

#include "je_common.h"

class CAudioEventManager {
public:
    void TriggerAudioEvent(int32_t nEventId);
};

class CAppManager {
public:
    uint8_t m_aPad000[0xb4];
    CAudioEventManager* m_pAudioEventManager;
};

extern CAppManager* g_pAppManager;

class CGuiEventHandler {
public:
    void HandleButtonPress(uint32_t nControlId, uint32_t nEventFlags);
};

void CGuiEventHandler::HandleButtonPress(uint32_t nControlId, uint32_t nEventFlags) {
    g_pAppManager->m_pAudioEventManager->TriggerAudioEvent(0x24);
    g_pAppManager->m_pAudioEventManager->TriggerAudioEvent(0x7);
}
