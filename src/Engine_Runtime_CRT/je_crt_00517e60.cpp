// Function: je_crt_00517e60
// Address:  0x00517e60 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:57.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517e60
/*
 * Notes:
 * Forwards a two-argument callback invocation to a zero-argument __thiscall method on a global singleton object at 0x0075b528 (CNWEventDispatcher::OnResetCallback, Engine_Runtime_CRT.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall (or __stdcall) function taking 2 unused 32-bit stack arguments (`ret 0x8`).
 * - Calls the 0-argument __thiscall member function at 0x0051c2e0 with ECX set to the static global instance address 0x0075b528.
 * 
 * Algorithm & Codegen Notes:
 * - Loads the global instance address into ECX via `mov ecx, <addr>`, invokes the member function via `call`, and cleans its own 8-byte stack parameter frame with `ret 0x8`. Because the callee cleans 0 bytes while the wrapper must clean 8 bytes, MSVC 7.1 cannot emit a tail-call `jmp` and emits `call` followed by `ret 0x8`.
 */

class CGlobalSystemManager {
public:
    void ResetState();
};

extern CGlobalSystemManager g_GlobalSystemManager;

class CNWEventDispatcher {
public:
    void OnResetCallback(int nParam0, int nParam1);
};

void CNWEventDispatcher::OnResetCallback(int nParam0, int nParam1) {
    g_GlobalSystemManager.ResetState();
}
