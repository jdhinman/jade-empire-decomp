// Function: je_render_006036b0
// Address:  0x006036b0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:03:58.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006036b0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderObject::DispatchRenderCallbacks (VA 0x006036b0, 77 bytes, Aurora_Renderer_D3D9.cpp) iterates in reverse over a render object's registered callback list and invokes every listener matching the dispatched event type or subscribed to the wildcard event code (11).
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x8):
 * - this (ECX -> ESI): CAuroraRenderObject instance
 *   - +0x220 (CAuroraRenderCallback** m_ppCallbacks): backing pointer array of a CExoArrayList of callback descriptors.
 *   - +0x224 (int m_nCallbackCount): current number of registered callbacks in the array.
 * - nEventType ([esp+4] -> EBX inside loop): integer event identifier being dispatched.
 * - pEventData ([esp+8] -> EBP inside loop): opaque event payload forwarded to each callback.
 * - CAuroraRenderCallback descriptor layout:
 *   - +0x00 (int m_nEventType): subscribed event ID, or 11 (0xB) to receive all event types.
 *   - +0x04 (__cdecl callback pointer): invoked as `m_pfnCallback(this, nEventType, m_pUserData, pEventData)`.
 *   - +0x08 (void* m_pUserData): per-listener context pointer passed as the third argument.
 * 
 * Algorithm & Side Effects:
 * Starts at index `m_nCallbackCount - 1` and counts down to 0. On each iteration, reloads `m_ppCallbacks` from `[this+0x220]` (safe against array reallocation during callback execution), reads entry `i`, and if `m_nEventType == 11 || m_nEventType == nEventType`, calls the `__cdecl` function pointer with `(this, nEventType, m_pUserData, pEventData)`. Reverse iteration also allows a callback to safely unregister itself from the tail or swap-remove without skipping earlier entries.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2 /G7`: uses `sub edi, 1` instead of `dec edi`, shrink-wraps `push ebx` / `push ebp` inside the `i >= 0` entry guard, aligns the loop header with `lea esp, [esp+0x0]`, and cleans the 4 `__cdecl` arguments with `add esp, 0x10`.
 */

#include "je_common.h"

class CAuroraRenderObject;

struct CAuroraRenderCallback {
    int m_nEventType;
    void (__cdecl *m_pfnCallback)(CAuroraRenderObject* pObject, int nEventType, void* pUserData, void* pEventData);
    void* m_pUserData;
};

class CAuroraRenderObject {
public:
    unsigned char m_pad000[0x220];
    CAuroraRenderCallback** m_ppCallbacks;
    int m_nCallbackCount;

    void DispatchRenderCallbacks(int nEventType, void* pEventData);
};

void CAuroraRenderObject::DispatchRenderCallbacks(int nEventType, void* pEventData) {
    for (int i = m_nCallbackCount - 1; i >= 0; --i) {
        CAuroraRenderCallback* pCallback = m_ppCallbacks[i];
        if (pCallback->m_nEventType == 11 || pCallback->m_nEventType == nEventType) {
            pCallback->m_pfnCallback(this, nEventType, pCallback->m_pUserData, pEventData);
        }
    }
}
