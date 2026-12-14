// Function: je_res_005f4ed0
// Address:  0x005f4ed0 (474 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:32:37.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f4ed0
/*
 * Notes:
 * Deep-copies an Aurora rendering material (CAurMaterial) from pSrc into this, resetting existing state first and acquiring/ref-counting all texture stages.
 * 
 * Class & Layout (CAurMaterial):
 * - +0x00 m_nFlags, +0x04 m_fSpecularPower, +0x08 m_fBumpScale, +0x0C m_nBlendMode, +0x10 m_fParam10, +0x14 m_fParam14, +0x18 m_fAlpha, +0x1C m_nShaderFlags.
 * - +0x20 m_bDoubleSided, +0x21 m_bFlag21 (1-byte flags).
 * - +0x24 m_vDiffuseColor (Vector, 12 bytes), +0x30 m_vAmbientColor (Vector, 12 bytes).
 * - +0x3C..+0x48 m_pTexture0..3 (four primary CAurTexture* stages), +0x4C m_pBumpMap, +0x50 m_pEnvMap.
 * - +0x54 m_nSortOrder, +0x58 m_nRenderHint.
 * 
 * Algorithm & Side Effects:
 * - Calls Clear() (0x005f4190) to release any existing textures/state on this.
 * - Copies all scalar parameters, byte flags, and diffuse/ambient color vectors from pSrc.
 * - For each of the 4 primary texture stages (+0x3C..+0x48), queries pSrc->m_pTextureN->GetName() (vtable+0x58). If the name is non-null, non-empty, and not equal to "NULL", loads it via LoadTextureByName (0x0059cd00); otherwise acquires the shared null texture via GetDefaultNullTexture (0x0059cb30) and increments its reference count via AddTextureReference (0x00599680).
 * - If pSrc->m_pBumpMap is non-null, loads a matching bump map by name.
 * - If pSrc->m_pEnvMap is non-null, loads the environment map by name, sets its env-map flag via vtable+0x14(1), and sets the corresponding flag on m_pTexture0 via tail-called vtable+0x08(1).
 * 
 * Compiler Codegen Notes:
 * - Passing "NULL" as the first argument to inline strcmp("NULL", szName) assigns esi="NULL" and edi=szName for repz cmpsb, and unifying the result into a single local CAurTexture* pTex keeps it in esi across both branches.
 */

#include <string.h>

struct Vector {
    float x;
    float y;
    float z;
};

struct CAurTexture {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void SetTextureFlag(int nFlag);   // +0x08
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void SetEnvMapFlag(int nFlag);    // +0x14
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual const char* GetName();            // +0x58
};

extern "C" {
    CAurTexture* LoadTextureByName(const char* szName);
    CAurTexture* GetDefaultNullTexture();
    void AddTextureReference(CAurTexture* pTex);
}

inline CAurTexture* AcquireTextureOrDefault(const char* szName) {
    CAurTexture* pTex;
    if (szName && szName[0] != '\0' && strcmp("NULL", szName) != 0) {
        pTex = LoadTextureByName(szName);
    } else {
        pTex = GetDefaultNullTexture();
        AddTextureReference(pTex);
    }
    return pTex;
}

class CAurMaterial {
public:
    int m_nFlags;              // +0x00
    float m_fSpecularPower;    // +0x04
    float m_fBumpScale;        // +0x08
    int m_nBlendMode;          // +0x0C
    float m_fParam10;          // +0x10
    float m_fParam14;          // +0x14
    float m_fAlpha;            // +0x18
    int m_nShaderFlags;        // +0x1C
    unsigned char m_bDoubleSided; // +0x20
    unsigned char m_bFlag21;   // +0x21
    unsigned char m_pad22[2];
    Vector m_vDiffuseColor;    // +0x24
    Vector m_vAmbientColor;    // +0x30
    CAurTexture* m_pTexture0;  // +0x3C
    CAurTexture* m_pTexture1;  // +0x40
    CAurTexture* m_pTexture2;  // +0x44
    CAurTexture* m_pTexture3;  // +0x48
    CAurTexture* m_pBumpMap;   // +0x4C
    CAurTexture* m_pEnvMap;    // +0x50
    int m_nSortOrder;          // +0x54
    int m_nRenderHint;         // +0x58

    void Clear();
    void CopyFrom(const CAurMaterial* pSrc);
};

void CAurMaterial::CopyFrom(const CAurMaterial* pSrc) {
    Clear();
    m_nFlags = pSrc->m_nFlags;
    m_nBlendMode = pSrc->m_nBlendMode;
    m_nShaderFlags = pSrc->m_nShaderFlags;
    m_bDoubleSided = pSrc->m_bDoubleSided;
    m_nSortOrder = pSrc->m_nSortOrder;
    m_nRenderHint = pSrc->m_nRenderHint;
    m_fAlpha = pSrc->m_fAlpha;
    m_fSpecularPower = pSrc->m_fSpecularPower;
    m_fBumpScale = pSrc->m_fBumpScale;
    m_vDiffuseColor = pSrc->m_vDiffuseColor;
    m_vAmbientColor = pSrc->m_vAmbientColor;
    m_fParam10 = pSrc->m_fParam10;
    m_fParam14 = pSrc->m_fParam14;
    m_bFlag21 = pSrc->m_bFlag21;

    m_pTexture0 = AcquireTextureOrDefault(pSrc->m_pTexture0->GetName());
    m_pTexture1 = AcquireTextureOrDefault(pSrc->m_pTexture1->GetName());
    m_pTexture2 = AcquireTextureOrDefault(pSrc->m_pTexture2->GetName());
    m_pTexture3 = AcquireTextureOrDefault(pSrc->m_pTexture3->GetName());

    if (pSrc->m_pBumpMap) {
        m_pBumpMap = LoadTextureByName(pSrc->m_pBumpMap->GetName());
    }
    if (pSrc->m_pEnvMap) {
        m_pEnvMap = LoadTextureByName(pSrc->m_pEnvMap->GetName());
        m_pEnvMap->SetEnvMapFlag(1);
        m_pTexture0->SetTextureFlag(1);
    }
}
