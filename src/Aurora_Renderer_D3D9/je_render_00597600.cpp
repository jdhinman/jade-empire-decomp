// Function: je_render_00597600
// Address:  0x00597600 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:24:36.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597600
/*
 * Notes:
 * Subsystem: Direct3D9 Renderer Global Teardown (Aurora_Renderer_D3D9.cpp).
 * Role: Cleanly destroys the active D3D9 render context, drains and deletes the intrusive global list of tracked D3D9 resource nodes, clears the swap-chain pointer, releases the root `IDirect3D9` COM interface, and returns `0`.
 * 
 * Globals & Lifecycle Targets:
 * - `g_pD3D9Context` (`0x76ea40`): active `CD3D9RenderContext*`; shut down via `Shutdown(true)` (`0x595da0`, which releases the embedded `IDirect3DDevice9*` at `+0x5e8`), nulled, and accompanied by resetting `g_nActiveAdapterIndex` (`0x75d050`) to `-1`.
 * - `g_pResourceListHead` (`0x76ea34`): head pointer of a linked list of `CD3D9ResourceNode*` objects whose destructor (`0x596350`) unlinks each node from `g_pResourceListHead` before `operator delete` (`0x6b2306`) frees its memory.
 * - `g_pSwapChain` (`0x76ea38`): cleared to `0`.
 * - `g_pDirect3D9` (`0x76ea3c`): root `IDirect3D9*` COM pointer released via virtual `+0x08` (`Release()`) and nulled.
 * 
 * Algorithm & Compiler Codegen Details:
 * Deletes `g_pD3D9Context` when non-null, then runs `while (g_pResourceListHead != 0) delete g_pResourceListHead;` (shrink-wrapping `push esi` around the loop and emitting the standard MSVC null check inside `delete`). Clears `g_pSwapChain`, releases `g_pDirect3D9` if non-null, and returns `0`. Modders integrating D3D9 wrappers or overlay hooks (such as ReShade or custom shaders) should hook `ShutdownD3D9Renderer` to release custom GPU resources before `IDirect3D9::Release()`.
 */

class IDirect3D9 {
public:
    virtual void __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class CD3D9RenderContext {
public:
    void Shutdown(bool bReleaseDevice);
};

class CD3D9ResourceNode {
public:
    ~CD3D9ResourceNode();
};

extern CD3D9RenderContext* g_pD3D9Context;
extern int g_nActiveAdapterIndex;
extern CD3D9ResourceNode* g_pResourceListHead;
extern void* g_pSwapChain;
extern IDirect3D9* g_pDirect3D9;

int __cdecl ShutdownD3D9Renderer() {
    if (g_pD3D9Context != 0) {
        g_pD3D9Context->Shutdown(true);
        g_pD3D9Context = 0;
        g_nActiveAdapterIndex = -1;
    }
    while (g_pResourceListHead != 0) {
        delete g_pResourceListHead;
    }
    g_pSwapChain = 0;
    if (g_pDirect3D9 != 0) {
        g_pDirect3D9->Release();
        g_pDirect3D9 = 0;
    }
    return 0;
}
