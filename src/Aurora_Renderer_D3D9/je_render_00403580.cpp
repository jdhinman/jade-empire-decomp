// Function: je_render_00403580
// Address:  0x00403580 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:41:52.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403580
/*
 * Notes:
 * CAuroraMeshNode::GetWorldVertex is a __thiscall vertex-lookup and transformation helper in Aurora_Renderer_D3D9.cpp (70 bytes, VA 0x00403580, taking int32_t nVertexIndex and Vector3* pOutVertex with ret 0x8). It bounds-checks the mesh's local vertex array and writes the transformed 3D position into the caller-supplied output vector.
 * 
 * Parameters and struct layout:
 * - m_nVertexCount (+0xa0): int32_t count of vertices in the local vertex buffer.
 * - m_pVertices (+0xa4): Vector3* array (12-byte stride per element, indexed via `lea eax, [eax+eax*2]; lea edx, [edx+eax*4]`).
 * - nVertexIndex (stack arg +0x4): signed vertex index; only upper-bounded against m_nVertexCount (`nVertexIndex < m_nVertexCount`, no negative check).
 * - pOutVertex (stack arg +0x8): destination Vector3* left unmodified if m_pVertices is null or nVertexIndex >= m_nVertexCount.
 * 
 * Execution flow & MSVC 7.1 (/O2) codegen:
 * - Reserves 12 bytes (`sub esp, 0xc`) for the hidden struct-return (sret) temporary because `sizeof(Vector3) == 12` exceeds the 8-byte register return limit.
 * - Shrink-wraps `push esi`/`pop esi` around the vtable dispatch through slot 31 (vtable offset +0x7c, `TransformLocalVertex(const Vector3&)`), passing `&m_pVertices[nVertexIndex]` and the sret buffer pointer, then copies the three 32-bit components from the returned pointer in EAX into `*pOutVertex`.
 */

#include "je_common.h"

class CAuroraMeshNode {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual Vector3 TransformLocalVertex(const Vector3& vVertex);

    uint8_t m_pad04[0x9c];
    int32_t m_nVertexCount;
    Vector3* m_pVertices;

    void GetWorldVertex(int32_t nVertexIndex, Vector3* pOutVertex);
};

void CAuroraMeshNode::GetWorldVertex(int32_t nVertexIndex, Vector3* pOutVertex) {
    if (m_pVertices && nVertexIndex < m_nVertexCount) {
        *pOutVertex = TransformLocalVertex(m_pVertices[nVertexIndex]);
    }
}
