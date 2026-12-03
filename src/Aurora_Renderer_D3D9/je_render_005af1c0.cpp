// Function: je_render_005af1c0
// Address:  0x005af1c0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:57.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af1c0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005AF1C0, 149 bytes, 1 stack argument, ret 0x4) that gathers active render nodes from the renderer's scene/root pointer at offset +0x6C and dispatches a per-node operation with the supplied argument before returning 0. It constructs a stack-local 12-byte CExoArrayList<RenderNode*> (layout: +0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size) by zeroing num, array_size, and element in order, then calls the __cdecl C++ collector je_render_005adfb0(m_pSceneRoot, &nodes). If nodes.num > 0, it hoists the stack argument into edi and loops for i in [0, nodes.num), calling __thiscall je_render_005f4910(param) on each nodes.element[i]; because &nodes escaped to je_render_005adfb0, MSVC .NET 2003 reloads nodes.element and nodes.num on every iteration. Under /EHsc, the non-trivial inline destructor installs an fs:0x0 SEH unwind frame (state -1 -> 0 after construction, 0 -> -1 entering ~CExoArrayList), safely freeing nodes.element via CRT operator delete[] (je_crt_006b2306) if non-null even on exceptions. Edge cases: when nodes.num <= 0 the loop and edi spill are bypassed completely, and a null element buffer skips deallocation.
 */

#include "je_common.h"

struct RenderNode {
    void Apply(void *param);
};

template <typename T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }
    ~CExoArrayList() {
        if (element != 0) {
            delete[] element;
        }
    }
};

void CollectRenderNodes(void *root, CExoArrayList<RenderNode *> *outList);

struct AuroraRendererD3D9 {
    uint8_t m_pad00[0x6c];
    void *m_pSceneRoot;

    int32_t sub_005af1c0(void *param);
};

int32_t AuroraRendererD3D9::sub_005af1c0(void *param) {
    CExoArrayList<RenderNode *> nodes;
    CollectRenderNodes(m_pSceneRoot, &nodes);
    for (int32_t i = 0; i < nodes.num; ++i) {
        nodes.element[i]->Apply(param);
    }
    return 0;
}
