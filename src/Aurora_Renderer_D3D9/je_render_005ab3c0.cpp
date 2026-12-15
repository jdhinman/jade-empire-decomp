// Function: je_render_005ab3c0
// Address:  0x005ab3c0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:50:17.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab3c0
/*
 * Notes:
 * CAuroraMaterialBinding::GetMaterialName (Aurora_Renderer_D3D9.cpp) resolves and returns the material name string associated with a sub-mesh binding on an Aurora D3D9 scene node, falling back to an empty string literal when the binding or node type is invalid.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 0 stack args, returns `const char*` in `EAX`).
 * - `this+0x4` (`CAuroraSubMeshRef* m_pSubMeshRef`): binding entry containing `int16_t m_nMaterialIndex` at `+0x6` and `CAuroraSceneNode* m_pOwnerNode` at `+0x8`.
 * - `CAuroraSceneNode+0x4c`: 7-bit `m_nNodeType` bitfield (`& 0x7f`); type `2` identifies `CAuroraMeshNode`.
 * - `CAuroraMeshNode+0xc0` (`const char** m_ppMaterialNames`): array of material name pointers indexed by `m_nMaterialIndex`.
 * 
 * Algorithm and side effects:
 * 1. Checks that `m_pSubMeshRef`, `m_pSubMeshRef->m_pOwnerNode`, and `m_pOwnerNode->AsMeshNode()` are all non-null.
 * 2. If valid, sign-extends `m_nMaterialIndex` (`movsx`) and returns `m_ppMaterialNames[m_nMaterialIndex]`.
 * 3. Otherwise returns `""` (static empty string literal). Read-only with no state mutations.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2`) lowers `AsMeshNode()` (`(m_nNodeType == 2) ? this : 0`) branchlessly via `and dl, 0x7f; sub dl, 2; neg dl; sbb edx, edx; not edx` and emits it twice because `AsMeshNode()` is called both in the `if` condition (`test eax, edx`) and in the return expression (`and edx, eax`).
 */

#include "je_common.h"

class CAuroraMeshNode;

class CAuroraSceneNode {
public:
    unsigned char m_pad00[0x4c];
    unsigned char m_nNodeType : 7;
    unsigned char m_bFlag : 1;

    CAuroraMeshNode* AsMeshNode() {
        return (m_nNodeType == 2) ? (CAuroraMeshNode*)this : 0;
    }
};

class CAuroraMeshNode : public CAuroraSceneNode {
public:
    unsigned char m_pad4d[0x73];
    const char** m_ppMaterialNames;
};

class CAuroraSubMeshRef {
public:
    unsigned char m_pad00[0x6];
    int16_t m_nMaterialIndex;
    CAuroraSceneNode* m_pOwnerNode;
};

class CAuroraMaterialBinding {
public:
    unsigned char m_pad00[0x4];
    CAuroraSubMeshRef* m_pSubMeshRef;

    const char* GetMaterialName();
};

const char* CAuroraMaterialBinding::GetMaterialName() {
    if (m_pSubMeshRef && m_pSubMeshRef->m_pOwnerNode && m_pSubMeshRef->m_pOwnerNode->AsMeshNode()) {
        return m_pSubMeshRef->m_pOwnerNode->AsMeshNode()->m_ppMaterialNames[m_pSubMeshRef->m_nMaterialIndex];
    }
    return "";
}
