// Function: je_render_00632b20
// Address:  0x00632b20 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:44:43.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632b20
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraRenderNode::CAuroraRenderNode() is the default constructor for a polymorphic Aurora D3D9 renderer node/resource class in Aurora_Renderer_D3D9.cpp. It installs the class vtable pointer and clears its initialization flag and six 32-bit resource/buffer descriptors to zero.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall constructor (this pointer in ECX, 0 stack arguments, returns this in EAX, plain ret).
 * - CAuroraRenderNode layout:
 *   - +0x00: vftable pointer (set to CAuroraRenderNode::`vftable`).
 *   - +0x68: unsigned char m_bInitialized (cleared to 0).
 *   - +0x6c .. +0x80: six consecutive 32-bit fields (m_nVertexCount, m_nIndexCount, m_pVertexBuffer, m_pIndexBuffer, m_pMaterial, m_pTexture), all cleared to 0.
 * 
 * Algorithm & Side Effects:
 * Moves this into EAX, zeroes ECX via xor ecx, ecx, installs the vtable pointer at [this+0x00], zeroes the six consecutive 32-bit fields from +0x6c through +0x80, clears the boolean/byte flag at +0x68 using cl, and returns this in EAX. Fields in +0x04..+0x67 are left untouched (e.g., POD transform or base-class storage initialized elsewhere).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) reuses ECX as a shared zero register (xor ecx, ecx) after moving this into EAX, allowing compact 3-byte register-to-memory stores for offsets +0x6c..+0x7c, a disp32 store for +0x80, and mov byte ptr [eax+0x68], cl for the trailing byte store.
 */

class CAuroraRenderNode {
public:
    CAuroraRenderNode();
    virtual ~CAuroraRenderNode();

    unsigned char m_pad04[0x64];
    unsigned char m_bInitialized;
    unsigned char m_pad69[3];
    int m_nVertexCount;
    int m_nIndexCount;
    void* m_pVertexBuffer;
    void* m_pIndexBuffer;
    void* m_pMaterial;
    void* m_pTexture;
};

CAuroraRenderNode::CAuroraRenderNode() {
    m_nVertexCount = 0;
    m_nIndexCount = 0;
    m_pVertexBuffer = 0;
    m_pIndexBuffer = 0;
    m_pMaterial = 0;
    m_pTexture = 0;
    m_bInitialized = 0;
}
