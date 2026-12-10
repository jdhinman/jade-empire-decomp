// Function: je_render_005f4d30
// Address:  0x005f4d30 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:32.392Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4d30
/*
 * Notes:
 * CAurMaterialTextures::LoadAllTextures resolves up to six texture channel names stored on a material node into CAurTexture pointers, falling back to the reference-counted default texture for the first four channels and configuring blend/environment flags when the sixth channel is present.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurMaterialTextures*`, in `ecx`/`ebx`): holds six `CAurTexture*` slots (`m_pTex0..m_pTex5`) at `+0x3c..+0x50` and six corresponding 32-byte null-terminated name buffers (`m_szTexName0..m_szTexName5`) at `+0x60`, `+0x80`, `+0xa0`, `+0xc0`, `+0xe0`, and `+0x100`.
 * - `CAurTexture`: exposes virtual `SetBlendFlag(int)` at vtable `+0x08` and `SetEnvFlag(int)` at vtable `+0x14`.
 * 
 * Algorithm & Side Effects:
 * For slots 0..3, calls `LoadTextureOrDefault`: if the name pointer is non-null, non-empty, and not `"NULL"`, loads it via `AurLoadTexture(szName)`; otherwise fetches `AurGetDefaultTexture()` and increments its reference count via `AurAddTextureRef`. For slot 4 (`+0xe0`), loads `m_pTex4` only if non-empty and not `"NULL"`. For slot 5 (`+0x100`), if non-empty and not `"NULL"`, loads `m_pTex5`, calls `m_pTex5->SetEnvFlag(1)`, and calls `m_pTex0->SetBlendFlag(1)`.
 * 
 * Codegen Notes:
 * Using `__forceinline LoadTextureOrDefault` preserves the `test eax, eax` check on slots 0..3, and passing `strcmp("NULL", szName)` puts `"NULL"` in `esi` and `szName` in `edi` for `repe cmpsb`, matching all 126 instructions at 100%.
 */

#include <string.h>

class CAurTexture {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void SetBlendFlag(int nFlag);
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void SetEnvFlag(int nFlag);
};

extern "C" {
    CAurTexture* AurLoadTexture(const char* szName);
    CAurTexture* AurGetDefaultTexture();
    void AurAddTextureRef(CAurTexture* pTex);
}

static __forceinline CAurTexture* LoadTextureOrDefault(const char* szName) {
    CAurTexture* pTex;
    if (szName != 0 && szName[0] != '\0' && strcmp("NULL", szName) != 0) {
        pTex = AurLoadTexture(szName);
    } else {
        pTex = AurGetDefaultTexture();
        AurAddTextureRef(pTex);
    }
    return pTex;
}

class CAurMaterialTextures {
public:
    int m_nPad0[15];
    CAurTexture* m_pTex0;
    CAurTexture* m_pTex1;
    CAurTexture* m_pTex2;
    CAurTexture* m_pTex3;
    CAurTexture* m_pTex4;
    CAurTexture* m_pTex5;
    int m_nPad54[3];
    char m_szTexName0[32];
    char m_szTexName1[32];
    char m_szTexName2[32];
    char m_szTexName3[32];
    char m_szTexName4[32];
    char m_szTexName5[32];

    void LoadAllTextures();
};

void CAurMaterialTextures::LoadAllTextures() {
    m_pTex0 = LoadTextureOrDefault(m_szTexName0);
    m_pTex1 = LoadTextureOrDefault(m_szTexName1);
    m_pTex2 = LoadTextureOrDefault(m_szTexName2);
    m_pTex3 = LoadTextureOrDefault(m_szTexName3);

    if (m_szTexName4[0] != '\0' && strcmp("NULL", m_szTexName4) != 0) {
        m_pTex4 = AurLoadTexture(m_szTexName4);
    }

    if (m_szTexName5[0] != '\0' && strcmp("NULL", m_szTexName5) != 0) {
        m_pTex5 = AurLoadTexture(m_szTexName5);
        m_pTex5->SetEnvFlag(1);
        m_pTex0->SetBlendFlag(1);
    }
}
