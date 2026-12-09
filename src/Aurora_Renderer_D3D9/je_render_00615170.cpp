// Function: je_render_00615170
// Address:  0x00615170 (980 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:29:19.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615170
/*
 * Notes:
 * CAurPartCollector::CollectParts recursively traverses an Aurora model part hierarchy in Aurora_Renderer_D3D9.cpp, bucketing renderable nodes into typed dynamic arrays.
 * 
 * Parameters and struct layout:
 * - this (ECX): CAurPartCollector holding three 12-byte CAurArray<T> containers ({ T* m_pData, int m_nNum, int m_nAlloc }): m_aLights (+0x28), m_aMeshes (+0x34), and m_aEmitters (+0x40).
 * - pPart (stack +0x04, ret 0x4): CAurPart with virtual casts AsLightPart() (+0x4C), AsMeshPart() (+0x5C), and AsEmitterPart() (+0x68), plus child array m_pChildren (+0x2C) and count m_nNumChildren (+0x30).
 * 
 * Algorithm and edge cases:
 * Queries AsMeshPart, AsLightPart, and AsEmitterPart in order, then appends the first non-null result with priority mesh > light > emitter. CAurArray<T>::Add grows capacity via Reserve(m_nAlloc ? m_nAlloc * 2 : 8) when full before storing the pointer. Non-renderable dummy nodes returning null from all three casts are skipped; leaves with m_nNumChildren <= 0 stop recursion. Children are visited depth-first from 0 to m_nNumChildren - 1.
 * 
 * Codegen notes:
 * Compiled with #pragma inline_recursion(on) and #pragma inline_depth(6), unrolling 5 recursion levels into a 0x30-byte frame before recursing at depth 6. Depth-0 mesh/light Add calls inline their growth check, while emitter and depths 1..5 emit out-of-line calls; distinct pointer types prevent cross-jump merging prior to linker /OPT:ICF folding.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(6)

struct CAurLight;
struct CAurMesh;
struct CAurEmitter;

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
    virtual CAurLight* AsLightPart() = 0;     // +0x4C
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual CAurMesh* AsMeshPart() = 0;       // +0x5C
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual CAurEmitter* AsEmitterPart() = 0; // +0x68

    uint8_t m_pad04[0x28];
    CAurPart** m_pChildren; // +0x2C
    int m_nNumChildren;     // +0x30
};

template <class T>
struct CAurArray {
    T* m_pData;   // +0x00
    int m_nNum;   // +0x04
    int m_nAlloc; // +0x08

    void Reserve(int nNewAlloc);

    void Add(const T& item) {
        if (m_nNum == m_nAlloc) {
            Reserve(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nNum++] = item;
    }
};

struct CAurPartCollector {
    uint8_t m_pad00[0x28];
    CAurArray<CAurLight*> m_aLights;     // +0x28
    CAurArray<CAurMesh*> m_aMeshes;      // +0x34
    CAurArray<CAurEmitter*> m_aEmitters; // +0x40

    void CollectParts(CAurPart* pPart);
};

void CAurPartCollector::CollectParts(CAurPart* pPart) {
    CAurMesh* pMesh = pPart->AsMeshPart();
    CAurLight* pLight = pPart->AsLightPart();
    CAurEmitter* pEmitter = pPart->AsEmitterPart();

    if (pMesh != 0) {
        m_aMeshes.Add(pMesh);
    } else if (pLight != 0) {
        m_aLights.Add(pLight);
    } else if (pEmitter != 0) {
        m_aEmitters.Add(pEmitter);
    }

    for (int i = 0; i < pPart->m_nNumChildren; i++) {
        CollectParts(pPart->m_pChildren[i]);
    }
}
