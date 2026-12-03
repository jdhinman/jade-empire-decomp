// Function: je_render_005eb260
// Address:  0x005eb260 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:49.778Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb260
/*
 * Notes:
 * Purpose: Looks up a render node by a primary identifier via je_render_005e8050 and falls back to a secondary identifier if the first lookup returns NULL, then converts two degree-valued float parameters to radians (multiplying by 0.01745329f) and forwards them to je_render_005f3130. Struct offsets: RenderNode+0x444 holds a pointer (m_pSub) to a RendererSub object passed in ECX for the __thiscall method SetAngles(float, float). ABI/codegen rationale: sub_005eb260 is __cdecl returning bool in AL. Using sequential `if (!node) node = ...;` followed by `if (node) { ... return true; } return false;` induces MSVC .NET 2003 (/O2) to emit `jne` around the fallback call, `je` to the trailing `xor al, al; ret`, and `sub esp, 0x8` with right-to-left x87 `fmul`/`fstp` stores at `[esp+0x4]` and `[esp]`. Edge cases: When the first lookup succeeds, the fallback lookup is skipped; when both return NULL, offset +0x444 is never dereferenced and the function returns false.
 */

#include "je_common.h"

struct RendererSub {
    void SetAngles(float x, float y);
};

struct RenderNode {
    uint8_t pad[0x444];
    RendererSub* m_pSub;
};

extern RenderNode* __cdecl FindRenderNode(const char* name);

bool __cdecl sub_005eb260(float a, float b) {
    RenderNode* node = FindRenderNode("name1");
    if (!node) {
        node = FindRenderNode("name2");
    }
    if (node) {
        const float degToRad = 0.01745329f;
        node->m_pSub->SetAngles(a * degToRad, b * degToRad);
        return true;
    }
    return false;
}
