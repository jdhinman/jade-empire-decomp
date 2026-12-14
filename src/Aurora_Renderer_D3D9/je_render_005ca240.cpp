// Function: je_render_005ca240
// Address:  0x005ca240 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:40:39.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca240
/*
 * Notes:
 * Role & Subsystem:
 * AurEndScene is a Direct3D 9 scene-lifecycle wrapper in the Aurora D3D9 renderer core (originally .\aurdxcore.cpp, line 14829 / 0x39ed). It pairs with the renderer's BeginScene wrapper to close an active D3D9 rendering scene safely before present, target switches, or device reset.
 * 
 * Parameters & Global State:
 * - Takes no parameters and returns void.
 * - g_bInScene (uint8_t / bool at global address 0x76f90c): tracks whether IDirect3DDevice9::BeginScene has been called without a matching EndScene.
 * - g_pD3DDevice (IDirect3DDevice9* at global address 0x76f4f8): active Direct3D 9 device interface pointer.
 * - IDirect3DDevice9::EndScene resides at COM vtable slot 42 (byte offset 0xa8), using __stdcall with pThis pushed on the stack.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether g_bInScene is non-zero; if not inside an active scene, returns immediately.
 * 2. Loads g_pD3DDevice and checks for null; if no device is active, returns immediately.
 * 3. Invokes g_pD3DDevice->EndScene() via COM vtable offset 0xa8 and captures the returned HRESULT.
 * 4. Passes the HRESULT along with the source file literal ".\aurdxcore.cpp" and line number 14829 (0x39ed) to CheckD3DResult for diagnostic logging/error handling.
 * 5. Resets g_bInScene to 0 so subsequent EndScene calls become safe no-ops.
 * 
 * Edge Cases & Invariants:
 * Idempotent when called multiple times or when no D3D9 device exists. Note that g_bInScene is cleared unconditionally after EndScene and CheckD3DResult return, even if EndScene reported an error HRESULT.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), storing the HRESULT in a local variable before calling CheckD3DResult ensures the __stdcall COM call (push eax; call DWORD PTR [ecx+0xa8]) executes before pushing the right-to-left __cdecl arguments (0x39ed, file string, hr) and cleaning 0xc bytes via add esp, 0xc.
 */

#include "je_common.h"

struct IDirect3DDevice9;

struct IDirect3DDevice9Vtbl {
    void* m_pad[42];
    long (__stdcall *EndScene)(IDirect3DDevice9* pThis);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern uint8_t g_bInScene;
extern IDirect3DDevice9* g_pD3DDevice;

void CheckD3DResult(long hr, const char* szFile, int nLine);

void AurEndScene() {
    if (g_bInScene && g_pD3DDevice) {
        long hr = g_pD3DDevice->lpVtbl->EndScene(g_pD3DDevice);
        CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x39ed);
        g_bInScene = 0;
    }
}
