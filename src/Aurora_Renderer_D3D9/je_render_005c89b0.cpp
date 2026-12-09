// Function: je_render_005c89b0
// Address:  0x005c89b0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:12:34.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c89b0
/*
 * Notes:
 * Releases global render cache heap allocations and Direct3D COM resource interfaces during renderer teardown or device reset.
 * 
 * Subsystem & Role:
 * Part of the rendering subsystem's global resource cleanup path. Safely frees six heap-allocated vertex/index cache buffers and releases three Direct3D COM object pointers (such as vertex declarations or dynamic render surfaces) stored in static globals.
 * 
 * Parameters & Globals:
 * - No parameters; operates on module-level globals (`g_bKeepStaticBuffers`, six heap pointers `g_pVertexCacheA..C` and `g_pIndexCacheA..C`, and three COM interface pointers `g_pShaderDeclA..C`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks the byte flag `g_bKeepStaticBuffers`. When zero, calls `free` on the first three cache pointers, resets all three to NULL, then calls `free` on the remaining three cache pointers and resets them to NULL.
 * 2. Independently checks each of the three COM pointers for non-NULL; if present, invokes virtual slot 2 (`IUnknown::Release`, `__stdcall`) and clears the global pointer to NULL.
 * 
 * Edge Cases & Invariants:
 * - When `g_bKeepStaticBuffers` is non-zero, heap cache buffers are preserved while COM resources are still released (standard pattern for device-lost recovery).
 * - Passing NULL to `free` is safe, so no per-pointer NULL checks guard the six `free` calls.
 * 
 * Compiler Codegen:
 * MSVC 7.1 caches zero in callee-saved `ebx` across all comparisons and pointer nulling, batches stack cleanup for the six `__cdecl` `free` calls into a single `add esp, 0x18`, and uses `mov eax, [global]; cmp eax, ebx; je` for each COM release guard.
 */

extern "C" void free(void* pBlock);

struct IRenderComResource {
    virtual long __stdcall QueryInterface(const void* pIid, void** ppObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

extern unsigned char g_bKeepStaticBuffers;
extern IRenderComResource* g_pShaderDeclA;
extern IRenderComResource* g_pShaderDeclB;
extern IRenderComResource* g_pShaderDeclC;
extern void* g_pVertexCacheA;
extern void* g_pVertexCacheB;
extern void* g_pVertexCacheC;
extern void* g_pIndexCacheA;
extern void* g_pIndexCacheB;
extern void* g_pIndexCacheC;

void ReleaseGlobalRenderCaches() {
    if (!g_bKeepStaticBuffers) {
        free(g_pVertexCacheA);
        free(g_pVertexCacheB);
        free(g_pVertexCacheC);
        g_pVertexCacheA = 0;
        g_pVertexCacheC = 0;
        g_pVertexCacheB = 0;

        free(g_pIndexCacheA);
        free(g_pIndexCacheB);
        free(g_pIndexCacheC);
        g_pIndexCacheA = 0;
        g_pIndexCacheB = 0;
        g_pIndexCacheC = 0;
    }

    if (g_pShaderDeclA) {
        g_pShaderDeclA->Release();
        g_pShaderDeclA = 0;
    }
    if (g_pShaderDeclB) {
        g_pShaderDeclB->Release();
        g_pShaderDeclB = 0;
    }
    if (g_pShaderDeclC) {
        g_pShaderDeclC->Release();
        g_pShaderDeclC = 0;
    }
}
