// Function: je_render_0061d660
// Address:  0x0061d660 (1175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:54.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d660
/*
 * Notes:
 * Purpose: Recursively walks an Aurora D3D9 model/scene node hierarchy and updates a global renderer memory-usage counter (`g_nRendererNodeMemoryBytes`) scaled by `nSign` (typically `+1` when loading/registering a node tree and `-1` when unloading/freeing it). Struct layout for `CAuroraModelNode`: `+0x2c` (`m_pChildren`, `CAuroraNodeRef**`) is the pointer array of child node references; `+0x30` (`m_nNumChildren`, `int32_t`) is the child count (4 bytes per entry); `+0x44` (`m_nControllerDataCount`, `int32_t`) is a 16-byte-per-element count with 6 fixed header/base slots (`(count + 6) * 16` bytes, e.g., 4-float vectors/transforms); `+0x58` (`m_nControllerKeyCount`, `int32_t`) is a 4-byte-per-element count (`count * 4` bytes). Each child entry at `m_pChildren[i]` exposes a `__thiscall` accessor (`je_render_0059d190`) returning the resolved `CAuroraModelNode*`. ABI and codegen rationale: Despite the initial ABI hint, the function is `__cdecl` taking two stack arguments (`pNode` at `[esp+0x44]` and `nSign` at `[esp+0x4c]` after `sub esp, 0x3c` and `push ebp; push edi`) and immediately overwrites `ecx` with the global counter. In the original binary, MSVC .NET 2003 with `/O2 /Ob2 /G7` unrolled 9 recursive inlining levels (10 total traversal levels, spilling alternating `ebp`/`esi` node pointers and loop indices into the `0x3c`-byte local frame and reusing the dead `nSign` stack slot at `[esp+0x54]` for level 8) before emitting the real recursive call at level 9. Because `/Ob2` without `inline_recursion(on)` does not self-inline direct recursion cycles, `CNodeMemoryAccumulator<10>` with `__forceinline` reproduces the exact 10-level unroll cleanly in standard C++ without pragmas, and specializing `<1>` to call `sub_0061d660(pNode->m_pChildren[i]->GetNode(), nSign)` directly matches the right-to-left `push edi` before `call GetNode` ordering. Edge cases: If `m_nNumChildren <= 0` at the root, `ebx` and `esi` are never pushed and the function returns immediately after accounting for the root node; `pNode` is assumed non-null.
 */

#include "je_common.h"

struct CAuroraModelNode;

struct CAuroraNodeRef {
    CAuroraModelNode* GetNode();
};

struct CAuroraModelNode {
    uint8_t m_pad00[0x2c];
    CAuroraNodeRef** m_pChildren;
    int32_t m_nNumChildren;
    uint8_t m_pad34[0x10];
    int32_t m_nControllerDataCount;
    uint8_t m_pad48[0x10];
    int32_t m_nControllerKeyCount;
};

extern int32_t g_nRendererNodeMemoryBytes;

void __cdecl sub_0061d660(CAuroraModelNode* pNode, int32_t nSign);

template <int Depth>
struct CNodeMemoryAccumulator {
    static __forceinline void Walk(CAuroraModelNode* pNode, int32_t nSign) {
        g_nRendererNodeMemoryBytes += pNode->m_nControllerKeyCount * nSign * 4;
        g_nRendererNodeMemoryBytes += (pNode->m_nControllerDataCount + 6) * nSign * 16;
        g_nRendererNodeMemoryBytes += pNode->m_nNumChildren * nSign * 4;
        for (int32_t i = 0; i < pNode->m_nNumChildren; ++i) {
            CNodeMemoryAccumulator<Depth - 1>::Walk(pNode->m_pChildren[i]->GetNode(), nSign);
        }
    }
};

template <>
struct CNodeMemoryAccumulator<1> {
    static __forceinline void Walk(CAuroraModelNode* pNode, int32_t nSign) {
        g_nRendererNodeMemoryBytes += pNode->m_nControllerKeyCount * nSign * 4;
        g_nRendererNodeMemoryBytes += (pNode->m_nControllerDataCount + 6) * nSign * 16;
        g_nRendererNodeMemoryBytes += pNode->m_nNumChildren * nSign * 4;
        for (int32_t i = 0; i < pNode->m_nNumChildren; ++i) {
            sub_0061d660(pNode->m_pChildren[i]->GetNode(), nSign);
        }
    }
};

void __cdecl sub_0061d660(CAuroraModelNode* pNode, int32_t nSign) {
    CNodeMemoryAccumulator<10>::Walk(pNode, nSign);
}
