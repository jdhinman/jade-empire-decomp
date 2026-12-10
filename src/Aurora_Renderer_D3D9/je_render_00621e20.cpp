// Function: je_render_00621e20
// Address:  0x00621e20 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:31:43.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00621e20
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Model Node Polymorphic Mesh Dispatch (Aurora_Renderer_D3D9.cpp).
 * Role: CAuroraModelNode::HasNodeShadowGeometry() inspects the node's runtime type identifier and dispatches to the corresponding specialized mesh subtype's HasShadowGeometry() query.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAuroraModelNode*; offset +0x00 holds unsigned long m_nNodeType.
 * - Global node type constants: g_nNodeTypeTrimesh (0x21 at 0x70626c), g_nNodeTypeSkin (0x61 at 0x706270), g_nNodeTypeDangly (0x221 at 0x706274), g_nNodeTypeAabb (0x821 at 0x70627c), and g_nNodeTypeSaber (0x4021 at 0x706294).
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_nNodeType sequentially against each of the five mesh node type globals.
 * 2. For Trimesh (0x21), Skin (0x61), Dangly (0x221), and AABB (0x821), casts via the matching As*Mesh() accessor and tail-calls that subtype's HasShadowGeometry() method (with Trimesh and Dangly sharing 0x61e200, Skin using 0x61e380, and AABB using 0x61e400).
 * 3. For Saber/ribbon mesh (0x4021), casts via AsSaberMesh(), invokes 0x61e200, normalizes the boolean result via test al,al / setne al, and returns.
 * 4. For all non-mesh node types (dummy, light, emitter, reference), returns false.
 * 
 * Edge Cases & Modding Notes:
 * - Pure read-only query; safe on any CAuroraModelNode subtype.
 * - Adding a new custom mesh node type bitflag requires extending this dispatch chain so shadows/rendering queries recognize it.
 * - Compiler codegen: returning the 5th branch through `? true : false` reproduces the exact test al,al / setne al non-tail-call epilogue while keeping the first four branches as sibling tail-jumps.
 */

extern unsigned long g_nNodeTypeTrimesh;
extern unsigned long g_nNodeTypeSkin;
extern unsigned long g_nNodeTypeDangly;
extern unsigned long g_nNodeTypeAabb;
extern unsigned long g_nNodeTypeSaber;

class CAuroraMeshBase {
public:
    bool HasShadowGeometry();
};

class CAuroraSkinMesh {
public:
    bool HasShadowGeometry();
};

class CAuroraAabbMesh {
public:
    bool HasShadowGeometry();
};

class CAuroraModelNode {
public:
    unsigned long m_nNodeType;

    CAuroraMeshBase* AsTrimesh();
    CAuroraSkinMesh* AsSkinMesh();
    CAuroraMeshBase* AsDanglyMesh();
    CAuroraAabbMesh* AsAabbMesh();
    CAuroraMeshBase* AsSaberMesh();

    bool HasNodeShadowGeometry();
};

bool CAuroraModelNode::HasNodeShadowGeometry() {
    unsigned long nType = m_nNodeType;
    if (nType == g_nNodeTypeTrimesh) {
        return AsTrimesh()->HasShadowGeometry();
    }
    if (nType == g_nNodeTypeSkin) {
        return AsSkinMesh()->HasShadowGeometry();
    }
    if (nType == g_nNodeTypeDangly) {
        return AsDanglyMesh()->HasShadowGeometry();
    }
    if (nType == g_nNodeTypeAabb) {
        return AsAabbMesh()->HasShadowGeometry();
    }
    if (nType == g_nNodeTypeSaber) {
        return AsSaberMesh()->HasShadowGeometry() ? true : false;
    }
    return false;
}
