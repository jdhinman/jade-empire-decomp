// Function: je_render_005e4510
// Address:  0x005e4510 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:41:31.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4510
/*
 * Notes:
 * Role & Subsystem:
 * Renderer subsystem singleton teardown routine in Aurora_Renderer_D3D9.cpp (VA 0x005E4510, 46 bytes; invoked from renderer shutdown paths at VA 0x0059CB10 and VA 0x005FF670). Cleanly destroys the active renderer manager instance and resets its initialization state.
 * 
 * Parameters & State:
 * Takes no parameters and returns `void`. Operates on two process-wide globals in `.bss`:
 * - `g_pRenderManager` (VA `0x0079E0F8`): pointer to the polymorphic `CRenderManager` singleton instance.
 * - `g_bRenderManagerInitialized` (VA `0x0079E0FC`): integer boolean flag indicating whether the singleton has been initialized.
 * 
 * Algorithm & Side Effects:
 * Checks whether `g_bRenderManagerInitialized` (`0x0079E0FC`) is non-zero. If uninitialized, returns immediately. Otherwise clears `g_bRenderManagerInitialized` to `0`, checks `g_pRenderManager` (`0x0079E0F8`) for null, and if non-null invokes its virtual scalar deleting destructor (`vtable[0]` with flag `1`) before resetting `g_pRenderManager` to `NULL`.
 * 
 * Edge Cases & Invariants:
 * Idempotent across repeated calls: clearing `g_bRenderManagerInitialized` before calling the virtual destructor also guards against re-entrant shutdown calls triggered from within `~CRenderManager()`. Safe when `g_pRenderManager` is already null.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) emits a frameless 11-instruction sequence (`stack_delta = 0`), scheduling the store `mov DWORD PTR ds:0x79E0FC, 0` between `test ecx, ecx` and the null-check branch `je` of the `delete` expression.
 */

#include "je_common.h"

class CRenderManager {
public:
    virtual ~CRenderManager();
};

extern CRenderManager* g_pRenderManager;
extern int g_bRenderManagerInitialized;

void __cdecl ShutdownRenderManager()
{
    if (g_bRenderManagerInitialized != 0)
    {
        g_bRenderManagerInitialized = 0;
        delete g_pRenderManager;
        g_pRenderManager = 0;
    }
}
