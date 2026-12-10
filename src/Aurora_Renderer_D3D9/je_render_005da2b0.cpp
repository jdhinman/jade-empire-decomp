// Function: je_render_005da2b0
// Address:  0x005da2b0 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:51:02.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da2b0
/*
 * Notes:
 * BeginOverlayProjectionPass (Aurora_Renderer_D3D9.cpp, 0x005da2b0, 350 bytes) configures the Direct3D 9 render states and projection/view/world matrix stacks for a 2D normalized [0,1]x[0,1] screen-space overlay rendering pass.
 * 
 * Key globals and interfaces:
 * - g_pDx9Context: Global renderer wrapper whose m_pDevice (+0x5E8) is an IDirect3DDevice9* with __stdcall SetRenderState at vtable slot 57 (+0xE4).
 * - g_aRenderStateCache: Array of cached D3D9 render state values indexed by state ID.
 * - g_nRenderStateLighting, g_nRenderStateZEnable, g_nRenderStateAlphaBlend: Platform render-state enum mappings (0x7FFFFFFF sentinel indicates unsupported/no-op state).
 * - g_nCurrentMatrixMode: Active matrix stack selector (0 = projection, 1 = view, 2 = world).
 * 
 * Algorithm and side effects:
 * 1. Disables lighting (value 0) and depth buffering (value 0) via ApplyRenderState, which guards against 0x7FFFFFFF, invokes IDirect3DDevice9::SetRenderState, validates the HRESULT with CheckDx9Error(hr, "..\commoninclude\Lti\Dx9_State.h", 0x6F), and updates g_aRenderStateCache[nState].
 * 2. Switches g_nCurrentMatrixMode to 0, pushes the transform stack, loads the identity matrix, installs an orthographic projection SetOrthoProjection(0.0, 1.0, 0.0, 1.0, -1.0, 1.0), and commits matrix mode 0.
 * 3. Resets matrix modes 1 and 2 to identity and commits each via CommitMatrixMode(1) and CommitMatrixMode(2).
 * 4. Enables alpha blending (value 1) via ApplyRenderState and configures blend factors via SetBlendModePair(0, 1).
 * 
 * Compiler codegen notes:
 * Inlining ApplyRenderState reproduces all three identical 0x7FFFFFFF guard blocks, IDirect3DDevice9::SetRenderState vtable calls (+0xE4), Dx9_State.h line 0x6F error checks, and cache updates. Passing six double literals to SetOrthoProjection emits the exact 0x30-byte sub esp stack setup and combined add esp, 0x3c cleanup across the subsequent CommitMatrixMode calls.
 */

class IDirect3DDevice9 {
public:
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
    virtual int __stdcall SetRenderState(int nState, uint32_t nValue); // +0xE4 (slot 57)
};

class CDx9Context {
public:
    uint32_t m_pad00[0x5E8 / 4];
    IDirect3DDevice9* m_pDevice; // +0x5E8
};

extern CDx9Context* g_pDx9Context;
extern uint32_t g_aRenderStateCache[256];
extern int g_aRenderStateMap[32];
extern int g_nCurrentMatrixMode;

extern "C" {
void CheckDx9Error(int nResult, const char* szFile, int nLine);
void PushTransformStack();
void LoadIdentityMatrix();
void SetOrthoProjection(double dLeft, double dRight, double dBottom, double dTop, double dNear, double dFar);
void CommitMatrixMode(int nMode);
void SetBlendModePair(int nSrc, int nDst);
}

static inline void ApplyRenderState(int eState, uint32_t nValue)
{
    int nDxState = g_aRenderStateMap[eState];
    if (nDxState != 0x7FFFFFFF) {
        int nHr = g_pDx9Context->m_pDevice->SetRenderState(nDxState, nValue);
        CheckDx9Error(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F);
        g_aRenderStateCache[nDxState] = nValue;
    }
}

void BeginOverlayProjectionPass()
{
    ApplyRenderState(5, 0);
    ApplyRenderState(11, 0);

    g_nCurrentMatrixMode = 0;
    PushTransformStack();
    LoadIdentityMatrix();
    SetOrthoProjection(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    CommitMatrixMode(0);

    g_nCurrentMatrixMode = 1;
    LoadIdentityMatrix();
    CommitMatrixMode(1);

    g_nCurrentMatrixMode = 2;
    LoadIdentityMatrix();
    CommitMatrixMode(2);

    ApplyRenderState(0, 1);
    SetBlendModePair(0, 1);
}
