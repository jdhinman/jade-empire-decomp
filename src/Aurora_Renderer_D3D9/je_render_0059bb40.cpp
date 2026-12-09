// Function: je_render_0059bb40
// Address:  0x0059bb40 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:25:49.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059bb40
/*
 * Notes:
 * CAurTexture::EnsureLoaded lazily loads and initializes an Aurora engine D3D9 texture resource, handling both procedural engine textures ("NormCubeMap" and "ShadowMap") and standard asset-backed textures. It checks the m_bLoaded flag at this+0xb6 and returns immediately if already loaded; otherwise it sets m_bLoaded = 1 and branches on m_bProcedural (+0xb8).
 * 
 * For procedural textures, it compares virtual GetName() (vtable slot 22, offset +0x58) against "NormCubeMap" (12-byte inline repz cmpsb via intrinsic strcmp). On match, it clears m_bUseMipmaps (+0xc1) and tail-calls CreateNormCubeMap(). Otherwise, it compares GetName() against "ShadowMap" (10 bytes) and clears m_bUseMipmaps (+0xc1) on match before returning.
 * 
 * For asset-backed textures, it calls LoadRawData(). If m_pPixelData (+0x38) is non-null, it invokes virtual UploadSurface(0, 0) (vtable slot 53, +0xd4) and checks whether m_fMetric (+0x14) still holds the sentinel value -1.0f (0xbf800000); if so, it sets m_fMetric to 1.0f when m_bCompressed (+0x54) is set, or calls cdecl ComputeTextureMetric(m_pPixelData, m_nWidth, m_nHeight, m_nFormat) (fields at +0x5c, +0x60, +0x64) otherwise. Finally, if uncompressed and m_pSubResource (+0x2c) is non-null, it calls virtual Release() (vtable slot 2, +0x8), then tail-calls virtual FinalizeLoad() (vtable slot 54, +0xd8). Under MSVC 7.1 (/O2), m_fMetric == -1.0f folds to an integer DWORD comparison against 0xbf800000 and both final calls become sibcall tail jumps.
 */

#include <string.h>

extern "C" float ComputeTextureMetric(void* pPixels, int nWidth, int nHeight, int nFormat);

class CTextureSubResource {
public:
    virtual void V0();
    virtual void V1();
    virtual void Release();
};

class CAurTexture {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual const char* GetName();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42();
    virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual void V51(); virtual void V52();
    virtual void UploadSurface(int nLevel, int nFlags);
    virtual void FinalizeLoad();

    unsigned char m_pad04[0x10];
    float m_fMetric;
    unsigned char m_pad18[0x14];
    CTextureSubResource* m_pSubResource;
    unsigned char m_pad30[0x8];
    void* m_pPixelData;
    unsigned char m_pad3C[0x18];
    unsigned char m_bCompressed;
    unsigned char m_pad55[0x7];
    int m_nWidth;
    int m_nHeight;
    int m_nFormat;
    unsigned char m_pad68[0x4e];
    unsigned char m_bLoaded;
    unsigned char m_padB7;
    unsigned char m_bProcedural;
    unsigned char m_padB9[0x8];
    unsigned char m_bUseMipmaps;

    void LoadRawData();
    void CreateNormCubeMap();
    void EnsureLoaded();
};

void CAurTexture::EnsureLoaded() {
    if (m_bLoaded) {
        return;
    }
    m_bLoaded = 1;
    if (m_bProcedural) {
        if (!strcmp(GetName(), "NormCubeMap")) {
            m_bUseMipmaps = 0;
            CreateNormCubeMap();
        } else if (!strcmp(GetName(), "ShadowMap")) {
            m_bUseMipmaps = 0;
        }
        return;
    }

    LoadRawData();
    if (m_pPixelData) {
        UploadSurface(0, 0);
        if (m_fMetric == -1.0f) {
            if (m_bCompressed) {
                m_fMetric = 1.0f;
            } else {
                m_fMetric = ComputeTextureMetric(m_pPixelData, m_nWidth, m_nHeight, m_nFormat);
            }
        }
    }
    if (!m_bCompressed && m_pSubResource) {
        m_pSubResource->Release();
    }
    FinalizeLoad();
}
