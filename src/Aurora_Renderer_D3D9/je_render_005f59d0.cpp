// Function: je_render_005f59d0
// Address:  0x005f59d0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:07:32.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f59d0
/*
 * Notes:
 * CAurMeshRenderer::PushPrimitives submits an indexed mesh draw batch in the Aurora D3D9 renderer, bracketed by virtual pre- and post-push hooks, and accumulates the rendered triangle count into global telemetry.
 * 
 * Key fields on SMeshGeometry (pointed to by m_pMesh at offset +0x04 on CAurMeshRenderer): m_nIndexCount (+0x98), m_nIndexToken (+0xA0), and m_nVertexCount (+0xA4).
 * 
 * Algorithm: caches m_pMesh into a local pointer pMesh and invokes virtual PrePushPrimitives() (vtable offset +0xD8). If pMesh->m_nIndexToken equals -1, it logs "INVALID -1 INDEX TOKEN IN PushPrimitives!\n" via ReportRenderError; otherwise it dispatches DrawIndexedMeshPrimitives(pMesh->m_nVertexCount, pMesh->m_nIndexCount, 0, pMesh->m_nIndexToken). Next, it adds pMesh->m_nIndexCount / 3 (compiled as signed magic multiplication by 0x55555556) to g_nRenderedTriangles, and tail-calls virtual PostPushPrimitives() (vtable offset +0xE0).
 * 
 * Under MSVC 7.1 /O2, caching m_pMesh into pMesh before PrePushPrimitives keeps pMesh live in edi across the virtual call, reproduces imul edi for the signed divide-by-3, and emits the tail-call jmp [edx+0xE0] to match all 33 instructions with zero stack delta.
 */

extern "C" void ReportRenderError(const char* szMessage);
extern "C" void DrawIndexedMeshPrimitives(int nVertexCount, int nIndexCount, int nStartIndex, int nIndexToken);
extern int g_nRenderedTriangles;

struct SMeshGeometry {
    int m_nPad0[38];
    int m_nIndexCount;
    int m_nPad9C;
    int m_nIndexToken;
    int m_nVertexCount;
};

class CAurMeshRenderer {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4();
    virtual void PrePushPrimitives();
    virtual void VDC();
    virtual void PostPushPrimitives();

    SMeshGeometry* m_pMesh;

    void PushPrimitives();
};

void CAurMeshRenderer::PushPrimitives() {
    SMeshGeometry* pMesh = m_pMesh;
    PrePushPrimitives();
    if (pMesh->m_nIndexToken == -1) {
        ReportRenderError("INVALID -1 INDEX TOKEN IN PushPrimitives!\n");
    } else {
        DrawIndexedMeshPrimitives(pMesh->m_nVertexCount, pMesh->m_nIndexCount, 0, pMesh->m_nIndexToken);
    }
    g_nRenderedTriangles += pMesh->m_nIndexCount / 3;
    PostPushPrimitives();
}
