// Function: je_render_005ceb90
// Address:  0x005ceb90 (466 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:06:35.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ceb90
/*
 * Notes:
 * D3D9SetViewportAndDefaultState (466 B, __cdecl) configures the Direct3D 9 viewport, caches the viewport state, applies default render and texture-stage states via the Dx9_State.h wrapper layer, and updates the engine's scissor manager.
 * 
 * Parameters: nX, nY, nWidth, nHeight (uint32_t viewport rectangle coordinates and dimensions).
 * 
 * Algorithm & Globals:
 * - Lazily initializes a function-local static via InitRenderSubsystem() (0x63dbd0), guarded by MSVC 7.1's static-init bitmask (0x79baf4) with an SEH unwind record.
 * - Guards on g_pD3DDevice (0x76f4f8); returns immediately if null.
 * - Zeroes a 24-byte D3DVIEWPORT9 struct via memset, populates X/Y/Width/Height and MinZ=0.0f / MaxZ=1.0f, copies it to g_currentViewport (0x76f4d0..0x76f4e4), and calls IDirect3DDevice9::SetViewport(&vp) (vtable +0xbc).
 * - Sets four cached D3D9 states through g_pRenderDevice->m_pD3DDevice (+0x5e8), checking each HRESULT via CheckD3DResult (0x596e00) against "..\\commoninclude\\Lti\\Dx9_State.h": D3DRS_CULLMODE (0x16) = 2 (line 0x6f), D3DTSS_ALPHAOP (stage 0, type 4) = 4 (line 0x7d), D3DRS_LOCALVIEWER (0x91) = 0 (line 0x6f), and D3DRS_NORMALIZENORMALS (0x93) = 0 (line 0x6f), updating the state cache arrays (0x76cd10, 0x76d2c8, 0x76cefc, 0x76cf04).
 * - Disables scissor testing on g_scissorManager (0x76faf0) via SetScissorEnabled(0) (0x5ca320), clears m_nDirty (0x76faf4), and updates the scissor viewport via SetViewportRect(&vp) (0x5ceb30).
 * 
 * Codegen: Using memset(&vp, 0, sizeof(vp)) instead of {0} aggregate initialization prevents dead-store elimination of the initial zero write to vp.X ([esp+0x4]).
 */

#include <string.h>

struct D3DViewport9 {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};

class IDirect3DDevice9 {
public:
    virtual int32_t __stdcall V00();
    virtual int32_t __stdcall V04();
    virtual int32_t __stdcall V08();
    virtual int32_t __stdcall V0C();
    virtual int32_t __stdcall V10();
    virtual int32_t __stdcall V14();
    virtual int32_t __stdcall V18();
    virtual int32_t __stdcall V1C();
    virtual int32_t __stdcall V20();
    virtual int32_t __stdcall V24();
    virtual int32_t __stdcall V28();
    virtual int32_t __stdcall V2C();
    virtual int32_t __stdcall V30();
    virtual int32_t __stdcall V34();
    virtual int32_t __stdcall V38();
    virtual int32_t __stdcall V3C();
    virtual int32_t __stdcall V40();
    virtual int32_t __stdcall V44();
    virtual int32_t __stdcall V48();
    virtual int32_t __stdcall V4C();
    virtual int32_t __stdcall V50();
    virtual int32_t __stdcall V54();
    virtual int32_t __stdcall V58();
    virtual int32_t __stdcall V5C();
    virtual int32_t __stdcall V60();
    virtual int32_t __stdcall V64();
    virtual int32_t __stdcall V68();
    virtual int32_t __stdcall V6C();
    virtual int32_t __stdcall V70();
    virtual int32_t __stdcall V74();
    virtual int32_t __stdcall V78();
    virtual int32_t __stdcall V7C();
    virtual int32_t __stdcall V80();
    virtual int32_t __stdcall V84();
    virtual int32_t __stdcall V88();
    virtual int32_t __stdcall V8C();
    virtual int32_t __stdcall V90();
    virtual int32_t __stdcall V94();
    virtual int32_t __stdcall V98();
    virtual int32_t __stdcall V9C();
    virtual int32_t __stdcall VA0();
    virtual int32_t __stdcall VA4();
    virtual int32_t __stdcall VA8();
    virtual int32_t __stdcall VAC();
    virtual int32_t __stdcall VB0();
    virtual int32_t __stdcall VB4();
    virtual int32_t __stdcall VB8();
    virtual int32_t __stdcall SetViewport(const D3DViewport9* pViewport);
    virtual int32_t __stdcall VC0();
    virtual int32_t __stdcall VC4();
    virtual int32_t __stdcall VC8();
    virtual int32_t __stdcall VCC();
    virtual int32_t __stdcall VD0();
    virtual int32_t __stdcall VD4();
    virtual int32_t __stdcall VD8();
    virtual int32_t __stdcall VDC();
    virtual int32_t __stdcall VE0();
    virtual int32_t __stdcall SetRenderState(uint32_t State, uint32_t Value);
    virtual int32_t __stdcall VE8();
    virtual int32_t __stdcall VEC();
    virtual int32_t __stdcall VF0();
    virtual int32_t __stdcall VF4();
    virtual int32_t __stdcall VF8();
    virtual int32_t __stdcall VFC();
    virtual int32_t __stdcall V100();
    virtual int32_t __stdcall V104();
    virtual int32_t __stdcall V108();
    virtual int32_t __stdcall SetTextureStageState(uint32_t Stage, uint32_t Type, uint32_t Value);
};

class CRenderDeviceWrapper {
public:
    unsigned char m_pad000[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

class CScissorManager {
public:
    int32_t m_nEnabled;
    int32_t m_nDirty;

    void SetScissorEnabled(int32_t bEnabled);
    void SetViewportRect(const D3DViewport9* pViewport);
};

extern int32_t InitRenderSubsystem();
extern "C" void CheckD3DResult(int32_t hr, const char* szFile, int32_t nLine);

extern IDirect3DDevice9* g_pD3DDevice;
extern D3DViewport9 g_currentViewport;
extern CRenderDeviceWrapper* g_pRenderDevice;
extern uint32_t g_aRenderStateCache[256];
extern uint32_t g_aTextureStageStateCache[8][32];
extern CScissorManager g_scissorManager;

static inline void SetCachedRenderState(uint32_t nState, uint32_t nValue) {
    int32_t hr = g_pRenderDevice->m_pD3DDevice->SetRenderState(nState, nValue);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

static inline void SetCachedTextureStageState(uint32_t nStage, uint32_t nType, uint32_t nValue) {
    int32_t hr = g_pRenderDevice->m_pD3DDevice->SetTextureStageState(nStage, nType, nValue);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x7d);
    g_aTextureStageStateCache[nStage][nType] = nValue;
}

void D3D9SetViewportAndDefaultState(uint32_t nX, uint32_t nY, uint32_t nWidth, uint32_t nHeight) {
    static int32_t s_nInitFlag = InitRenderSubsystem();

    if (!g_pD3DDevice) {
        return;
    }

    D3DViewport9 vp;
    memset(&vp, 0, sizeof(vp));
    vp.X = nX;
    vp.Y = nY;
    vp.Width = nWidth;
    vp.Height = nHeight;
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;
    g_currentViewport = vp;
    g_pD3DDevice->SetViewport(&vp);

    SetCachedRenderState(0x16, 2);
    SetCachedTextureStageState(0, 4, 4);
    SetCachedRenderState(0x91, 0);
    SetCachedRenderState(0x93, 0);

    g_scissorManager.SetScissorEnabled(0);
    g_scissorManager.m_nDirty = 0;
    g_scissorManager.SetViewportRect(&vp);
}
