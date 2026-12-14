// Function: je_render_0055a4d0
// Address:  0x0055a4d0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:58.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a4d0
/*
 * Notes:
 * CAurD3D9Controller::HandleEvent (Aurora_Renderer_D3D9.cpp, VA 0x0055a4d0, 34 bytes) handles a 2-argument __thiscall event notification: when the second parameter equals `1`, it resets the sub-controller at offset +0x28 with argument `0` and sets the completion/initialized flag at offset +0x10cc to `1`.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer/UI controller subsystem (`Aurora_Renderer_D3D9.cpp`). Acts as a lightweight event callback that triggers a mode reset on an owned sub-object and records state transition completion on event type `1`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurD3D9Controller` instance.
 * - `nUnused` (`[esp+0x4]`): unused first 32-bit event parameter.
 * - `nEventType` (`[esp+0x8]`): event type/code checked against `1`; both parameters are callee-cleaned via `ret 0x8`.
 * - `+0x28` (`m_pSubController`): pointer to `CAurSubController` receiving `SetMode(0)` (`0x0051bf00`).
 * - `+0x10cc` (`m_bInitialized`): 32-bit integer state flag set to `1` after `SetMode(0)` returns.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `nEventType` (`[esp+0x8]`) against `1` while saving `esi` and copying `this` (`ecx`) into `esi`.
 * 2. If `nEventType != 1`, skips the body, restores `esi`, and returns (`ret 0x8`).
 * 3. If `nEventType == 1`, loads `m_pSubController` (`[esi+0x28]`) into ECX, pushes `0`, calls `CAurSubController::SetMode(0)` (`0x0051bf00`), writes `1` to `[esi+0x10cc]`, restores `esi`, and returns (`ret 0x8`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Performs `cmp DWORD PTR [esp+0x8], 1` before `push esi; mov esi, ecx` (neither modifies EFLAGS), avoiding an extra `[esp+0xc]` displacement calculation.
 */

class CAurSubController {
public:
    void SetMode(int nMode);
};

class CAurD3D9Controller {
public:
    unsigned char m_pad0000[0x28];
    CAurSubController* m_pSubController;
    unsigned char m_pad002C[0x10a0];
    int m_bInitialized;

    void HandleEvent(int nUnused, int nEventType);
};

void CAurD3D9Controller::HandleEvent(int nUnused, int nEventType) {
    if (nEventType == 1) {
        m_pSubController->SetMode(0);
        m_bInitialized = 1;
    }
}
