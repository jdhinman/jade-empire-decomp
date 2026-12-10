// Function: je_render_00597590
// Address:  0x00597590 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:37:03.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597590
/*
 * Notes:
 * Dx9SetSamplerState sets a Direct3D 9 sampler state on the active graphics device, logs any non-zero HRESULT error with DirectX error strings, and updates the renderer's shadow sampler-state cache.
 * 
 * Parameters: unsigned int nSampler (texture sampler stage index), unsigned int nType (D3DSAMPLERSTATETYPE enum index, 0..35), unsigned int nValue (state value to apply and cache).
 * 
 * Key globals and fields: g_pDx9Renderer (CDx9Renderer singleton holding IDirect3DDevice9* m_pD3DDevice at +0x5E8) and g_aSamplerStateCache (2D array of unsigned int with stride 36 DWORDs = 144 bytes per sampler stage).
 * 
 * Algorithm: Invokes m_pD3DDevice->SetSamplerState(nSampler, nType, nValue) through COM vtable slot +0x10C (__stdcall). If the returned HRESULT is non-zero, calls GetDxErrorString(hr) and GetDxErrorDescription(hr) and reports the failure via LogDxError("%s(%i): %s - %s\n", "../commoninclude\\Lti\\Dx9_State.h", 125, szErr, szDesc). Unconditionally records nValue in g_aSamplerStateCache[nSampler][nType].
 * 
 * Compiler codegen details: MSVC 7.1 computes nSampler * 36 + nType using lea eax,[edi+edi*8]; lea ecx,[ebp+eax*4] and spills the first error string into a dead parameter stack slot while evaluating the second __stdcall helper.
 */

class IDirect3DDevice9 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108();
    virtual long __stdcall SetSamplerState(unsigned int nSampler, unsigned int nType, unsigned int nValue);
};

class CDx9Renderer {
public:
    int m_nPad0[378];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9Renderer* g_pDx9Renderer;
extern unsigned int g_aSamplerStateCache[8][36];

extern "C" const char* __stdcall GetDxErrorString(long hr);
extern "C" const char* __stdcall GetDxErrorDescription(long hr);
extern "C" void LogDxError(const char* szFmt, ...);

void Dx9SetSamplerState(unsigned int nSampler, unsigned int nType, unsigned int nValue) {
    long hr = g_pDx9Renderer->m_pD3DDevice->SetSamplerState(nSampler, nType, nValue);
    if (hr != 0) {
        const char* szErr = GetDxErrorString(hr);
        const char* szDesc = GetDxErrorDescription(hr);
        LogDxError("%s(%i): %s - %s\n", "../commoninclude\\Lti\\Dx9_State.h", 125, szErr, szDesc);
    }
    g_aSamplerStateCache[nSampler][nType] = nValue;
}
