// Function: je_render_00628370
// Address:  0x00628370 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:07:32.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628370
/*
 * Notes:
 * CModelNodeProcessor::DispatchNode (0x00628370, 287 bytes, Aurora_Renderer_D3D9.cpp) is the model-node type dispatcher for the Aurora renderer's node processing pass, routing a model node header to its type-specific handler via tail calls.
 * 
 * Parameters & Key Globals:
 * - this (CModelNodeProcessor*, ecx): processor host forwarded unchanged in ecx to each tail-called member handler.
 * - pNode (SModelNodeHeader*, [esp+4] -> eax): node header whose +0x00 m_nNodeType (uint32_t -> edx) is compared sequentially against 18 global node-type bitmask constants at 0x00706258..0x0070629C.
 * - pArg2, pArg3 (void*, [esp+8], [esp+0xC]): forwarded context pointers cleaned with ret 0xC when no type matches.
 * 
 * Algorithm & Side Effects:
 * 1. Reads nType = pNode->m_nNodeType and compares it in exact source order against: Emitter (0x221), Dummy (0x1), Reference (0x9), Camera (0x5), Light (0x3), Patch (0x11), SkinMesh (0x61), Sound (0x401), DanglyMesh (0x821), TriMesh (0x21), AnimMesh (0x1001), Aabb (0x2001), Saber (0x6001), CollisionSphere (0xA001), CollisionCapsule (0x22001), ClothMesh (0x20001), WaterMesh (0x4021), and FurMesh (0x40001).
 * 2. Five mesh-derived node types (Emitter, SkinMesh, DanglyMesh, TriMesh, WaterMesh) share the single ProcessMeshNode handler (0x00628750), while Light calls ProcessLightNode (0x00627F90) and the remaining 12 node types invoke distinct per-type handlers folded by linker /OPT:ICF to 0x00627920.
 * 3. Unknown node types return cleanly via ret 0xC.
 * 
 * Codegen Details:
 * - Declaring distinct member methods for the 12 ICF-folded handlers prevents MSVC 7.1 from merging their branches at compile time, while sharing ProcessMeshNode across the 5 mesh types produces the exact je 0x0062837E tail-call merge and sibling jmp sequences.
 */

typedef unsigned int uint32_t;

extern uint32_t g_nNodeTypeEmitter;
extern uint32_t g_nNodeTypeDummy;
extern uint32_t g_nNodeTypeReference;
extern uint32_t g_nNodeTypeCamera;
extern uint32_t g_nNodeTypeLight;
extern uint32_t g_nNodeTypePatch;
extern uint32_t g_nNodeTypeSkinMesh;
extern uint32_t g_nNodeTypeSound;
extern uint32_t g_nNodeTypeDanglyMesh;
extern uint32_t g_nNodeTypeTriMesh;
extern uint32_t g_nNodeTypeAnimMesh;
extern uint32_t g_nNodeTypeAabb;
extern uint32_t g_nNodeTypeSaber;
extern uint32_t g_nNodeTypeCollisionSphere;
extern uint32_t g_nNodeTypeCollisionCapsule;
extern uint32_t g_nNodeTypeClothMesh;
extern uint32_t g_nNodeTypeWaterMesh;
extern uint32_t g_nNodeTypeFurMesh;

struct SModelNodeHeader {
    uint32_t m_nNodeType;
};

struct CModelNodeProcessor {
    void ProcessMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessDummyNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessReferenceNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessCameraNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessLightNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessPatchNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessSoundNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessAnimMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessAabbNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessSaberNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessCollisionSphereNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessCollisionCapsuleNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessClothMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void ProcessFurMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);

    void DispatchNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
};

void CModelNodeProcessor::DispatchNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3) {
    uint32_t nType = pNode->m_nNodeType;
    if (nType == g_nNodeTypeEmitter) {
        ProcessMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeDummy) {
        ProcessDummyNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeReference) {
        ProcessReferenceNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCamera) {
        ProcessCameraNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeLight) {
        ProcessLightNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypePatch) {
        ProcessPatchNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSkinMesh) {
        ProcessMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSound) {
        ProcessSoundNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeDanglyMesh) {
        ProcessMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeTriMesh) {
        ProcessMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeAnimMesh) {
        ProcessAnimMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeAabb) {
        ProcessAabbNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSaber) {
        ProcessSaberNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCollisionSphere) {
        ProcessCollisionSphereNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCollisionCapsule) {
        ProcessCollisionCapsuleNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeClothMesh) {
        ProcessClothMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeWaterMesh) {
        ProcessMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeFurMesh) {
        ProcessFurMeshNode(pNode, pArg2, pArg3);
    }
}
