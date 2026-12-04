// Function: je_render_005f8960
// Address:  0x005f8960 (1534 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T23:16:25.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f8960
/*
 * Notes:
 * RenderEnvironmentMapped (`0x005f8960`, 1,534 bytes, `__cdecl`) executes the environment-mapped (reflection / specular cubemap or spheremap) pass for an Aurora D3D9 render mesh (`CAuroraRenderMesh* pMesh`, `bool bSpecularPass`), matching the debug trace string `"  RenderEnvironmentMapped()\n"` at `0x70bcd4`.
 * 
 * Key data structures and offsets recovered:
 * - `CAuroraRenderMesh`: `+0x04` geometry (`m_pMeshGeom`, default material at `+0xf4`), `+0x38` owning render object (`CAuroraRenderObject*`, alpha multiplier vtable `+0x240`, override environment texture at `+0x22c`), `+0x6c` mesh alpha (`float`), `+0x70` override material (`CAuroraMaterial*`).
 * - `CAuroraMaterial`: `+0x3c` shader info (`CAuroraShaderInfo*`, shader type query at vtable `+0xb0`; simple pass skips envmap unless shader type is `7` or `8`), `+0x50` default environment texture (`CAuroraTexture*`, `IsCubemap()` at vtable `+0x1c`, `ApplyEnvMapState()` at vtable `+0xdc`).
 * - `Dx9_State.h` OpenGL-to-D3D9 render-state bridge: translates logical capability indices through `g_aGlStateMap[]` (`0x708cd4` base; sentinel `0x7fffffff` skips unsupported states), calls `IDirect3DDevice9::SetRenderState` (vtable `+0xe4`) via `g_pDx9Context->m_pDevice` (`+0x5e8`), validates `HRESULT` at `Dx9_State.h:111` (`0x6f`), and updates `g_aRenderStateCache[nState]` (`0x76ccb8`).
 * 
 * Modding relevance: Hook `RenderEnvironmentMapped` or `g_bEnvMapEnabled` (`0x70b210`) to toggle or customize reflective materials, adjust the unit reflection tint `{1.0f, 1.0f, 1.0f}` passed to `SetEnvMapColor` (`0x5f57c0`), or distinguish shader-based (programs `8`/`9`) vs legacy fixed-function cubemap/spheremap passes.
 */

struct Vec3 {
    float x;
    float y;
    float z;
};

struct IDirect3DDevice9 {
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
    virtual long __stdcall SetRenderState(unsigned int State, unsigned int Value); // +0xe4 (57*4)
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CAuroraRendererState {
    unsigned char m_pad00[0x4b8];
    int m_nState4B8;
    int m_nState4BC;
};

struct CAuroraTexture {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual bool IsCubemap(); // +0x1c (7*4)
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void ApplyEnvMapState(); // +0xdc (55*4)
};

struct CAuroraShaderInfo {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual int GetShaderType(); // +0xb0 (44*4)
};

struct CAuroraMaterial {
    unsigned char m_pad00[0x3c];
    CAuroraShaderInfo* m_pShaderInfo; // +0x3c
    unsigned char m_pad40[0x10];
    CAuroraTexture* m_pEnvTex; // +0x50
    void ApplyBaseMaterial();
};

struct CAuroraMeshGeom {
    unsigned char m_pad00[0xf4];
    CAuroraMaterial* m_pDefaultMat; // +0xf4
};

struct CAuroraRenderObject {
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual float GetAlphaMultiplier(); // +0x240 (144*4)
    unsigned char m_pad04[0x228];
    CAuroraTexture* m_pOverrideEnvTex; // +0x22c
};

struct CAuroraRenderMesh {
    unsigned char m_pad00[0x04];
    CAuroraMeshGeom* m_pMeshGeom; // +0x04
    unsigned char m_pad08[0x30];
    CAuroraRenderObject* m_pRenderObj; // +0x38
    unsigned char m_pad3c[0x30];
    float m_fAlpha; // +0x6c
    CAuroraMaterial* m_pOverrideMat; // +0x70
};

extern unsigned char g_bTraceRenderer;
extern int g_bEnvMapEnabled;
extern CAuroraRendererState* g_pRendererState;
extern CDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];
extern int g_bRestoreStateFlag;

extern unsigned int g_aGlStateMap[64];
enum {
    RS_ALPHATEST = 0,
    RS_TEXGEN_S = 5,
    RS_TEXGEN_T = 6,
    RS_TEXGEN_R = 7,
    RS_NORMALIZE = 11
};

void __cdecl TraceLog(const char* pszMsg);
bool __cdecl IsSimpleRenderPass();
void __cdecl DrawMesh(CAuroraRenderMesh* pMesh);
void __cdecl SetLightSlot(int nSlot, int a, int b, int c, int d);
int __cdecl UseShaderEnvMap();
int __cdecl CheckSecondaryRenderState();
void __cdecl CheckDxResult(long hr, const char* pszFile, int nLine);
void __cdecl SetShaderProgram(int nProgramId, int nEnable, CAuroraShaderInfo* pInfo, CAuroraTexture* pTex, int a, int b);
void __cdecl BindEnvTexture(CAuroraTexture* pTex, int nStage);
void __cdecl UnbindEnvTexture(CAuroraTexture* pTex, int nStage);
void __cdecl SetEnvMapColor(const Vec3* pColor, float fAlpha);
void __cdecl SetActiveTexStage(int nStage, int nEnable);
void __cdecl SetTexGenMode(int nMode);
void __cdecl SetRenderPassFlag(int nFlag, int nValue);

static __forceinline void SetD3DState(int nCap, unsigned int nValue) {
    unsigned int nState = g_aGlStateMap[nCap];
    if (nState != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

void __cdecl RenderEnvironmentMapped(CAuroraRenderMesh* pMesh, bool bSpecularPass) {
    if (g_bTraceRenderer) {
        TraceLog("  RenderEnvironmentMapped()\n");
    }
    if (!g_bEnvMapEnabled) {
        return;
    }
    g_pRendererState->m_nState4B8 = 0;
    g_pRendererState->m_nState4BC = 0;

    CAuroraRenderObject* pObj = pMesh->m_pRenderObj;
    CAuroraMaterial* pMat;
    if (pMesh->m_pOverrideMat) {
        pMat = pMesh->m_pOverrideMat;
    } else {
        pMat = pMesh->m_pMeshGeom->m_pDefaultMat;
    }

    if (IsSimpleRenderPass()) {
        int nType = pMat->m_pShaderInfo->GetShaderType();
        if (nType != 7 && nType != 8) {
            DrawMesh(pMesh);
            return;
        }
    }

    float fAlpha = pMesh->m_fAlpha;
    if (pMesh->m_pRenderObj) {
        fAlpha *= pMesh->m_pRenderObj->GetAlphaMultiplier();
    }
    if (!pMesh->m_pRenderObj) {
        SetLightSlot(6, 0, 0, 0, 0);
        SetLightSlot(7, 0, 0, 0, 0);
    }

    CAuroraTexture* pEnvTex;
    if (!pObj || (pEnvTex = pObj->m_pOverrideEnvTex) == 0) {
        pEnvTex = pMat->m_pEnvTex;
    }

    if (UseShaderEnvMap()) {
        SetD3DState(RS_ALPHATEST, 0);
        int nShaderId;
        if (bSpecularPass) {
            nShaderId = 9;
            SetShaderProgram(9, 1, pMat->m_pShaderInfo, pEnvTex, 0, 0);
        } else {
            nShaderId = 8;
            SetShaderProgram(8, 1, pMat->m_pShaderInfo, pEnvTex, 0, 0);
        }
        BindEnvTexture(pEnvTex, 1);
        Vec3 vColor;
        vColor.x = 1.0f;
        vColor.y = 1.0f;
        vColor.z = 1.0f;
        SetEnvMapColor(&vColor, fAlpha);
        DrawMesh(pMesh);
        SetShaderProgram(nShaderId, 0, 0, 0, 0, 0);
        UnbindEnvTexture(pEnvTex, 1);
        g_bRestoreStateFlag = 1;
        if (CheckSecondaryRenderState()) {
            SetD3DState(RS_NORMALIZE, 0);
        }
        g_bRestoreStateFlag = 0;
        SetD3DState(RS_ALPHATEST, 1);
    } else {
        SetD3DState(RS_ALPHATEST, 0);
        SetActiveTexStage(0, 1);
        BindEnvTexture(pEnvTex, 0);
        pEnvTex->ApplyEnvMapState();
        if (pEnvTex->IsCubemap()) {
            SetTexGenMode(0);
            SetD3DState(RS_TEXGEN_S, 1);
            SetD3DState(RS_TEXGEN_T, 1);
            SetD3DState(RS_TEXGEN_R, 1);
        } else {
            SetTexGenMode(1);
            SetD3DState(RS_TEXGEN_S, 1);
            SetD3DState(RS_TEXGEN_T, 1);
        }
        DrawMesh(pMesh);
        UnbindEnvTexture(pEnvTex, 0);
        SetD3DState(RS_TEXGEN_S, 0);
        SetD3DState(RS_TEXGEN_T, 0);
        SetD3DState(RS_TEXGEN_R, 0);
        SetActiveTexStage(0, 1);
        pMat->ApplyBaseMaterial();
        DrawMesh(pMesh);
        if (CheckSecondaryRenderState()) {
            SetRenderPassFlag(12, 0);
        }
        SetActiveTexStage(0, 1);
        SetD3DState(RS_ALPHATEST, 1);
        g_bRestoreStateFlag = 1;
        SetD3DState(RS_TEXGEN_S, 0);
        SetD3DState(RS_TEXGEN_T, 0);
        SetD3DState(RS_TEXGEN_R, 0);
        if (CheckSecondaryRenderState()) {
            SetD3DState(RS_NORMALIZE, 0);
        }
        g_bRestoreStateFlag = 0;
    }
}
