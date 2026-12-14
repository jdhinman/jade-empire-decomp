// Function: je_render_005dd8d0
// Address:  0x005dd8d0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:09:55.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd8d0
/*
 * Notes:
 * ApplyScenePositionToNode (0x005dd8d0, 50 bytes, Aurora_Renderer_D3D9.cpp) is a C-linkage-style `__cdecl` helper function in the Aurora renderer that copies a 3D position vector from a scene object and applies it to a render node via virtual dispatch.
 * 
 * Parameters & Struct Layout:
 * - `pSceneObj` ([esp+0x4]): Pointer to a `CAuroraSceneObject` instance containing a 12-byte `Vector3` (`m_vTargetPosition`) at byte offset `+0x14c`.
 * - `pNode` ([esp+0x8]): Pointer to a polymorphic `CAuroraRenderNode` object whose virtual method table defines `SetPosition(Vector3 vPos, int bImmediate)` at slot 73 (vtable offset `+0x124`).
 * 
 * Algorithm & Side Effects:
 * Loads the vtable pointer from `pNode`, pushes the boolean/integer flag `1` (`bImmediate = true`), allocates 12 bytes on the stack (`sub esp, 0xc`), copies the three 32-bit floats from `pSceneObj + 0x14c` onto the stack by value, and invokes `pNode->SetPosition(vPos, 1)` via `call DWORD PTR [eax+0x124]`. Called from `0x005dd9c0`.
 * 
 * Edge Cases & Codegen:
 * Assumes both `pSceneObj` and `pNode` are valid non-null pointers. Under MSVC 7.1 `/O2`, passing a 12-byte POD `Vector3` by value into a `__thiscall` virtual method emits the exact unrolled three-dword copy through `edi` and `edx` into `esi` (`esp`), matching all 19 instructions and 50 bytes with zero stack delta.
 */

#include "je_common.h"

class CAuroraSceneObject {
public:
    uint8_t m_pad00[0x14c];
    Vector3 m_vTargetPosition;
};

class CAuroraRenderNode {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69(); virtual void VFunc70(); virtual void VFunc71();
    virtual void VFunc72();
    virtual void SetPosition(Vector3 vPos, int bImmediate);
};

void ApplyScenePositionToNode(const CAuroraSceneObject* pSceneObj, CAuroraRenderNode* pNode) {
    pNode->SetPosition(pSceneObj->m_vTargetPosition, 1);
}
