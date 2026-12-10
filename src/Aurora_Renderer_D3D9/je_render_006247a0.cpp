// Function: je_render_006247a0
// Address:  0x006247a0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:23:16.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006247a0
/*
 * Notes:
 * CAurRenderNode::DispatchRender dispatches a renderable scene node in the Aurora D3D9 renderer to its type-specific rendering implementation based on the node type identifier stored at offset +0x00.
 * 
 * Algorithm: compares m_nNodeType (offset +0x00) sequentially against five global node-type constants (0x21, 0x61, 0x221, 0x821, and 0x4021). For each matching type, it invokes the corresponding type-cast/getter method on this (AsNodeA through AsNodeE) and tail-calls the appropriate render method on the returned CAurMeshImpl* (RenderTypeDefault for types A, C, and D; RenderTypeB for type B; RenderTypeE for type E). If none of the five constants match, it returns immediately.
 * 
 * Under MSVC 7.1 /O2, loading m_nNodeType once into eax and comparing against the five global extern unsigned int constants emits five chained cmp/jne guards with sibling tail-call jumps (mov ecx, eax / jmp) matching all 27 instructions with zero stack delta.
 */

extern unsigned int g_nNodeTypeA;
extern unsigned int g_nNodeTypeB;
extern unsigned int g_nNodeTypeC;
extern unsigned int g_nNodeTypeD;
extern unsigned int g_nNodeTypeE;

class CAurMeshImpl {
public:
    void RenderTypeDefault();
    void RenderTypeB();
    void RenderTypeE();
};

class CAurRenderNode {
public:
    unsigned int m_nNodeType;

    CAurMeshImpl* AsNodeA();
    CAurMeshImpl* AsNodeB();
    CAurMeshImpl* AsNodeC();
    CAurMeshImpl* AsNodeD();
    CAurMeshImpl* AsNodeE();

    void DispatchRender();
};

void CAurRenderNode::DispatchRender() {
    if (m_nNodeType == g_nNodeTypeA) {
        AsNodeA()->RenderTypeDefault();
    } else if (m_nNodeType == g_nNodeTypeB) {
        AsNodeB()->RenderTypeB();
    } else if (m_nNodeType == g_nNodeTypeC) {
        AsNodeC()->RenderTypeDefault();
    } else if (m_nNodeType == g_nNodeTypeD) {
        AsNodeD()->RenderTypeDefault();
    } else if (m_nNodeType == g_nNodeTypeE) {
        AsNodeE()->RenderTypeE();
    }
}
