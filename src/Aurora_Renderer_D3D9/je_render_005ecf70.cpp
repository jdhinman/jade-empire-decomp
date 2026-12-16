// Function: je_render_005ecf70
// Address:  0x005ecf70 (2382 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:47:34.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ecf70
/*
 * Notes:
 * Scene::RenderShadows (VA 0x005ecf70, 2382 bytes, 676 instructions, Aurora_Renderer_D3D9 / D3D9 shadow volume pass) orchestrates the real-time stencil shadow volume rendering pass for the active scene. ABI: C++ __thiscall member function on Scene (`this` in ECX, 0 stack arguments, plain `ret`, local frame `sub esp, 0x84` with C++ SEH frame `fs:0x0` protecting two `List<void*>` temporaries). Key struct layouts: `Scene` holds `m_pShadowConfig` at +0x28c (`m_pPrimaryLight` at +0x14) and `m_fShadowMaxDist` at +0x480; `CAurShadowLight` holds `m_fDefaultRange` (+0x50), `m_fShadowRange` (+0x58), and world position `Vector m_vPos` (+0x98, z at +0xa0); `CAurCamera` (`g_pActiveCamera`) holds `Vector m_vPos` (+0x7c) and `Quaternion m_qOrient` (+0x88, layout w/x/y/z); `CLtiDx9Context` holds `IDirect3DDevice9* m_pDevice` at +0x5e8; `Scene` vtable slots +0x14c (`CollectShadowCasters`) and +0x158 (`RenderShadowOverlay`). Behavior: evaluates soft-shadow eligibility (`g_bSoftShadowsEnabled && CheckSoftShadowSupport()`), exits early if stencil bit depth is 0, computes stencil clear value `(1 << (nStencilBits - 1)) - 1`, disables texture stages/lighting/color writes via inlined `Dx9_State.h:111` mapped state checks (`g_aDx9StateMap[]` vs sentinel `0x7fffffff`), clears stencil, and when `pLight` is non-null and within `m_fShadowMaxDist`, collects shadow casters into `listCasters`, transforms light delta `(pLight->m_vPos - pCam->m_vPos)` into camera-local space via `QuatConjugate(&qTmp, &pCam->m_qOrient)` (with identity fast-path `q.w == +/-1.0f` compiled to integer `0x3f800000`/`0xbf800000` compares), uploads vertex shader constants `c13` (extrusion range) and `c14` (camera-space light pos), enables two-sided stencil, draws each caster's shadow volume, and renders the screen-space shadow overlay using normalized viewport bounds before restoring render states and clearing stencil. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: using `const volatile float` loads on `pqConj->x/y/z` in `wx/wy/wz` preserves descending offset operand order (`fld [eax+4/8/c]; fmul [eax]`) against VC7.1 SymCmp canonicalization, and a `volatile` read on `yy` in `(yy + zz)` resolves the stack-slot packer tie between `yy` (`[esp+0x20]`) and `zz` (`[esp+0x18]`), achieving a 100.00% byte-identical match.
 */

struct D3DVIEWPORT9 {
    unsigned long X;
    unsigned long Y;
    unsigned long Width;
    unsigned long Height;
    float MinZ;
    float MaxZ;
};

struct Vector {
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

struct IDirect3DTexture9;

struct IDirect3DDevice9 {
    virtual void __stdcall Pad00() = 0; virtual void __stdcall Pad01() = 0; virtual void __stdcall Pad02() = 0; virtual void __stdcall Pad03() = 0;
    virtual void __stdcall Pad04() = 0; virtual void __stdcall Pad05() = 0; virtual void __stdcall Pad06() = 0; virtual void __stdcall Pad07() = 0;
    virtual void __stdcall Pad08() = 0; virtual void __stdcall Pad09() = 0; virtual void __stdcall Pad0A() = 0; virtual void __stdcall Pad0B() = 0;
    virtual void __stdcall Pad0C() = 0; virtual void __stdcall Pad0D() = 0; virtual void __stdcall Pad0E() = 0; virtual void __stdcall Pad0F() = 0;
    virtual void __stdcall Pad10() = 0; virtual void __stdcall Pad11() = 0; virtual void __stdcall Pad12() = 0; virtual void __stdcall Pad13() = 0;
    virtual void __stdcall Pad14() = 0; virtual void __stdcall Pad15() = 0; virtual void __stdcall Pad16() = 0; virtual void __stdcall Pad17() = 0;
    virtual void __stdcall Pad18() = 0; virtual void __stdcall Pad19() = 0; virtual void __stdcall Pad1A() = 0; virtual void __stdcall Pad1B() = 0;
    virtual void __stdcall Pad1C() = 0; virtual void __stdcall Pad1D() = 0; virtual void __stdcall Pad1E() = 0; virtual void __stdcall Pad1F() = 0;
    virtual void __stdcall Pad20() = 0; virtual void __stdcall Pad21() = 0; virtual void __stdcall Pad22() = 0; virtual void __stdcall Pad23() = 0;
    virtual void __stdcall Pad24() = 0; virtual void __stdcall Pad25() = 0; virtual void __stdcall Pad26() = 0; virtual void __stdcall Pad27() = 0;
    virtual void __stdcall Pad28() = 0; virtual void __stdcall Pad29() = 0; virtual void __stdcall Pad2A() = 0;
    virtual long __stdcall Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil) = 0; // +0xac
    virtual void __stdcall Pad2C() = 0; virtual void __stdcall Pad2D() = 0; virtual void __stdcall Pad2E() = 0; virtual void __stdcall Pad2F() = 0;
    virtual long __stdcall GetViewport(D3DVIEWPORT9* pViewport) = 0; // +0xc0
    virtual void __stdcall Pad31() = 0; virtual void __stdcall Pad32() = 0; virtual void __stdcall Pad33() = 0; virtual void __stdcall Pad34() = 0;
    virtual void __stdcall Pad35() = 0; virtual void __stdcall Pad36() = 0; virtual void __stdcall Pad37() = 0; virtual void __stdcall Pad38() = 0;
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0; // +0xe4
    virtual void __stdcall Pad3A() = 0; virtual void __stdcall Pad3B() = 0; virtual void __stdcall Pad3C() = 0; virtual void __stdcall Pad3D() = 0;
    virtual void __stdcall Pad3E() = 0; virtual void __stdcall Pad3F() = 0; virtual void __stdcall Pad40() = 0;
    virtual long __stdcall SetTexture(unsigned long Stage, IDirect3DTexture9* pTexture) = 0; // +0x104
};

struct CLtiDx9Context {
    int m_pad000[0x17a];
    IDirect3DDevice9* m_pDevice; // +0x5e8
};

struct CAurShadowLight {
    int m_pad00[0x14];
    float m_fDefaultRange; // +0x50
    int m_pad54;
    float m_fShadowRange;  // +0x58
    int m_pad5c[0x0f];
    Vector m_vPos;         // +0x98 (+0xa0 is z / dist)
};

struct CAurShadowConfig {
    int m_pad00[5];
    CAurShadowLight* m_pPrimaryLight; // +0x14
};

struct CAurCamera {
    int m_pad00[0x1f];
    Vector m_vPos;       // +0x7c
    Quaternion m_qOrient;// +0x88
};

template <class T>
class List {
public:
    T* m_pData;
    int m_nNum;
    int m_nAlloc;

    List() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~List() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class Scene {
public:
    int m_pad000[0xa2];
    CAurShadowConfig* m_pShadowConfig; // +0x28c
    int m_pad290[0x7c];
    float m_fShadowMaxDist;            // +0x480

    virtual void VPad00() = 0; virtual void VPad01() = 0; virtual void VPad02() = 0; virtual void VPad03() = 0;
    virtual void VPad04() = 0; virtual void VPad05() = 0; virtual void VPad06() = 0; virtual void VPad07() = 0;
    virtual void VPad08() = 0; virtual void VPad09() = 0; virtual void VPad0A() = 0; virtual void VPad0B() = 0;
    virtual void VPad0C() = 0; virtual void VPad0D() = 0; virtual void VPad0E() = 0; virtual void VPad0F() = 0;
    virtual void VPad10() = 0; virtual void VPad11() = 0; virtual void VPad12() = 0; virtual void VPad13() = 0;
    virtual void VPad14() = 0; virtual void VPad15() = 0; virtual void VPad16() = 0; virtual void VPad17() = 0;
    virtual void VPad18() = 0; virtual void VPad19() = 0; virtual void VPad1A() = 0; virtual void VPad1B() = 0;
    virtual void VPad1C() = 0; virtual void VPad1D() = 0; virtual void VPad1E() = 0; virtual void VPad1F() = 0;
    virtual void VPad20() = 0; virtual void VPad21() = 0; virtual void VPad22() = 0; virtual void VPad23() = 0;
    virtual void VPad24() = 0; virtual void VPad25() = 0; virtual void VPad26() = 0; virtual void VPad27() = 0;
    virtual void VPad28() = 0; virtual void VPad29() = 0; virtual void VPad2A() = 0; virtual void VPad2B() = 0;
    virtual void VPad2C() = 0; virtual void VPad2D() = 0; virtual void VPad2E() = 0; virtual void VPad2F() = 0;
    virtual void VPad30() = 0; virtual void VPad31() = 0; virtual void VPad32() = 0; virtual void VPad33() = 0;
    virtual void VPad34() = 0; virtual void VPad35() = 0; virtual void VPad36() = 0; virtual void VPad37() = 0;
    virtual void VPad38() = 0; virtual void VPad39() = 0; virtual void VPad3A() = 0; virtual void VPad3B() = 0;
    virtual void VPad3C() = 0; virtual void VPad3D() = 0; virtual void VPad3E() = 0; virtual void VPad3F() = 0;
    virtual void VPad40() = 0; virtual void VPad41() = 0; virtual void VPad42() = 0; virtual void VPad43() = 0;
    virtual void VPad44() = 0; virtual void VPad45() = 0; virtual void VPad46() = 0; virtual void VPad47() = 0;
    virtual void VPad48() = 0; virtual void VPad49() = 0; virtual void VPad4A() = 0; virtual void VPad4B() = 0;
    virtual void VPad4C() = 0; virtual void VPad4D() = 0; virtual void VPad4E() = 0; virtual void VPad4F() = 0;
    virtual void VPad50() = 0; virtual void VPad51() = 0; virtual void VPad52() = 0;
    virtual void CollectShadowCasters(CAurShadowLight* pLight, List<void*>* pList1, List<void*>* pList2) = 0; // +0x14c
    virtual void VPad54() = 0; virtual void VPad55() = 0;
    virtual void RenderShadowOverlay(CAurShadowLight* pLight, float fMinX, float fMinY, float fMaxX, float fMaxY, int nStencilBits) = 0; // +0x158

    void RenderShadows();
};

extern int g_bSoftShadowsEnabled;
extern unsigned char g_bSoftShadows;
extern IDirect3DDevice9* g_pD3DDevice;
extern CLtiDx9Context* g_pLtiContext;
extern unsigned long g_aDx9StateMap[64];
extern unsigned long g_aRenderStateCache[256];
extern unsigned long g_nActiveTexStage;
extern unsigned long g_nStencilClearVal;
extern unsigned long g_nClearColor;
extern float g_fShadowExtrude;
extern CAurCamera* g_pActiveCamera;
extern unsigned char g_bTwoSidedFlag;
extern int g_nScreenWidth;
extern int g_nScreenHeight;

bool CheckSoftShadowSupport();
int GetStencilBits();
void SetTextureStageEnabled(unsigned long nStage, int bEnabled);
void CheckHR(long hr, const char* pszFile, int nLine);
void DisableTexUnit(int nUnit);
void EnableTexUnit(int nUnit);
void Lti_SetBlendFunc(int nSrc, int nDst);
void SetVertexShaderMode(int nMode, int a1, int a2, int a3, int a4, int a5);
void SetStencilMask(unsigned long nMask);
void SetVertexShaderConstant(int nReg, float x, float y, float z, float w);
Vector* VecSub(Vector* pOut, const Vector* a, const Vector* b);
Quaternion* QuatConjugate(Quaternion* pOut, const Quaternion* q);
void RenderShadowVolume(void* pMesh, CAurShadowLight* pLight);
void Lti_SetCullMode(int nState, int nVal);
void Lti_SetStencilFunc(int nFunc, int nRef, unsigned long nMask);
void Lti_SetStencilOp(int nFail, int nZFail, int nPass);

#define DX_CHECK(call, file, line) do { long _hr = (call); CheckHR(_hr, file, line); } while (0)

static __forceinline void Dx9_SetRenderStateRaw(unsigned long nState, unsigned long nValue) {
    DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nState, nValue), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

static __forceinline void Dx9_SetRenderStateMapped(int eState, unsigned long nValue) {
    unsigned long nState = g_aDx9StateMap[eState];
    if (nState != 0x7fffffff) {
        DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nState, nValue), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

void Scene::RenderShadows() {
    if (g_bSoftShadowsEnabled && CheckSoftShadowSupport()) {
        g_bSoftShadows = 1;
    } else {
        g_bSoftShadows = 0;
    }

    int nStencilBits = GetStencilBits();
    if (nStencilBits == 0) {
        return;
    }

    unsigned long nStencilClear = (1 << (nStencilBits - 1)) - 1;

    unsigned long nTexState = g_aDx9StateMap[4];
    if (nTexState == 0x7fffffff) {
        g_pD3DDevice->SetTexture(g_nActiveTexStage, 0);
        SetTextureStageEnabled(g_nActiveTexStage, 0);
    } else {
        DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nTexState, 0), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nTexState] = 0;
    }

    Dx9_SetRenderStateMapped(1, 0);
    Dx9_SetRenderStateMapped(5, 0);
    Dx9_SetRenderStateMapped(10, 1);
    Dx9_SetRenderStateRaw(0x0e, 0);

    DisableTexUnit(1);
    DisableTexUnit(0);
    Lti_SetBlendFunc(0, 1);
    g_nStencilClearVal = nStencilClear;

    CAurShadowLight* pLight = m_pShadowConfig->m_pPrimaryLight;
    if (pLight != 0 && m_fShadowMaxDist + 1.75f < pLight->m_vPos.z) {
        List<void*> listCasters;
        List<void*> listOther;
        CollectShadowCasters(pLight, &listCasters, &listOther);

        if (listCasters.m_nNum != 0) {
            Dx9_SetRenderStateMapped(11, 1);
            Dx9_SetRenderStateRaw(0xa8, 0);

            D3DVIEWPORT9 viewport;
            g_pD3DDevice->GetViewport(&viewport);
            SetVertexShaderMode(2, 1, 0, 0, 0, 0);
            SetStencilMask(0xffffffff);
            DX_CHECK(g_pD3DDevice->Clear(0, 0, 4, g_nClearColor, 1.0f, g_nStencilClearVal), "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x59);

            float fExtrude = (pLight->m_fShadowRange > 0.0f) ? pLight->m_fShadowRange : pLight->m_fDefaultRange;
            g_fShadowExtrude = fExtrude;
            SetVertexShaderConstant(0x0d, 1.0f, 0.0f, 0.0f, fExtrude);

            CAurCamera* pCam = g_pActiveCamera;
            Vector vTmp;
            Quaternion qTmp;
            Vector* pvDiff = VecSub(&vTmp, &pLight->m_vPos, &pCam->m_vPos);
            Quaternion* pqConj = QuatConjugate(&qTmp, &pCam->m_qOrient);
            Vector vRot;
            if (pqConj->w == 1.0f || pqConj->w == -1.0f) {
                vRot = *pvDiff;
            } else {
                float xx = pqConj->x * pqConj->x;
                float yy = pqConj->y * pqConj->y;
                float zz = pqConj->z * pqConj->z;
                float xy = pqConj->y * pqConj->x;
                float xz = pqConj->z * pqConj->x;
                float wx = (*(const volatile float*)&pqConj->x) * pqConj->w;
                float yz = pqConj->z * pqConj->y;
                float wy = (*(const volatile float*)&pqConj->y) * pqConj->w;
                float wz = (*(const volatile float*)&pqConj->z) * pqConj->w;

                vRot = Vector(
                    (((xy - wz) * pvDiff->y + (wy + xz) * pvDiff->z - ((*(volatile float*)&yy) + zz) * pvDiff->x) * 2.0f) + pvDiff->x,
                    (((yz - wx) * pvDiff->z - (zz + xx) * pvDiff->y + (wz + xy) * pvDiff->x) * 2.0f) + pvDiff->y,
                    (((yz + wx) * pvDiff->y - (yy + xx) * pvDiff->z + (xz - wy) * pvDiff->x) * 2.0f) + pvDiff->z
                );
            }
            SetVertexShaderConstant(0x0e, vRot.x, vRot.y, vRot.z, 1.0f);

            unsigned long nTwoSidedState = g_aDx9StateMap[9];
            if (nTwoSidedState == 0x7fffffff) {
                g_bTwoSidedFlag = 1;
            } else {
                DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nTwoSidedState, 1), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
                g_aRenderStateCache[nTwoSidedState] = 1;
            }

            for (int i = 0; i < listCasters.m_nNum; i++) {
                RenderShadowVolume(listCasters.m_pData[i], pLight);
            }

            SetVertexShaderMode(2, 0, 0, 0, 0, 0);
            Dx9_SetRenderStateMapped(10, 1);

            unsigned long nCullState = g_aDx9StateMap[3];
            if (nCullState == 0x7fffffff) {
                Lti_SetCullMode(0x16, 2);
            } else {
                DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nCullState, 1), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
                g_aRenderStateCache[nCullState] = 1;
            }

            unsigned long nTwoSidedOff = g_aDx9StateMap[9];
            if (nTwoSidedOff == 0x7fffffff) {
                g_bTwoSidedFlag = 0;
            } else {
                DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nTwoSidedOff, 0), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
                g_aRenderStateCache[nTwoSidedOff] = 0;
            }

            Lti_SetBlendFunc(0, 1);
            g_pD3DDevice->SetRenderState(0xc3, 0);
            Dx9_SetRenderStateRaw(0xa8, 0xf);
            Dx9_SetRenderStateRaw(0x3b, 0);

            float fInvHalfW = 1.0f / ((float)g_nScreenWidth * 0.5f);
            float fInvHalfH = 1.0f / ((float)g_nScreenHeight * 0.5f);
            RenderShadowOverlay(
                pLight,
                (float)viewport.X * fInvHalfW - 1.0f,
                (float)viewport.Y * fInvHalfH - 1.0f,
                (float)viewport.Width * fInvHalfW - 1.0f,
                (float)viewport.Height * fInvHalfH - 1.0f,
                nStencilBits
            );
        }
    }

    EnableTexUnit(1);
    EnableTexUnit(0);
    Dx9_SetRenderStateRaw(0x0e, 1);
    Dx9_SetRenderStateMapped(4, 1);
    Dx9_SetRenderStateMapped(1, 1);
    Dx9_SetRenderStateMapped(5, 1);
    Dx9_SetRenderStateMapped(10, 0);
    Dx9_SetRenderStateMapped(11, 1);

    g_nStencilClearVal = 0;
    DX_CHECK(g_pD3DDevice->Clear(0, 0, 4, g_nClearColor, 1.0f, 0), "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x59);
    Dx9_SetRenderStateRaw(0x3b, 0xff);
    Lti_SetStencilFunc(7, 0, 0x0f);
    Lti_SetStencilOp(1, 1, 1);
}
