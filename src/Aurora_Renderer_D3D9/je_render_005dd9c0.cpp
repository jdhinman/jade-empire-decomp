// Function: je_render_005dd9c0
// Address:  0x005dd9c0 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:55:23.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd9c0
/*
 * Notes:
 * DispatchShaderNodeEvent is a D3D9 Aurora renderer shader-node callback dispatcher that routes 11 event opcodes (`0..10`) via a dense direct jump table (`0x5ddaa8`) to virtual methods or pass-specific `__cdecl` helpers.
 * 
 * Parameters and struct layout:
 * - `pRenderer` (`CShaderRenderer*`, `[esp+0x4]`): active D3D9 renderer context forwarded to pass helpers.
 * - `nEventId` (`uint32_t`, `[esp+0x8]`): unsigned event opcode checked against `0xA`.
 * - `pNode` (`CShaderNode*`, `[esp+0xC]`): shader node with virtual table at `+0x00` (`+0x04` `SetUserData(void*)`, `+0x20` `InitializeState()`), `CShaderRenderState* m_pState` at `+0x10` (virtual destructor at vtable `+0x00`), `int32_t m_bOwnsState` at `+0x20`, and `uint32_t m_nRenderFlags` at `+0x28`.
 * - `pParam` (`void**`, `[esp+0x10]`): pointer to user-data payload dereferenced in `case 7`.
 * 
 * Algorithm and side effects:
 * - `case 7`: invokes `pNode->SetUserData(*pParam)`.
 * - `case 10`: if `pNode->m_bOwnsState != 0`, deletes `pNode->m_pState` via its virtual scalar deleting destructor (`push 1; call [eax]`) if non-null and clears `m_pState = 0`.
 * - `case 0`: tail-calls `pNode->InitializeState()` (`jmp [edx+0x20]`).
 * - `case 1`, `case 3`, `case 2`: unconditionally invoke `ApplyShaderPass1/3/2(pRenderer, pNode->m_pState)` (`0x5dd890`, `0x5dd8d0`, `0x5dd910`).
 * - `case 4`, `case 5`: guard `ApplyShaderPass4/5` (`0x5dd930`, `0x5dd960`) on `(m_nRenderFlags & 1) != 0`.
 * - `case 6`: guards `ApplyShaderPass6` (`0x5dd990`) on `(m_nRenderFlags & 2) != 0`.
 * - `case 8`, `case 9`, and values `> 10` return immediately without side effects.
 * 
 * Compiler codegen notes:
 * - Ordering the switch cases in exact binary layout order (`7, 10, 0, 1, 3, 2, 4, 5, 6`) reproduces every basic block, register choice (`eax/ecx/edx`), and direct jump-table entry, with zero-arg `__thiscall` `InitializeState()` automatically tail-called from `case 0`.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CShaderRenderer;

class CShaderRenderState {
public:
    virtual ~CShaderRenderState();
};

class CShaderNode {
public:
    virtual ~CShaderNode();
    virtual void SetUserData(void* pData);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void InitializeState();

    unsigned char m_pad04[0x0C];
    CShaderRenderState* m_pState;
    unsigned char m_pad14[0x0C];
    int32_t m_bOwnsState;
    unsigned char m_pad24[0x04];
    uint32_t m_nRenderFlags;
};

extern "C" {
    void __cdecl ApplyShaderPass1(CShaderRenderer* pRenderer, CShaderRenderState* pState);
    void __cdecl ApplyShaderPass3(CShaderRenderer* pRenderer, CShaderRenderState* pState);
    void __cdecl ApplyShaderPass2(CShaderRenderer* pRenderer, CShaderRenderState* pState);
    void __cdecl ApplyShaderPass4(CShaderRenderer* pRenderer, CShaderRenderState* pState);
    void __cdecl ApplyShaderPass5(CShaderRenderer* pRenderer, CShaderRenderState* pState);
    void __cdecl ApplyShaderPass6(CShaderRenderer* pRenderer, CShaderRenderState* pState);
}

void __cdecl DispatchShaderNodeEvent(CShaderRenderer* pRenderer, uint32_t nEventId, CShaderNode* pNode, void** pParam) {
    switch (nEventId) {
    case 7:
        pNode->SetUserData(*pParam);
        break;
    case 10:
        if (pNode->m_bOwnsState) {
            if (pNode->m_pState) {
                delete pNode->m_pState;
            }
            pNode->m_pState = 0;
        }
        break;
    case 0:
        pNode->InitializeState();
        break;
    case 1:
        ApplyShaderPass1(pRenderer, pNode->m_pState);
        break;
    case 3:
        ApplyShaderPass3(pRenderer, pNode->m_pState);
        break;
    case 2:
        ApplyShaderPass2(pRenderer, pNode->m_pState);
        break;
    case 4:
        if (pNode->m_nRenderFlags & 1) {
            ApplyShaderPass4(pRenderer, pNode->m_pState);
        }
        break;
    case 5:
        if (pNode->m_nRenderFlags & 1) {
            ApplyShaderPass5(pRenderer, pNode->m_pState);
        }
        break;
    case 6:
        if (pNode->m_nRenderFlags & 2) {
            ApplyShaderPass6(pRenderer, pNode->m_pState);
        }
        break;
    }
}
