// Function: je_render_00403c90
// Address:  0x00403c90 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:02.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403c90
/*
 * Notes:
 * Subsystem & Role:
 * Null-safe virtual accessor (`CArtPlaceableMesh::GetWalkMeshData`, referenced in vtables `0x006e1898`, `0x006e45f0`, and `0x006e8dc0`, associated with `artplaceablemesh.cpp` and `artplaceablemeshparser.cpp`) in `Aurora_Renderer_D3D9.cpp` that traverses a three-level model/node pointer chain to retrieve walk-mesh or placeable mesh data.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`), returning a pointer in `EAX` (or `NULL` if any link is missing):
 * - `this + 0x4c` (`m_pModel`): pointer to `SArtPlaceableModel`.
 * - `m_pModel + 0x48` (`m_pRootNode`): pointer to `SArtMeshNode`.
 * - `m_pRootNode + 0x04` (`m_pWalkMesh`): pointer to `SArtWalkMeshData`.
 * - `m_pWalkMesh + 0x128` (`m_pWalkData`): 4-byte field/pointer returned to the caller.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `[ecx+0x4c]` into `EAX`; if `NULL`, branches to `xor eax, eax; ret`.
 * 2. Loads `[eax+0x48]` into `EAX`; if `NULL`, branches to `xor eax, eax; ret`.
 * 3. Loads `[eax+0x4]` into `EAX`; if `NULL`, branches to `xor eax, eax; ret`.
 * 4. Loads `[eax+0x128]` into `EAX` and returns directly.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, chaining the three null checks with `&&` emits a frameless 13-instruction, 31-byte function reusing `EAX` for every dereference with zero stack delta.
 */

struct SArtWalkMeshData {
    unsigned char m_pad00[0x128];
    void* m_pWalkData;
};

struct SArtMeshNode {
    unsigned char m_pad00[0x4];
    SArtWalkMeshData* m_pWalkMesh;
};

struct SArtPlaceableModel {
    unsigned char m_pad00[0x48];
    SArtMeshNode* m_pRootNode;
};

class CArtPlaceableMesh {
public:
    unsigned char m_pad00[0x4c];
    SArtPlaceableModel* m_pModel;

    void* GetWalkMeshData();
};

void* CArtPlaceableMesh::GetWalkMeshData() {
    if (m_pModel && m_pModel->m_pRootNode && m_pModel->m_pRootNode->m_pWalkMesh) {
        return m_pModel->m_pRootNode->m_pWalkMesh->m_pWalkData;
    }
    return 0;
}
