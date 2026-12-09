// Function: je_render_005b2be0
// Address:  0x005b2be0 (889 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:50:17.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2be0
/*
 * Notes:
 * CollectMatchingTextures (VA 0x005b2be0, 889 bytes, Aurora_Renderer_D3D9.cpp) recursively walks an Aurora model `CAurPart` hierarchy and collects every unique valid `CTexture*` whose name matches `pszTextureName` (case-insensitive) into an output texture list.
 * 
 * Parameters & Key Struct Layout:
 * - `pPart` (`CAurPart*`, stack +0x04): model hierarchy node with virtual `GetRenderNode()` (vtable +0x54), child pointer array `m_pChildren` (+0x2c), and child count `m_nNumChildren` (+0x30).
 * - `pOutList` (`CTextureList*`, stack +0x08): `CExoArrayList<CTexture*>` whose `Add` (`0x5b1bd0`, `AddUnique`) appends `CTexture* const&` if not already present.
 * - `pszTextureName` (`const char*`, stack +0x0c): target texture name compared with `_stricmp`.
 * - `CAurRenderNode`: holds `m_pMeshPart` (+0x04, `CAurMeshBase*` with `m_nTypeFlags` at +0x00; `AsTrimesh()` checks `(m_nTypeFlags & 0x21) == 0x21`) and override `m_pMaterial` (+0x70). `CAurTrimesh` holds fallback `m_pDefaultMaterial` (+0xf4); `CAurMaterial` holds `m_pTexture` (+0x3c, vtable +0x34 `IsInvalid()`, +0x58 `GetName()`).
 * 
 * Algorithm & Side Effects:
 * 1. Queries `pNode = pPart->GetRenderNode()`. If non-null, casts `pNode->m_pMeshPart->AsTrimesh()` and selects `pMat = pNode->m_pMaterial` if non-null, otherwise `pMesh->m_pDefaultMaterial`.
 * 2. If `pMat` is non-null, `!pMat->m_pTexture->IsInvalid()`, and `_stricmp(pMat->m_pTexture->GetName(), pszTextureName) == 0`, appends `pMat->m_pTexture` to `*pOutList`.
 * 3. Recursively calls `CollectMatchingTextures(pPart->m_pChildren[i], pOutList, pszTextureName)` for each child `i < pPart->m_nNumChildren`.
 * 
 * Compiler Codegen Notes:
 * Compiled in MSVC 7.1 `/O2` under `#pragma inline_recursion(on)` and `#pragma inline_depth(6)`. Writing `AsTrimesh()` with an `if`/`return` prevents early code sinking before the `if (pNode->m_pMaterial)` check while still if-converting to `and/sub/neg/sbb/not/and`, and the explicit `CAurMaterial* pMat = 0; if (...) ... else ...` form reproduces the exact 5-level unrolling, `0x1c` spill layout, and depth-4 register coloring across all 321 instructions.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(6)

extern "C" int _stricmp(const char* a, const char* b);

struct CTexture {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual bool IsInvalid() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual const char* GetName() = 0;
};

struct CAurMaterial {
    uint8_t m_pad00[0x3c];
    CTexture* m_pTexture;
};

struct CAurTrimesh {
    uint8_t m_pad00[0xf4];
    CAurMaterial* m_pDefaultMaterial;
};

struct CAurMeshBase {
    uint8_t m_nTypeFlags;

    inline CAurTrimesh* AsTrimesh() {
        if ((m_nTypeFlags & 0x21) == 0x21) {
            return (CAurTrimesh*)this;
        }
        return 0;
    }
};

struct CAurRenderNode {
    uint8_t m_pad00[0x4];
    CAurMeshBase* m_pMeshPart;
    uint8_t m_pad08[0x68];
    CAurMaterial* m_pMaterial;
};

struct CTextureList {
    void Add(CTexture* const& pTex);
};

class CAurPart {
public:
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual CAurRenderNode* GetRenderNode() = 0;

    uint8_t m_pad04[0x28];
    CAurPart** m_pChildren;
    int m_nNumChildren;
};

void CollectMatchingTextures(CAurPart* pPart, CTextureList* pOutList, const char* pszTextureName) {
    CAurRenderNode* pNode = pPart->GetRenderNode();
    if (pNode) {
        CAurTrimesh* pMesh = pNode->m_pMeshPart->AsTrimesh();
        CAurMaterial* pMat = 0;
        if (pNode->m_pMaterial) {
            pMat = pNode->m_pMaterial;
        } else {
            pMat = pMesh->m_pDefaultMaterial;
        }
        if (pMat) {
            if (!pMat->m_pTexture->IsInvalid() && _stricmp(pMat->m_pTexture->GetName(), pszTextureName) == 0) {
                pOutList->Add(pMat->m_pTexture);
            }
        }
    }
    for (int i = 0; i < pPart->m_nNumChildren; ++i) {
        CollectMatchingTextures(pPart->m_pChildren[i], pOutList, pszTextureName);
    }
}
