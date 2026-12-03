// Function: je_render_005a0a30
// Address:  0x005a0a30 (573 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:04:27.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0a30
/*
 * Notes:
 * Purpose: sub_005a0a30 (Aurora_Renderer_D3D9.cpp) determines whether a D3D9 render mesh should be treated as alpha-blended/transparent, optionally formatting a diagnostic explanation into a caller-provided buffer via je_render_005d5030 (a cdecl snprintf-style formatter).
 * 
 * Struct Layouts & Offsets:
 * - RenderMesh: vtable slot +0x54 (GetRenderState) returns RenderState*; offset +0x38 holds an enabled/renderable dword flag checked right after fetching the state.
 * - RenderState: offset +0x04 points to OwnerNode*; offset +0x6c holds float m_fAlpha (object-level opacity); offset +0x70 points to MaterialData*.
 * - OwnerNode: offset +0x00 holds a 32-bit flags field (mask 0x21 required to allow fallback material lookup); offset +0xf4 holds fallback MaterialData*.
 * - MaterialData: offset +0x00 is int m_nType (shader/material type switched across 1..17); offset +0x04 is int m_nSubType (checked against 1 in the first switch arm); offsets +0x3c, +0x40, and +0x44 hold TextureResource* pointers for texture slots 0, 1, and 2; offsets +0x54 and +0x58 hold two uint32_t resource/blend parameters passed to je_res_005f4ea0.
 * - TextureResource: vtable slot +0x5c returns float diffuse alpha (used by tex0 in the first arm and default arm); vtable slot +0x60 returns float secondary/channel alpha (used by tex1 and tex2).
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - Despite calling virtual methods with this in ECX, sub_005a0a30 itself is a 3-argument __cdecl function (RenderMesh*, char*, int) returning bool in AL.
 * - Keeping the initial !pMesh->m_nEnabled check as an early return while nesting the remaining checks inside if (pState) causes VC7.1 to shrink-wrap push edi right after the early return at instruction 13.
 * - Initializing bool bCheckMaterial = false and assigning !je_res_005f4ea0(...) inside if (pMat) reproduces MSVC 2003's exact test al,al / sete al / test al,al / je sequence without folding.
 * - Floating-point < 1.0f checks lower to x87 fld / fcomp 1.0f / fnstsw ax / test ah,5 / jp, which also safely rejects NaN values as non-transparent. Passing the float to varargs promotes it to double via sub esp,8 / fstp QWORD PTR [esp].
 * - Switching on m_nType across 1..17 with 4 distinct handlers yields VC7.1's compact byte-indexed jump table (add eax,-1; cmp eax,0x10; ja default; movzx edx,BYTE PTR; jmp DWORD PTR).
 * 
 * Edge Cases: Passing NULL for pOutReason skips diagnostic formatting while preserving the boolean return value; if pState->m_pMaterial is NULL, fallback resolution only occurs when both bit 0 and bit 5 (0x21) of OwnerNode::m_nFlags are set.
 */

#include "je_common.h"

struct TextureResource {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58();
    virtual float GetDiffuseAlpha();
    virtual float GetSecondaryAlpha();
};

extern "C" int je_render_005d5030(char* buf, int size, const char* fmt, ...);
extern "C" bool je_res_005f4ea0(uint32_t src, uint32_t dst);

struct MaterialData {
    int m_nType;
    int m_nSubType;
    uint8_t pad_08[0x34];
    TextureResource* m_pTex0;
    TextureResource* m_pTex1;
    TextureResource* m_pTex2;
    uint8_t pad_48[0x0c];
    uint32_t m_nBlendSrc;
    uint32_t m_nBlendDst;
};

struct OwnerNode {
    uint32_t m_nFlags;
    uint8_t pad_04[0xf0];
    MaterialData* m_pFallbackMaterial;
};

struct RenderState {
    uint8_t pad_00[0x04];
    OwnerNode* m_pOwner;
    uint8_t pad_08[0x64];
    float m_fAlpha;
    MaterialData* m_pMaterial;
};

struct RenderMesh {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50();
    virtual RenderState* GetRenderState();
    uint8_t pad_04[0x34];
    int m_nEnabled;
};

bool sub_005a0a30(RenderMesh* pMesh, char* pOutReason, int nReasonSize) {
    RenderState* pState = pMesh->GetRenderState();
    if (!pMesh->m_nEnabled) {
        return false;
    }
    if (pState) {
        if (pState->m_fAlpha < 1.0f) {
            if (pOutReason) {
                je_render_005d5030(pOutReason, nReasonSize, "alpha=%f", pState->m_fAlpha);
            }
            return true;
        }
        MaterialData* pMat = pState->m_pMaterial;
        if (!pMat) {
            OwnerNode* pOwner = pState->m_pOwner;
            if ((pOwner->m_nFlags & 0x21) == 0x21) {
                pMat = pOwner->m_pFallbackMaterial;
            }
        }
        bool bCheckMaterial = false;
        if (pMat) {
            bCheckMaterial = !je_res_005f4ea0(pMat->m_nBlendSrc, pMat->m_nBlendDst);
        }
        if (bCheckMaterial) {
            switch (pMat->m_nType) {
            case 1:
            case 2:
            case 3:
                if (pMat->m_nSubType == 1 && pMat->m_pTex0 && pMat->m_pTex0->GetDiffuseAlpha() < 1.0f) {
                    if (pOutReason) {
                        je_render_005d5030(pOutReason, nReasonSize, "t=%d a=%f", pMat->m_nType, pMat->m_pTex0->GetDiffuseAlpha());
                    }
                    return true;
                }
                break;
            case 4:
            case 5:
            case 6:
                if (pMat->m_pTex1 && pMat->m_pTex1->GetSecondaryAlpha() < 1.0f) {
                    if (pOutReason) {
                        je_render_005d5030(pOutReason, nReasonSize, "t=%d b=%f", pMat->m_nType, pMat->m_pTex1->GetSecondaryAlpha());
                    }
                    return true;
                }
                break;
            case 7:
            case 8:
            case 9:
            case 17:
                if (pMat->m_pTex2 && pMat->m_pTex2->GetSecondaryAlpha() < 1.0f) {
                    if (pOutReason) {
                        je_render_005d5030(pOutReason, nReasonSize, "t=%d c=%f", pMat->m_nType, pMat->m_pTex2->GetSecondaryAlpha());
                    }
                    return true;
                }
                break;
            default:
                if (pMat->m_pTex0 && pMat->m_pTex0->GetDiffuseAlpha() < 1.0f) {
                    if (pOutReason) {
                        je_render_005d5030(pOutReason, nReasonSize, "t=%d d=%f", pMat->m_nType, pMat->m_pTex0->GetDiffuseAlpha());
                    }
                    return true;
                }
                break;
            }
        }
    }
    return false;
}
