// Function: je_render_005afc70
// Address:  0x005afc70 (949 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:53:57.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005afc70
/*
 * Notes:
 * AttachPartRenderObjects recursively traverses an Aurora model CAurPart hierarchy (pPart, arg2) and attaches freshly created render objects for every mesh-bearing part to the target scene/render context (pScene, arg1). Calling convention is __cdecl with two pointer arguments (pScene at +0x04, pPart at +0x08).
 * 
 * Struct layout & algorithm:
 * 1. Queries pPart->AsMeshPart() via vtable slot +0x60. If non-null (CMeshPart* pMesh):
 *    - Reads pMesh->m_nMeshType at offset +0x04 and invokes CreateRenderObject(m_nMeshType) (external __cdecl factory at 0x005AFB50).
 *    - Stores the returned CRenderObject* into pMesh->m_pRenderObj (+0x44).
 *    - If pRenderObj is non-null, evaluates pMesh->GetGeometry() (vtable +0x04, 0 args) and invokes pMesh->m_pRenderObj->AttachToScene(pScene, pGeom, 0, 3) (vtable +0x90, 4 stack args).
 * 2. Iterates i from 0 to pPart->m_nNumChildren (+0x30), recursing on each child pointer in pPart->m_pChildren[i] (+0x2C).
 * 
 * Edge cases & codegen: Parts returning NULL from AsMeshPart() still traverse their child arrays; failed CreateRenderObject() calls leave m_pRenderObj NULL and skip AttachToScene(). Compiled with #pragma inline_recursion(on) and #pragma inline_depth(8), unrolling 7 nested child loops into a 0x34-byte stack frame before emitting the direct recursive call at depth 8.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(8)

struct CRenderObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void AttachToScene(void* pScene, void* pGeometry, int nArg2, int nArg3) = 0; // +0x90
};

struct CMeshPart {
    virtual void VFunc00() = 0;
    virtual void* GetGeometry() = 0; // +0x04

    uint32_t m_nMeshType;       // +0x04
    uint8_t m_pad08[0x3C];
    CRenderObject* m_pRenderObj; // +0x44
};

struct CAurPart {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual CMeshPart* AsMeshPart() = 0; // +0x60

    uint8_t m_pad04[0x28];
    CAurPart** m_pChildren; // +0x2C
    int m_nNumChildren;     // +0x30
};

extern "C" CRenderObject* CreateRenderObject(uint32_t nMeshType);

void AttachPartRenderObjects(void* pScene, CAurPart* pPart) {
    CMeshPart* pMesh = pPart->AsMeshPart();
    if (pMesh != 0) {
        CRenderObject* pRenderObj = CreateRenderObject(pMesh->m_nMeshType);
        pMesh->m_pRenderObj = pRenderObj;
        if (pRenderObj != 0) {
            pMesh->m_pRenderObj->AttachToScene(pScene, pMesh->GetGeometry(), 0, 3);
        }
    }
    for (int i = 0; i < pPart->m_nNumChildren; i++) {
        AttachPartRenderObjects(pScene, pPart->m_pChildren[i]);
    }
}
