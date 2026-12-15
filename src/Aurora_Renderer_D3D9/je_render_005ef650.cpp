// Function: je_render_005ef650
// Address:  0x005ef650 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:19:23.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef650
/*
 * Notes:
 * CRenderer::UnloadNode unloads a loaded, unlocked render node, invokes its optional unload callback, flushes associated GPU/render resources, and releases the primary or alternate (`"%s-a"`) named asset.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (CRenderer*, passed in `ecx` / saved in `edi`): renderer instance forwarded to internal helper `CleanupNodeResources` in `eax`.
 * - `CRenderNode* pNode` (`[esp+0x4c]`, saved in `esi`, cleaned via `ret 4`):
 *   - `+0xac`: optional member function pointer callback `void (CRenderNode::*m_pfnOnUnload)(CRenderNode*)`.
 *   - `+0xb0..+0xef`: 64-byte null-terminated asset name `m_szName`.
 *   - `+0xf0`: `unsigned char m_bLoaded` (must be non-zero to unload; cleared to `0` before callback).
 *   - `+0xf2`: `unsigned char m_bLocked` (if non-zero, unload is skipped).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless `pNode->m_bLoaded != 0` and `pNode->m_bLocked == 0`.
 * 2. Clears `pNode->m_bLoaded = 0` and, if `m_pfnOnUnload` is non-null, invokes `(pNode->*(pNode->m_pfnOnUnload))(pNode)`.
 * 3. Calls internal same-TU helper `CleanupNodeResources` (custom register ABI passing `this` in `eax`).
 * 4. Looks up `pNode->m_szName` via `FindAssetByName`; if not found or `pAsset->ReleaseAsset(0)` returns 0, formats `"%s-a"` into a 64-byte stack buffer (`sprintf`) and invokes the global `g_pfnReleaseAssetByName` callback.
 * 
 * Compiler Codegen Notes:
 * The 64-byte `char szAltName[64]` triggers MSVC 7.1 `/GS` stack cookie protection (`sub esp, 0x44`, `__security_check_cookie`). Defining `CleanupNodeResources` as `static __declspec(noinline)` causes MSVC 7.1 `/O2` to emit the exact `mov eax, edi; call` custom register ABI.
 */

#include <stdio.h>

class CRenderNode;

typedef void (CRenderNode::*RenderNodeCallback)(CRenderNode*);

class CAssetObject {
public:
    int ReleaseAsset(int nFlag);
};

class CRenderNode {
public:
    void** m_pItems;
    int m_nItemCount;
    unsigned char m_pad08[0xa4];
    RenderNodeCallback m_pfnOnUnload;
    char m_szName[0x40];
    unsigned char m_bLoaded;
    unsigned char m_bPadF1;
    unsigned char m_bLocked;
};

class CRenderer {
public:
    int m_nState;
    void UnloadNode(CRenderNode* pNode);
};

extern CAssetObject* __cdecl FindAssetByName(const char* szName);
extern void (__cdecl *g_pfnReleaseAssetByName)(const char* szName);
extern void __cdecl FlushRenderer(CRenderer* pRenderer);

static __declspec(noinline) void CleanupNodeResources(CRenderer* pRenderer) {
    FlushRenderer(pRenderer);
}

void CRenderer::UnloadNode(CRenderNode* pNode) {
    if (pNode->m_bLoaded && !pNode->m_bLocked) {
        pNode->m_bLoaded = 0;
        if (pNode->m_pfnOnUnload) {
            (pNode->*(pNode->m_pfnOnUnload))(pNode);
        }
        CleanupNodeResources(this);
        CAssetObject* pAsset = FindAssetByName(pNode->m_szName);
        if (!pAsset || !pAsset->ReleaseAsset(0)) {
            char szAltName[64];
            sprintf(szAltName, "%s-a", pNode->m_szName);
            g_pfnReleaseAssetByName(szAltName);
        }
    }
}
