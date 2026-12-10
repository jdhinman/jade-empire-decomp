// Function: je_render_00628260
// Address:  0x00628260 (259 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:43:41.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628260
/*
 * Notes:
 * CModelNodeLoader::DispatchNode dispatches an Aurora binary/ASCII model node header to its type-specific loader method in the D3D9 renderer subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`CModelNodeLoader*`, passed in `ecx` and forwarded unchanged across tail calls): model node loader/serializer instance.
 * - `pNode` (`SModelNodeHeader*`, `[esp+0x4]`): node header whose first 32-bit field (`+0x00`, `uint32_t m_nNodeType`) holds the Aurora model node bitmask identifier.
 * - `pArg2`, `pArg3` (`void*`, `[esp+0x8]`, `[esp+0xc]`): context/stream arguments forwarded verbatim to the specialized node handler (`ret 0xc`).
 * 
 * Algorithm and dispatch table:
 * Reads `nType = pNode->m_nNodeType` and walks an 18-entry `if / else if` chain comparing `nType` against global node-type flag constants in `.rdata` (`0x706258..0x70629c`):
 * - `0x221` (emitter) -> `LoadEmitterNode` (`0x627e50`)
 * - `0x1`, `0x9`, `0x11`, `0x401`, `0x1001`, `0x2001`, `0x6001`, `0xa001`, `0x22001` (base/dummy/reference/patch/sound/anim/aabb/saber/collision nodes) -> shared `LoadBaseNode` (`0x628490`)
 * - `0x5` (camera) -> `LoadCameraNode` (`0x627890`)
 * - `0x3` (light) -> `LoadLightNode` (`0x627ed0`)
 * - `0x61` (skin mesh) -> `LoadSkinMeshNode` (`0x6279a0`)
 * - `0x821` (dangly mesh) -> `LoadDanglyMeshNode` (`0x627970`)
 * - `0x21` (trimesh) -> `LoadTriMeshNode` (`0x628510`)
 * - `0x20001` (cloth mesh) -> `LoadClothMeshNode` (`0x627860`)
 * - `0x4021` (water mesh) -> `LoadWaterMeshNode` (`0x628010`)
 * - `0x40001` (fur mesh) -> `LoadFurMeshNode` (`0x6278d0`)
 * Unrecognized node types silently return without action.
 * 
 * Compiler codegen notes:
 * Declaring the 18 node type bitmasks as non-const external `uint32_t` globals reproduces the exact `cmp edx, DWORD PTR ds:<addr>` sequence. MSVC 7.1 `/O2` tail-call optimizes every handler call into `mov DWORD PTR [esp+0x4], eax; jmp <rel>` and tail-merges all nine `LoadBaseNode` branches into a single jump target (`je` to L8), matching all 59 instructions on the first compile.
 */

#include "je_common.h"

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

struct CModelNodeLoader {
    void LoadEmitterNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadBaseNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadCameraNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadLightNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadSkinMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadDanglyMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadTriMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadClothMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadWaterMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
    void LoadFurMeshNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);

    void DispatchNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3);
};

void CModelNodeLoader::DispatchNode(SModelNodeHeader* pNode, void* pArg2, void* pArg3) {
    uint32_t nType = pNode->m_nNodeType;
    if (nType == g_nNodeTypeEmitter) {
        LoadEmitterNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeDummy) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeReference) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCamera) {
        LoadCameraNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeLight) {
        LoadLightNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypePatch) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSkinMesh) {
        LoadSkinMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSound) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeDanglyMesh) {
        LoadDanglyMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeTriMesh) {
        LoadTriMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeAnimMesh) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeAabb) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeSaber) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCollisionSphere) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeCollisionCapsule) {
        LoadBaseNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeClothMesh) {
        LoadClothMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeWaterMesh) {
        LoadWaterMeshNode(pNode, pArg2, pArg3);
    } else if (nType == g_nNodeTypeFurMesh) {
        LoadFurMeshNode(pNode, pArg2, pArg3);
    }
}
