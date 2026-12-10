// Function: je_render_0059b240
// Address:  0x0059b240 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:36:14.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b240
/*
 * Notes:
 * CRenderCubeTexture::CreateCubeMapSurface (Aurora_Renderer_D3D9.cpp / Dx9_State.h, 0x0059B240) initializes a 64x384 cube-map texture descriptor, allocates its 4-byte texture handle slot if unallocated, generates a renderer texture ID, and populates the cube-map face while toggling Direct3D 9 render-state flags.
 * 
 * Parameters (__thiscall, 0 stack args):
 * - this (ECX): CRenderCubeTexture storing m_pTextureHandle (+0x34), m_nTextureId (+0x4C), m_nFaceWidth (+0x5C = 0x40), m_nTotalHeight (+0x60 = 0x180), m_nFormatType (+0x64 = 3), wrap modes m_nWrapS/T/R (+0x8C/+0x8E/+0x90), filter flags m_bFilterMin/Mag (+0xB0/+0xB1), m_nMipCount (+0xB2), and m_bInitialized (+0xB8).
 * 
 * Algorithm and side effects:
 * 1. Clears wrap modes (+0x8C..+0x90) to 0, sets format type 3, dimensions 64x384, filter/mip/initialized flags to 1.
 * 2. Allocates a 4-byte handle slot via operator new (0x006B27AA) if m_pTextureHandle is NULL, calls GenerateTextureIds(1, &m_nTextureId) (0x0059AD80), and writes *m_pTextureHandle = m_nTextureId.
 * 3. Enables D3D9 render state mapped by g_anD3DStateMap[1] (0x00708D04 = 0x8F) to 1 via IDirect3DDevice9::SetRenderState (vtable +0xE4), checks HRESULT at Dx9_State.h line 0x6F (0x00596E00), updates g_anDx9StateCache (0x0076CCB8), and sets g_bTextureGenActive (0x0076F88C) = 1.
 * 4. Binds target 0xC to m_nTextureId (0x005CE9F0) and initializes the 64-texel cube-map surface (0x005CBBC0).
 * 5. Resets render states g_anD3DStateMap[0] (0x00708D00) and g_anD3DStateMap[1] to 0 and clears g_bTextureGenActive.
 * 
 * Codegen notes:
 * Looking up `uint32_t nState = g_anD3DStateMap[nEnum]` inside inline SetDx9RenderState loads the mapped state directly into ESI before comparing against sentinel 0x7FFFFFFF, eliminating redundant register copies and matching all 93 instructions identically.
 */

struct ID3D9Device {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual int __stdcall SetRenderState(uint32_t nState, uint32_t nValue); // +0xE4 (slot 57)
};

struct SDx9RenderContext {
    uint32_t m_pad00[0x5E8 / 4];
    ID3D9Device* m_pDevice; // 0x5E8
};

extern SDx9RenderContext* g_pDx9Context;
extern uint32_t g_anDx9StateCache[256];
extern uint32_t g_anD3DStateMap[256];
extern uint32_t g_bTextureGenActive;

extern void* __cdecl AllocateTextureSlot(uint32_t nBytes);
extern void __cdecl GenerateTextureIds(int nCount, uint32_t* pOutId);
extern void __cdecl CheckDx9Result(int nHr, const char* szFile, int nLine);
extern void __cdecl BindTextureTarget(uint32_t nTarget, uint32_t nTextureId);
extern void __cdecl InitializeCubeMapFace(uint32_t nSize);

static inline void SetDx9RenderState(int nEnum, uint32_t nValue)
{
    uint32_t nState = g_anD3DStateMap[nEnum];
    if (nState != 0x7FFFFFFF) {
        int nHr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDx9Result(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F);
        g_anDx9StateCache[nState] = nValue;
    }
}

class CRenderCubeTexture {
public:
    uint32_t m_pad00[0x34 / 4];
    uint32_t* m_pTextureHandle; // 0x34
    uint32_t m_pad38[(0x4C - 0x38) / 4];
    uint32_t m_nTextureId;      // 0x4C
    uint32_t m_pad50[3];
    uint32_t m_nFaceWidth;      // 0x5C
    uint32_t m_nTotalHeight;    // 0x60
    uint32_t m_nFormatType;     // 0x64
    uint32_t m_pad68[(0x8C - 0x68) / 4];
    uint16_t m_nWrapS;          // 0x8C
    uint16_t m_nWrapT;          // 0x8E
    uint16_t m_nWrapR;          // 0x90
    uint16_t m_pad92;
    uint32_t m_pad94[(0xB0 - 0x94) / 4];
    uint8_t m_bFilterMin;       // 0xB0
    uint8_t m_bFilterMag;       // 0xB1
    uint16_t m_nMipCount;       // 0xB2
    uint32_t m_padB4;
    uint8_t m_bInitialized;     // 0xB8

    void CreateCubeMapSurface();
};

void CRenderCubeTexture::CreateCubeMapSurface()
{
    m_nWrapR = 0;
    m_nWrapS = 0;
    m_nWrapT = 0;
    m_bInitialized = 1;
    m_nFormatType = 3;
    m_bFilterMag = 1;
    m_nMipCount = 1;
    m_bFilterMin = 1;
    m_nFaceWidth = 0x40;
    m_nTotalHeight = 0x180;

    if (m_pTextureHandle == 0) {
        m_pTextureHandle = (uint32_t*)AllocateTextureSlot(4);
    }

    GenerateTextureIds(1, &m_nTextureId);
    *m_pTextureHandle = m_nTextureId;

    SetDx9RenderState(1, 1);
    g_bTextureGenActive = 1;

    BindTextureTarget(0xC, m_nTextureId);
    InitializeCubeMapFace(0x40);

    SetDx9RenderState(0, 0);
    SetDx9RenderState(1, 0);
    g_bTextureGenActive = 0;
}
