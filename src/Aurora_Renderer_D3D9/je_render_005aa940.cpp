// Function: je_render_005aa940
// Address:  0x005aa940 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:15:41.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aa940
/*
 * Notes:
 * Aurora renderer model helper (`CAuroraModel::ReplaceNodeTexture`) that locates a named node in the model's hierarchy, retrieves its mesh interface, and binds a newly acquired texture resource onto it.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 8 bytes via `ret 0x8`):
 * - `szNodeName` (`[esp+0x4]`): target node identifier passed to the hierarchy lookup helper.
 * - `szTextureName` (`[esp+0x8]`): texture resource name passed to the global texture manager.
 * - Returns `bool` in `AL`: `true` if the mesh interface was found and updated, `false` if the node has no mesh interface.
 * 
 * Struct layout & algorithm:
 * - Loads `m_pRootNode` at `this+0x6c` and calls `__cdecl FindModelNodeByName(m_pRootNode, szNodeName)` (`0x005a2e70`).
 * - Calls virtual slot 21 (`[vtable+0x54]`, `GetMeshInterface`) on the returned `CAuroraNode*`. If `NULL`, returns `false`.
 * - Acquires a `CAuroraTexture*` from `g_pTextureManager` (`0x0079bb88`) via `AcquireTexture(szTextureName)` (`0x005d8690`).
 * - Calls virtual slot 10 (`[vtable+0x28]`, `SetTexture`) on the `CAuroraMesh*` and returns `true`.
 * 
 * Codegen note: assigning `AcquireTexture(szTextureName)` to a local `pTexture` before invoking `pMesh->SetTexture(pTexture)` prevents MSVC 7.1 from hoisting `[esi]` into a second callee-saved register (`edi`) across the texture lookup call.
 */

#include "je_common.h"

class CAuroraTexture;

class CAuroraMesh {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void SetTexture(CAuroraTexture* pTexture) = 0;
};

class CAuroraNode {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual CAuroraMesh* GetMeshInterface() = 0;
};

class CAuroraTextureManager {
public:
    CAuroraTexture* AcquireTexture(const char* szTextureName);
};

extern CAuroraTextureManager* g_pTextureManager;
extern "C" CAuroraNode* FindModelNodeByName(CAuroraNode* pRootNode, const char* szNodeName);

class CAuroraModel {
public:
    uint8_t m_pad00[0x6c];
    CAuroraNode* m_pRootNode;

    bool ReplaceNodeTexture(const char* szNodeName, const char* szTextureName);
};

bool CAuroraModel::ReplaceNodeTexture(const char* szNodeName, const char* szTextureName) {
    CAuroraMesh* pMesh = FindModelNodeByName(m_pRootNode, szNodeName)->GetMeshInterface();
    if (!pMesh) {
        return false;
    }
    CAuroraTexture* pTexture = g_pTextureManager->AcquireTexture(szTextureName);
    pMesh->SetTexture(pTexture);
    return true;
}
