// Function: je_render_005b27a0
// Address:  0x005b27a0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:05:56.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b27a0
/*
 * Notes:
 * Factory method CAuroraModelNode::CreateRenderNode in Aurora_Renderer_D3D9.cpp that instantiates a runtime D3D9 render node (CAuroraRenderNodeD3D9, 0x44 bytes) bound to this model node definition and synchronizes its initial transform state.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CAuroraModelNode*`): Source model node definition holding default transform data (`+0x10` Vector3 position, `+0x1c` orientation).
 * - Allocated `CAuroraRenderNodeD3D9` (0x44 bytes):
 *   - `+0x00`: vtable pointer (initialized by constructor `0x005b1dd0` to `0x007064b8`).
 *   - `+0x04`: `m_pSourceNode` back-pointer to the owning `CAuroraModelNode`.
 *   - `+0x08..+0x10`: `m_vPosition` (Vector3, zero-initialized).
 *   - `+0x14..+0x20`: `m_qOrientation` (Quaternion, initialized to identity `1.0f, 0, 0, 0`).
 *   - `+0x24`: `m_fScale` (float, initialized to `1.0f`).
 *   - `+0x28`: `m_bFlags` (byte, initialized to 0), followed by 6 zeroed uint32 fields (`+0x2c..+0x40`).
 *   - Vtable slot 47 (`+0xbc`, `SyncTransformFromNode` at `0x0059df50`): copies the initial position and orientation from `m_pSourceNode` into the new render node instance.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 0x44 bytes via global `operator new`.
 * 2. If allocation succeeds, invokes the non-throwing constructor `CAuroraRenderNodeD3D9(this)`.
 * 3. Unconditionally invokes virtual slot `+0xbc` (`SyncTransformFromNode`) on the resulting pointer and returns it in `EAX`.
 * 
 * Edge Cases & Compiler Codegen:
 * - Because `CAuroraRenderNodeD3D9`'s constructor is non-throwing (`throw()`), MSVC 7.1 `/O2 /EHsc` omits SEH frame setup (`fs:[0]`) around `new`.
 * - The compiler tail-duplicates the post-`new` virtual call (`mov eax, [esi]; mov ecx, esi; call [eax+0xbc]`) and epilogue into both the non-null and null (`xor esi, esi`) branches, meaning an OOM null return would dereference a null vtable pointer.
 */

#include "je_common.h"

class CAuroraModelNode;

class CAuroraRenderNodeD3D9 {
public:
    CAuroraRenderNodeD3D9(CAuroraModelNode* pSourceNode) throw();

    virtual void DummyVFunc00();
    virtual void DummyVFunc01();
    virtual void DummyVFunc02();
    virtual void DummyVFunc03();
    virtual void DummyVFunc04();
    virtual void DummyVFunc05();
    virtual void DummyVFunc06();
    virtual void DummyVFunc07();
    virtual void DummyVFunc08();
    virtual void DummyVFunc09();
    virtual void DummyVFunc10();
    virtual void DummyVFunc11();
    virtual void DummyVFunc12();
    virtual void DummyVFunc13();
    virtual void DummyVFunc14();
    virtual void DummyVFunc15();
    virtual void DummyVFunc16();
    virtual void DummyVFunc17();
    virtual void DummyVFunc18();
    virtual void DummyVFunc19();
    virtual void DummyVFunc20();
    virtual void DummyVFunc21();
    virtual void DummyVFunc22();
    virtual void DummyVFunc23();
    virtual void DummyVFunc24();
    virtual void DummyVFunc25();
    virtual void DummyVFunc26();
    virtual void DummyVFunc27();
    virtual void DummyVFunc28();
    virtual void DummyVFunc29();
    virtual void DummyVFunc30();
    virtual void DummyVFunc31();
    virtual void DummyVFunc32();
    virtual void DummyVFunc33();
    virtual void DummyVFunc34();
    virtual void DummyVFunc35();
    virtual void DummyVFunc36();
    virtual void DummyVFunc37();
    virtual void DummyVFunc38();
    virtual void DummyVFunc39();
    virtual void DummyVFunc40();
    virtual void DummyVFunc41();
    virtual void DummyVFunc42();
    virtual void DummyVFunc43();
    virtual void DummyVFunc44();
    virtual void DummyVFunc45();
    virtual void DummyVFunc46();
    virtual void SyncTransformFromNode();

    CAuroraModelNode* m_pSourceNode;
    Vector3 m_vPosition;
    Quaternion m_qOrientation;
    float m_fScale;
    unsigned char m_bFlags;
    unsigned char m_pad29[3];
    uint32_t m_nField2C;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;
};

class CAuroraModelNode {
public:
    CAuroraRenderNodeD3D9* CreateRenderNode();
};

CAuroraRenderNodeD3D9* CAuroraModelNode::CreateRenderNode() {
    CAuroraRenderNodeD3D9* pNode = new CAuroraRenderNodeD3D9(this);
    pNode->SyncTransformFromNode();
    return pNode;
}
