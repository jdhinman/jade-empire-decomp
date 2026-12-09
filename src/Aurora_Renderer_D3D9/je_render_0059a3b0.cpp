// Function: je_render_0059a3b0
// Address:  0x0059a3b0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:14:18.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a3b0
/*
 * Notes:
 * DeleteDx9Textures (0x0059a3b0, 193 bytes) implements the Direct3D 9 texture-deletion path (the OpenGL-style glDeleteTextures wrapper in the Aurora DX9 renderer).
 * 
 * Parameters:
 * - unsigned int nCount ([esp+0x4]): Number of texture handles in pTextureIds.
 * - const unsigned int* pTextureIds ([esp+0x8]): Array of texture table indices to release.
 * 
 * Algorithm and side effects:
 * 1. Iterates i from 0 while i < nCount (unsigned loop guard).
 * 2. For each texture ID, loads pTexture = g_ppDx9Textures[pTextureIds[i]] (0x0076fabc) and clears the table entry to NULL.
 * 3. If pTexture is non-null, loops nStage from 0 to 3: queries g_pDx9Device->GetTexture(nStage, &pBound) (0x0076f4f8, vtable +0x100). If a texture is currently bound on that stage, checks whether pBound == pTexture; if so, calls IDirect3DDevice9::SetTexture(nStage, NULL) (vtable +0x104) and clears the stage cache g_apBoundStageTextures[nStage] (0x0076f600). Always releases the reference acquired by GetTexture via pBound->Release() (vtable +0x8).
 * 4. Releases pTexture->Release() after unbinding from all 4 stages.
 * 5. Checks g_ppDx9TextureMetadata[pTextureIds[i]] (0x0076fafc); if non-null, frees it with operator delete (0x006b2306) and nulls the slot.
 * 
 * Compiler notes:
 * Zero-initializes ebp as a reusable NULL register across all pointer comparisons and stores, using edi for the outer unsigned index, ebx for pTexture, and esi for the inner 4-stage loop. Matches all 71 instructions on the first compile.
 */

class IDirect3DBaseTexture9 {
public:
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class IDirect3DDevice9 {
public:
    virtual long __stdcall Method00();
    virtual long __stdcall Method01();
    virtual long __stdcall Method02();
    virtual long __stdcall Method03();
    virtual long __stdcall Method04();
    virtual long __stdcall Method05();
    virtual long __stdcall Method06();
    virtual long __stdcall Method07();
    virtual long __stdcall Method08();
    virtual long __stdcall Method09();
    virtual long __stdcall Method10();
    virtual long __stdcall Method11();
    virtual long __stdcall Method12();
    virtual long __stdcall Method13();
    virtual long __stdcall Method14();
    virtual long __stdcall Method15();
    virtual long __stdcall Method16();
    virtual long __stdcall Method17();
    virtual long __stdcall Method18();
    virtual long __stdcall Method19();
    virtual long __stdcall Method20();
    virtual long __stdcall Method21();
    virtual long __stdcall Method22();
    virtual long __stdcall Method23();
    virtual long __stdcall Method24();
    virtual long __stdcall Method25();
    virtual long __stdcall Method26();
    virtual long __stdcall Method27();
    virtual long __stdcall Method28();
    virtual long __stdcall Method29();
    virtual long __stdcall Method30();
    virtual long __stdcall Method31();
    virtual long __stdcall Method32();
    virtual long __stdcall Method33();
    virtual long __stdcall Method34();
    virtual long __stdcall Method35();
    virtual long __stdcall Method36();
    virtual long __stdcall Method37();
    virtual long __stdcall Method38();
    virtual long __stdcall Method39();
    virtual long __stdcall Method40();
    virtual long __stdcall Method41();
    virtual long __stdcall Method42();
    virtual long __stdcall Method43();
    virtual long __stdcall Method44();
    virtual long __stdcall Method45();
    virtual long __stdcall Method46();
    virtual long __stdcall Method47();
    virtual long __stdcall Method48();
    virtual long __stdcall Method49();
    virtual long __stdcall Method50();
    virtual long __stdcall Method51();
    virtual long __stdcall Method52();
    virtual long __stdcall Method53();
    virtual long __stdcall Method54();
    virtual long __stdcall Method55();
    virtual long __stdcall Method56();
    virtual long __stdcall Method57();
    virtual long __stdcall Method58();
    virtual long __stdcall Method59();
    virtual long __stdcall Method60();
    virtual long __stdcall Method61();
    virtual long __stdcall Method62();
    virtual long __stdcall Method63();
    virtual long __stdcall GetTexture(unsigned long nStage, IDirect3DBaseTexture9** ppTexture);
    virtual long __stdcall SetTexture(unsigned long nStage, IDirect3DBaseTexture9* pTexture);
};

extern IDirect3DBaseTexture9** g_ppDx9Textures;
extern void** g_ppDx9TextureMetadata;
extern IDirect3DDevice9* g_pDx9Device;
extern IDirect3DBaseTexture9* g_apBoundStageTextures[4];

void __cdecl DeleteDx9Textures(unsigned int nCount, const unsigned int* pTextureIds) {
    for (unsigned int i = 0; i < nCount; ++i) {
        IDirect3DBaseTexture9* pTexture = g_ppDx9Textures[pTextureIds[i]];
        g_ppDx9Textures[pTextureIds[i]] = 0;
        if (pTexture != 0) {
            for (int nStage = 0; nStage < 4; ++nStage) {
                IDirect3DBaseTexture9* pBound = 0;
                g_pDx9Device->GetTexture(nStage, &pBound);
                if (pBound != 0) {
                    if (pBound == pTexture) {
                        g_pDx9Device->SetTexture(nStage, 0);
                        g_apBoundStageTextures[nStage] = 0;
                    }
                    pBound->Release();
                }
            }
            pTexture->Release();
        }
        if (g_ppDx9TextureMetadata[pTextureIds[i]] != 0) {
            delete g_ppDx9TextureMetadata[pTextureIds[i]];
            g_ppDx9TextureMetadata[pTextureIds[i]] = 0;
        }
    }
}
