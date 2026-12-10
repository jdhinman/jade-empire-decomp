// Function: je_render_005c8d00
// Address:  0x005c8d00 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:05:07.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8d00
/*
 * Notes:
 * LoadPixelShaders (Aurora_Renderer_D3D9.cpp, 0x005c8d00, 290 bytes) loads all 56 precompiled Direct3D 9 pixel shader bytecode files from disk and creates their IDirect3DPixelShader9 handles on the global D3D9 device.
 * 
 * Globals & Types:
 * - g_pRenderCaps (CRenderCaps*): renderer capability descriptor with shader model version byte at +0x549 (m_nShaderModel).
 * - g_aPixelShaders[56] (SPixelShaderDesc, 12 bytes each at 0x0075D118): table of pixel shader descriptors containing m_szShader2Path (+0x00, PS 2.0 path), m_szShader1Path (+0x04, PS 1.x fallback path), and m_ppOutShader (+0x08, destination shader pointer).
 * - g_pD3DDevice (IDirect3DDevice9*): global D3D9 device whose COM vtable slot +0x1A8 (index 106) is CreatePixelShader.
 * 
 * Algorithm & Side Effects:
 * Determines whether to load Shader Model 2.0 bytecode by checking g_pRenderCaps->m_nShaderModel >= 2, overridden to false when INI option [Render] ForceShader1 is non-zero. Iterates through all 56 entries in g_aPixelShaders: opens the selected binary path with fopen(szPath, "rb"); logs "LoadPixelShaders(): CAN'T OPEN A FILE: <path>\n" via OutputDebugStringA on failure; otherwise measures file size via fseek/ftell/fseek, allocates a heap buffer with malloc, reads the entire file via fread, closes the stream, calls g_pD3DDevice->CreatePixelShader(pBuffer, desc.m_ppOutShader), logs "CreatePixelShader() fails: <path>\n" if HRESULT < 0, and frees the buffer. Always returns 1.
 * 
 * Compiler Codegen Notes:
 * Using an unsigned uint32_t loop counter makes MSVC 7.1 (/O2) emit byte-stride indexing (xor ebp, ebp; add ebp, 0x0C; cmp ebp, 0x2A0; jb) matching all 97 instructions with zero stack delta.
 */

#include "je_common.h"

struct SPixelShaderDesc {
    const char* m_szShader2Path;
    const char* m_szShader1Path;
    void** m_ppOutShader;
};

class CRenderCaps {
public:
    uint8_t m_pad00[0x549];
    uint8_t m_nShaderModel;
};

class IDirect3DDevice9 {
public:
    virtual int32_t __stdcall V00() = 0; virtual int32_t __stdcall V01() = 0; virtual int32_t __stdcall V02() = 0; virtual int32_t __stdcall V03() = 0;
    virtual int32_t __stdcall V04() = 0; virtual int32_t __stdcall V05() = 0; virtual int32_t __stdcall V06() = 0; virtual int32_t __stdcall V07() = 0;
    virtual int32_t __stdcall V08() = 0; virtual int32_t __stdcall V09() = 0; virtual int32_t __stdcall V0A() = 0; virtual int32_t __stdcall V0B() = 0;
    virtual int32_t __stdcall V0C() = 0; virtual int32_t __stdcall V0D() = 0; virtual int32_t __stdcall V0E() = 0; virtual int32_t __stdcall V0F() = 0;
    virtual int32_t __stdcall V10() = 0; virtual int32_t __stdcall V11() = 0; virtual int32_t __stdcall V12() = 0; virtual int32_t __stdcall V13() = 0;
    virtual int32_t __stdcall V14() = 0; virtual int32_t __stdcall V15() = 0; virtual int32_t __stdcall V16() = 0; virtual int32_t __stdcall V17() = 0;
    virtual int32_t __stdcall V18() = 0; virtual int32_t __stdcall V19() = 0; virtual int32_t __stdcall V1A() = 0; virtual int32_t __stdcall V1B() = 0;
    virtual int32_t __stdcall V1C() = 0; virtual int32_t __stdcall V1D() = 0; virtual int32_t __stdcall V1E() = 0; virtual int32_t __stdcall V1F() = 0;
    virtual int32_t __stdcall V20() = 0; virtual int32_t __stdcall V21() = 0; virtual int32_t __stdcall V22() = 0; virtual int32_t __stdcall V23() = 0;
    virtual int32_t __stdcall V24() = 0; virtual int32_t __stdcall V25() = 0; virtual int32_t __stdcall V26() = 0; virtual int32_t __stdcall V27() = 0;
    virtual int32_t __stdcall V28() = 0; virtual int32_t __stdcall V29() = 0; virtual int32_t __stdcall V2A() = 0; virtual int32_t __stdcall V2B() = 0;
    virtual int32_t __stdcall V2C() = 0; virtual int32_t __stdcall V2D() = 0; virtual int32_t __stdcall V2E() = 0; virtual int32_t __stdcall V2F() = 0;
    virtual int32_t __stdcall V30() = 0; virtual int32_t __stdcall V31() = 0; virtual int32_t __stdcall V32() = 0; virtual int32_t __stdcall V33() = 0;
    virtual int32_t __stdcall V34() = 0; virtual int32_t __stdcall V35() = 0; virtual int32_t __stdcall V36() = 0; virtual int32_t __stdcall V37() = 0;
    virtual int32_t __stdcall V38() = 0; virtual int32_t __stdcall V39() = 0; virtual int32_t __stdcall V3A() = 0; virtual int32_t __stdcall V3B() = 0;
    virtual int32_t __stdcall V3C() = 0; virtual int32_t __stdcall V3D() = 0; virtual int32_t __stdcall V3E() = 0; virtual int32_t __stdcall V3F() = 0;
    virtual int32_t __stdcall V40() = 0; virtual int32_t __stdcall V41() = 0; virtual int32_t __stdcall V42() = 0; virtual int32_t __stdcall V43() = 0;
    virtual int32_t __stdcall V44() = 0; virtual int32_t __stdcall V45() = 0; virtual int32_t __stdcall V46() = 0; virtual int32_t __stdcall V47() = 0;
    virtual int32_t __stdcall V48() = 0; virtual int32_t __stdcall V49() = 0; virtual int32_t __stdcall V4A() = 0; virtual int32_t __stdcall V4B() = 0;
    virtual int32_t __stdcall V4C() = 0; virtual int32_t __stdcall V4D() = 0; virtual int32_t __stdcall V4E() = 0; virtual int32_t __stdcall V4F() = 0;
    virtual int32_t __stdcall V50() = 0; virtual int32_t __stdcall V51() = 0; virtual int32_t __stdcall V52() = 0; virtual int32_t __stdcall V53() = 0;
    virtual int32_t __stdcall V54() = 0; virtual int32_t __stdcall V55() = 0; virtual int32_t __stdcall V56() = 0; virtual int32_t __stdcall V57() = 0;
    virtual int32_t __stdcall V58() = 0; virtual int32_t __stdcall V59() = 0; virtual int32_t __stdcall V5A() = 0; virtual int32_t __stdcall V5B() = 0;
    virtual int32_t __stdcall V5C() = 0; virtual int32_t __stdcall V5D() = 0; virtual int32_t __stdcall V5E() = 0; virtual int32_t __stdcall V5F() = 0;
    virtual int32_t __stdcall V60() = 0; virtual int32_t __stdcall V61() = 0; virtual int32_t __stdcall V62() = 0; virtual int32_t __stdcall V63() = 0;
    virtual int32_t __stdcall V64() = 0; virtual int32_t __stdcall V65() = 0;
    virtual int32_t __stdcall V66() = 0; virtual int32_t __stdcall V67() = 0;
    virtual int32_t __stdcall V68() = 0; virtual int32_t __stdcall V69() = 0;
    virtual int32_t __stdcall CreatePixelShader(const uint32_t* pFunction, void** ppShader) = 0;
};

struct SFileStream;

extern "C" {
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* szOutput);
    SFileStream* __cdecl fopen(const char* szFilename, const char* szMode);
    int32_t __cdecl fseek(SFileStream* pFile, int32_t nOffset, int32_t nOrigin);
    int32_t __cdecl ftell(SFileStream* pFile);
    void* __cdecl malloc(uint32_t nSize);
    uint32_t __cdecl fread(void* pBuffer, uint32_t nSize, uint32_t nCount, SFileStream* pFile);
    int32_t __cdecl fclose(SFileStream* pFile);
    void __cdecl free(void* pBlock);
}

extern int32_t __cdecl GetRenderConfigInt(const char* szSection, const char* szKey, int32_t nDefault, int32_t nMin, int32_t nMax);
extern CRenderCaps* g_pRenderCaps;
extern SPixelShaderDesc g_aPixelShaders[56];
extern IDirect3DDevice9* g_pD3DDevice;

int32_t __cdecl LoadPixelShaders() {
    bool bUseShader2 = g_pRenderCaps->m_nShaderModel >= 2;
    if (GetRenderConfigInt("Render", "ForceShader1", 0, 0, 1)) {
        bUseShader2 = false;
    }

    for (uint32_t i = 0; i < 56; ++i) {
        const char* szPath = bUseShader2 ? g_aPixelShaders[i].m_szShader2Path : g_aPixelShaders[i].m_szShader1Path;
        SFileStream* pFile = fopen(szPath, "rb");
        if (!pFile) {
            OutputDebugStringA("LoadPixelShaders(): CAN'T OPEN A FILE: ");
            OutputDebugStringA(szPath);
            OutputDebugStringA("\n");
        } else {
            fseek(pFile, 0, 2);
            int32_t nSize = ftell(pFile);
            fseek(pFile, 0, 0);
            uint32_t* pBuffer = (uint32_t*)malloc(nSize);
            fread(pBuffer, nSize, 1, pFile);
            fclose(pFile);
            if (g_pD3DDevice->CreatePixelShader(pBuffer, g_aPixelShaders[i].m_ppOutShader) < 0) {
                OutputDebugStringA("CreatePixelShader() fails: ");
                OutputDebugStringA(szPath);
                OutputDebugStringA("\n");
            }
            free(pBuffer);
        }
    }

    return 1;
}
