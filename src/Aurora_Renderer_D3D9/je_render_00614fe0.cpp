// Function: je_render_00614fe0
// Address:  0x00614fe0 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:44:19.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614fe0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp — CAurSceneLightManager / CAurSpatialGrid::InsertNode(CAurSceneNode* pNode) (VA 0x00614fe0, 225 bytes, 72 instructions). Companion to `RemoveLightFromSectors` (`0x006150d0`): registers a scene node's light/bound sub-object into every render sector/spatial cell whose 2D XY bounding box contains the object's AABB center.
 * 
 * Calling convention & ABI: __thiscall with `this` in ECX (saved in EBX), 1 stack argument `pNode` at `[esp+0x2c]` (cleaned via `ret 0x4`), 0x24-byte stack frame (`sub esp, 0x24`) using IA32 x87 FPU (`fld`/`fadd`/`fmul`/`fcomp`/`fnstsw ax`).
 * 
 * Struct layouts & callees: `this` holds `CSpatialCellArray* m_pCells` at `+0x0c` (`CAurSpatialCell** m_pElements` at `+0x00`, `int32_t m_nNumElements` at `+0x04`). `CAurSceneNode` exposes virtual `GetBoundObject()` at vtable `+0x70` (slot 28), returning `CAurBoundObject*` with `Vector m_vBoundsMin` at `+0x54` and `Vector m_vBoundsMax` at `+0x60`. Each `CAurSpatialCell` embeds a 12-byte `CExoArrayList<CAurBoundObject*>` (`CBoundObjectList m_aObjects`) at `+0x30` (appending via `CExoArrayList::Add` at `0x005ab1e0`), `Vector m_vBoundsMin` at `+0x4c`, and `Vector m_vBoundsMax` at `+0x58`.
 * 
 * Algorithm & invariants: Fetches `pBound = pNode->GetBoundObject()`, then loops `i = 0 .. m_pCells->m_nNumElements - 1`. For each cell, if `pBound != NULL`, computes `vCenter = (pBound->m_vBoundsMin + pBound->m_vBoundsMax) * 0.5f` and tests `vCenter.x in [cell.min.x, cell.max.x]` and `vCenter.y in [cell.min.y, cell.max.y]` (Z is computed in `vCenter` but not tested), appending `pBound` to `pCell->m_aObjects` on match.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Defining `CBoundObjectList::Add(CAurBoundObject* const&)` out-of-line in the same TU (mirroring `0x005ab1e0` in `Aurora_Renderer_D3D9.cpp`) and passing `pBound` directly (without an artificial alias local) enables VC7.1 to keep `pBound` live in `esi` across the loop while scheduling the dead-argument-slot spill `mov DWORD PTR [esp+0x34], esi` strictly between `cmp DWORD PTR [eax+0x4], edi` and `jle`, achieving a 72/72 (100%) instruction match.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector operator*(const Vector& v, float f) {
    Vector r;
    r.x = v.x * f;
    r.y = v.y * f;
    r.z = v.z * f;
    return r;
}

class CAurBoundObject {
public:
    uint8_t m_pad00[0x54];
    Vector m_vBoundsMin;
    Vector m_vBoundsMax;
};

class CAurSceneNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual CAurBoundObject* GetBoundObject();
};

class CBoundObjectList {
public:
    CAurBoundObject** m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    void Allocate(int32_t nCap);
    void Add(CAurBoundObject* const& pObj);
};

class CAurSpatialCell {
public:
    uint8_t m_pad00[0x30];
    CBoundObjectList m_aObjects;
    uint8_t m_pad3C[0x10];
    Vector m_vBoundsMin;
    Vector m_vBoundsMax;
};

struct CSpatialCellArray {
    CAurSpatialCell** m_pElements;
    int32_t m_nNumElements;
};

class CAurSpatialGrid {
public:
    uint8_t m_pad00[0x0C];
    CSpatialCellArray* m_pCells;

    void InsertNode(CAurSceneNode* pNode);
};

void CAurSpatialGrid::InsertNode(CAurSceneNode* pNode) {
    CAurBoundObject* pBound = pNode->GetBoundObject();
    for (int32_t i = 0; i < m_pCells->m_nNumElements; ++i) {
        CAurSpatialCell* pCell = m_pCells->m_pElements[i];
        if (pBound) {
            const Vector& vMax = pBound->m_vBoundsMax;
            Vector vCenter = (pBound->m_vBoundsMin + vMax) * 0.5f;
            if (vCenter.x >= pCell->m_vBoundsMin.x &&
                vCenter.y >= pCell->m_vBoundsMin.y &&
                vCenter.x <= pCell->m_vBoundsMax.x &&
                vCenter.y <= pCell->m_vBoundsMax.y) {
                pCell->m_aObjects.Add(pBound);
            }
        }
    }
}

void CBoundObjectList::Add(CAurBoundObject* const& pObj) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
    }
    m_pData[m_nCount] = pObj;
    m_nCount++;
}
