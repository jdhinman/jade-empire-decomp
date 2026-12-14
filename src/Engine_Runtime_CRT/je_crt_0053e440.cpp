// Function: je_crt_0053e440
// Address:  0x0053e440 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:39:20.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e440
/*
 * Notes:
 * Subsystem & Role:
 * Event/state callback handler in Engine_Runtime_CRT.cpp (interacting with the UI subsystem via `g_pEngineContext->m_pSubSystem`). Responds when a tracked entry/selection transitions to the invalid sentinel (`-1`) by signaling state `4` on the UI subsystem and resetting this controller's active entry to `-1`.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CStateController` instance.
 * - `nUnusedParam` (`[esp+0x4]`, `int`): First callback argument (ignored by this handler, typical of a virtual or event-listener signature).
 * - `nEntryId` (`[esp+0x8]`, `int`): New entry/selection identifier; `-1` (`0xffffffff`) indicates cleared/invalid selection.
 * - Global `CEngineContext* g_pEngineContext`: Engine context singleton pointer whose offset `+0xb4` holds `CSubSystemManager* m_pSubSystem` (UI manager).
 * 
 * Algorithm & Side Effects:
 * 1. Compares `nEntryId` directly against `-1` (`cmp DWORD PTR [esp+0x8], -1`) before saving `esi`.
 * 2. If `nEntryId != -1`, restores `esi` and returns immediately with `ret 0x8`.
 * 3. If `nEntryId == -1`, dereferences `g_pEngineContext->m_pSubSystem`, invokes its `__thiscall` method with argument `4`, and then invokes `this->SetActiveEntry(-1)`.
 * 
 * Edge Cases & Codegen Details:
 * - No null check is performed on `g_pEngineContext` or `m_pSubSystem`, assuming the engine context is initialized whenever this callback fires.
 * - MSVC 7.1 (/O2) schedules the `cmp [esp+0x8], -1` ahead of `push esi; mov esi, ecx; jne` to keep the fast-path branch minimal while preserving `this` in `esi` across the first call.
 */

class CSubSystemManager {
public:
    void SetSubState(int nState);
};

class CEngineContext {
public:
    unsigned char m_pad00[0xb4];
    CSubSystemManager* m_pSubSystem;
};

extern CEngineContext* g_pEngineContext;

class CStateController {
public:
    void SetActiveEntry(int nEntryId);
    void OnEntryChanged(int nUnusedParam, int nEntryId);
};

void CStateController::OnEntryChanged(int nUnusedParam, int nEntryId) {
    if (nEntryId == -1) {
        g_pEngineContext->m_pSubSystem->SetSubState(4);
        SetActiveEntry(-1);
    }
}
