// Function: je_render_005d05f0
// Address:  0x005d05f0 (4636 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:44:18.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d05f0
/*
 * Notes:
 * Aurora D3D9 Renderer (`Aurora_Renderer_D3D9.cpp`, VA 0x005d05f0, 4,636 bytes, 1,294 instructions): `D3DRender::DrawSphere(float fRadius, const Vector3* pPos, const Vector3* pColor, int nFillMode)` lazily constructs and caches a subdivided unit-cube-projected sphere vertex buffer (`3 x 3` grid per face, `6` faces, `2` triangles per cell = `324` (`0x144`) vertices of 16 bytes each = `0x1440` bytes), tints all 324 vertices with the requested RGB color, applies translation and uniform scale on the active `ID3DXMatrixStack`, and draws the sphere as a `D3DPT_TRIANGLELIST`.
 * 
 * Calling convention & ABI: Free `__cdecl` function (`0x5c`-byte stack frame with MSVC 7.1 C++ SEH frame `fs:[0]` and 5 unwind states: state 0 for local `CVector3Array verts`, states 1–4 for the lazy function-local static `CRenderDevice*` singleton caches in `GetCreateDev`, `UnlockVBHelper`, and `LockVBHelper`). Parameters on stack: `fRadius`, `const Vector3* pPos`, `const Vector3* pColor`, `int nFillMode`.
 * 
 * Data structures & callees:
 * - `CVector3Array` (`CExoArrayList<Vector3>`, `[esp+0x24..0x2c]`): `+0x00` `Vector3* m_pData`, `+0x04` `int m_nSize`, `+0x08` `int m_nCapacity`; ctor zeroes fields in order `m_nSize, m_nCapacity, m_pData` and calls `Allocate(0)` (`je_render_0059a1d0`), `Add()` doubles capacity from `8`, and dtor frees `m_pData`.
 * - `SphereVertex` (16 bytes): `Vector3 pos` (`+0x00`) + `unsigned long dwColor` (`+0x0c`, ARGB packed via `0xffffff00 | (int)(r*255)` shifted left twice with `g`, `b`).
 * - `CRenderer` (`g_pRenderer`): `+0x5e8` `IDirect3DDevice9* m_pD3DDevice` (`SetRenderState` at `+0xe4`, `GetRenderState` at `+0xe8`, `SetPixelShader` at `+0x1ac`).
 * - `CShaderManager::ResetShaders` (`+0xdc`), `ID3DXMatrixStack::Push` (`+0x10`, switched on `g_nMatrixMode` 0..3), `CheckD3DError` (`..\commoninclude\Lti\Dx9_State.h`, line `0x6f`), `LockSphereVBInit` (`0x005c7f70`), `NormalizeVector`, `ApplyMatrix`, `TranslateMatrix`, `ScaleMatrix`, `DrawSphereVertices`, `PopMatrix`.
 * 
 * State invariants & modding notes: Saves and restores `D3DRS_FILLMODE` (state 8) via `GetRenderState`/`SetRenderState` and `D3DRS_CULLMODE` (state `0x16`) via `g_dwCullMode`, forcing `D3DCULL_NONE` (`1`) during draw and mapping `nFillMode` through `g_aFillModeTable`. The sphere VB (`g_pSphereVB`, locked with `D3DLOCK_DISCARD` = `0x2000`) is created once and gated by `g_bSphereVBInitialized`.
 * 
 * MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`) codegen rationale: Defining `CVector3Array::Allocate(int)` in the same translation unit (matching BioWare's header-defined `CExoArrayList<T>::Allocate` template) lets MSVC 7.1 perform interprocedural escape analysis and prove `&verts` never escapes to external calls, keeping `verts.m_pData` live in `esi` across all 36 `Add()` calls, the `NormalizeVector` loop, and all 15 D3D9 calls all the way to `~CVector3Array()` (`test esi, esi; push esi; call free`). Declaring and assigning corners in `p0, p2, p1, p3` order inside the inner `j` loop causes LICM to hoist `p0..p3.z = 0.0f` using `edi` (0) and produces the exact `fxch st(1)` x87 store sequence, matching all 1,294 instructions at 100%.
 */

struct Vector3 {
    float x, y, z;
};

struct SphereVertex {
    Vector3 pos;
    unsigned long dwColor;
};

extern "C" void free(void* p);

struct CVector3Array {
    Vector3* m_pData;
    int m_nSize;
    int m_nCapacity;

    __declspec(noinline) void Allocate(int nNewCapacity) {
        Vector3* pOld = m_pData;
        int nCopy = (nNewCapacity < m_nSize) ? nNewCapacity : m_nSize;
        if (nNewCapacity != 0) {
            m_pData = new Vector3[nNewCapacity];
            if (!m_pData) {
                m_pData = pOld;
                return;
            }
            m_nCapacity = nNewCapacity;
        } else {
            m_nCapacity = 0;
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pData[i] = pOld[i];
        }
        delete[] pOld;
    }

    CVector3Array() {
        m_nSize = 0;
        m_nCapacity = 0;
        m_pData = 0;
        Allocate(0);
    }

    ~CVector3Array() {
        if (m_pData) {
            free(m_pData);
        }
    }

    __forceinline void Add(const Vector3& v) {
        if (m_nSize == m_nCapacity) {
            int nNewCap = m_nCapacity * 2;
            if (m_nCapacity == 0) {
                nNewCap = 8;
            }
            Allocate(nNewCap);
        }
        m_pData[m_nSize] = v;
        m_nSize++;
    }
};

struct CRenderDevice {
    void CreateVertexBuffer(int nBytes, int nWidth, int nHeight, void** ppVB, void* pD3DDevice);
    void UnlockVertexBuffer(void* pVB);
    void* LockVertexBuffer(void* pVB, int nOffset, int nSize, int nFlags);
};

struct IDirect3DDevice9 {
    virtual void vfn000(); virtual void vfn004(); virtual void vfn008(); virtual void vfn00c();
    virtual void vfn010(); virtual void vfn014(); virtual void vfn018(); virtual void vfn01c();
    virtual void vfn020(); virtual void vfn024(); virtual void vfn028(); virtual void vfn02c();
    virtual void vfn030(); virtual void vfn034(); virtual void vfn038(); virtual void vfn03c();
    virtual void vfn040(); virtual void vfn044(); virtual void vfn048(); virtual void vfn04c();
    virtual void vfn050(); virtual void vfn054(); virtual void vfn058(); virtual void vfn05c();
    virtual void vfn060(); virtual void vfn064(); virtual void vfn068(); virtual void vfn06c();
    virtual void vfn070(); virtual void vfn074(); virtual void vfn078(); virtual void vfn07c();
    virtual void vfn080(); virtual void vfn084(); virtual void vfn088(); virtual void vfn08c();
    virtual void vfn090(); virtual void vfn094(); virtual void vfn098(); virtual void vfn09c();
    virtual void vfn0a0(); virtual void vfn0a4(); virtual void vfn0a8(); virtual void vfn0ac();
    virtual void vfn0b0(); virtual void vfn0b4(); virtual void vfn0b8(); virtual void vfn0bc();
    virtual void vfn0c0(); virtual void vfn0c4(); virtual void vfn0c8(); virtual void vfn0cc();
    virtual void vfn0d0(); virtual void vfn0d4(); virtual void vfn0d8(); virtual void vfn0dc();
    virtual void vfn0e0();
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value);
    virtual long __stdcall GetRenderState(unsigned long State, unsigned long* pValue);
    virtual void vfn0ec();
    virtual void vfn0f0(); virtual void vfn0f4(); virtual void vfn0f8(); virtual void vfn0fc();
    virtual void vfn100(); virtual void vfn104(); virtual void vfn108(); virtual void vfn10c();
    virtual void vfn110(); virtual void vfn114(); virtual void vfn118(); virtual void vfn11c();
    virtual void vfn120(); virtual void vfn124(); virtual void vfn128(); virtual void vfn12c();
    virtual void vfn130(); virtual void vfn134(); virtual void vfn138(); virtual void vfn13c();
    virtual void vfn140(); virtual void vfn144(); virtual void vfn148(); virtual void vfn14c();
    virtual void vfn150(); virtual void vfn154(); virtual void vfn158(); virtual void vfn15c();
    virtual void vfn160(); virtual void vfn164(); virtual void vfn168(); virtual void vfn16c();
    virtual void vfn170(); virtual void vfn174(); virtual void vfn178(); virtual void vfn17c();
    virtual void vfn180(); virtual void vfn184(); virtual void vfn188(); virtual void vfn18c();
    virtual void vfn190(); virtual void vfn194(); virtual void vfn198(); virtual void vfn19c();
    virtual void vfn1a0(); virtual void vfn1a4(); virtual void vfn1a8();
    virtual long __stdcall SetPixelShader(void* pShader);
};

struct CRenderer {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

struct CShaderManager {
    virtual void vfn00(); virtual void vfn04(); virtual void vfn08(); virtual void vfn0c();
    virtual void vfn10(); virtual void vfn14(); virtual void vfn18(); virtual void vfn1c();
    virtual void vfn20(); virtual void vfn24(); virtual void vfn28(); virtual void vfn2c();
    virtual void vfn30(); virtual void vfn34(); virtual void vfn38(); virtual void vfn3c();
    virtual void vfn40(); virtual void vfn44(); virtual void vfn48(); virtual void vfn4c();
    virtual void vfn50(); virtual void vfn54(); virtual void vfn58(); virtual void vfn5c();
    virtual void vfn60(); virtual void vfn64(); virtual void vfn68(); virtual void vfn6c();
    virtual void vfn70(); virtual void vfn74(); virtual void vfn78(); virtual void vfn7c();
    virtual void vfn80(); virtual void vfn84(); virtual void vfn88(); virtual void vfn8c();
    virtual void vfn90(); virtual void vfn94(); virtual void vfn98(); virtual void vfn9c();
    virtual void vfnA0(); virtual void vfnA4(); virtual void vfnA8(); virtual void vfnAc();
    virtual void vfnB0(); virtual void vfnB4(); virtual void vfnB8(); virtual void vfnBc();
    virtual void vfnC0(); virtual void vfnC4(); virtual void vfnC8(); virtual void vfnCc();
    virtual void vfnD0(); virtual void vfnD4(); virtual void vfnD8();
    virtual void ResetShaders();
};

struct ID3DXMatrixStack {
    virtual void vfn00(); virtual void vfn04(); virtual void vfn08(); virtual void vfn0c();
    virtual long __stdcall Push();
};

extern int g_bSphereVBInitialized;
extern void* g_pSphereVB;
extern SphereVertex* g_pSphereVerts;
extern IDirect3DDevice9* g_pD3DDevice;
extern CRenderer* g_pRenderer;
extern unsigned long g_dwCullMode;
extern unsigned long g_dwFillMode;
extern unsigned long g_aFillModeTable[4];
extern unsigned long g_nMatrixMode;
extern unsigned long g_nMatrixPushCount;
extern ID3DXMatrixStack* g_pMatrixStack0;
extern ID3DXMatrixStack* g_pMatrixStack1;
extern ID3DXMatrixStack* g_pMatrixStack2;
extern ID3DXMatrixStack* g_pMatrixStack3;

CRenderDevice* GetRenderDevice();
void* LockSphereVBInit(void* pVB, int nOffset, int nSize, int nFlags);
Vector3 NormalizeVector(const Vector3& v);
void CheckD3DError(long hr, const char* pszFile, int nLine);
CShaderManager* GetShaderManager();
void SetVertexFormat(int nStream, int nFlags);
void ApplyMatrix();
void TranslateMatrix(float x, float y, float z);
void ScaleMatrix(float x, float y, float z);
void DrawSphereVertices(int nPrimType, void* pVB, int nVertCount);
void PopMatrix();

static __forceinline void UnlockVBHelper(void* pVB) {
    static CRenderDevice* s_pUnlockDev = GetRenderDevice();
    s_pUnlockDev->UnlockVertexBuffer(pVB);
}

static __forceinline void* LockVBHelper(void* pVB, int nOffset, int nSize, int nFlags) {
    static CRenderDevice* s_pLockDev = GetRenderDevice();
    return s_pLockDev->LockVertexBuffer(pVB, nOffset, nSize, nFlags);
}

static __forceinline CRenderDevice* GetCreateDev() {
    static CRenderDevice* s_pCreateDev = GetRenderDevice();
    return s_pCreateDev;
}

static __forceinline void SetRenderStateChecked(unsigned long state, unsigned long value) {
    long hr = g_pRenderer->m_pD3DDevice->SetRenderState(state, value);
    CheckD3DError(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
}

void DrawDebugSphere(float fRadius, const Vector3* pPos, const Vector3* pColor, int nFillMode) {
    CVector3Array verts;

    if (!g_bSphereVBInitialized) {
        GetCreateDev()->CreateVertexBuffer(0x1440, 0x42, 0x42, &g_pSphereVB, g_pD3DDevice);
        g_pSphereVerts = (SphereVertex*)LockSphereVBInit(g_pSphereVB, 0, 0, 0x2000);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                Vector3 p0, p2, p1, p3;
                p0.x = (float)j * (1.0f / 3.0f) - 0.5f;
                p0.y = (float)i * (1.0f / 3.0f) - 0.5f;
                p0.z = 0.0f;
                p2.x = (float)(j + 1) * (1.0f / 3.0f) - 0.5f;
                p2.y = (float)i * (1.0f / 3.0f) - 0.5f;
                p2.z = 0.0f;
                p1.x = (float)j * (1.0f / 3.0f) - 0.5f;
                p1.y = (float)(i + 1) * (1.0f / 3.0f) - 0.5f;
                p1.z = 0.0f;
                p3.x = (float)(j + 1) * (1.0f / 3.0f) - 0.5f;
                p3.y = (float)(i + 1) * (1.0f / 3.0f) - 0.5f;
                p3.z = 0.0f;

                Vector3 v;

                // Face +Z
                v = p0; v.z = 0.5f; verts.Add(v);
                v = p1; v.z = 0.5f; verts.Add(v);
                v = p2; v.z = 0.5f; verts.Add(v);
                v = p1; v.z = 0.5f; verts.Add(v);
                v = p2; v.z = 0.5f; verts.Add(v);
                v = p3; v.z = 0.5f; verts.Add(v);

                // Face -Z
                v = p0; v.z = -0.5f; verts.Add(v);
                v = p1; v.z = -0.5f; verts.Add(v);
                v = p2; v.z = -0.5f; verts.Add(v);
                v = p1; v.z = -0.5f; verts.Add(v);
                v = p2; v.z = -0.5f; verts.Add(v);
                v = p3; v.z = -0.5f; verts.Add(v);

                // Face +X
                v.x = 0.5f; v.y = p0.y; v.z = p0.x; verts.Add(v);
                v.x = 0.5f; v.y = p1.y; v.z = p1.x; verts.Add(v);
                v.x = 0.5f; v.y = p2.y; v.z = p2.x; verts.Add(v);
                v.x = 0.5f; v.y = p1.y; v.z = p1.x; verts.Add(v);
                v.x = 0.5f; v.y = p2.y; v.z = p2.x; verts.Add(v);
                v.x = 0.5f; v.y = p3.y; v.z = p3.x; verts.Add(v);

                // Face -X
                v.x = -0.5f; v.y = p0.y; v.z = p0.x; verts.Add(v);
                v.x = -0.5f; v.y = p1.y; v.z = p1.x; verts.Add(v);
                v.x = -0.5f; v.y = p2.y; v.z = p2.x; verts.Add(v);
                v.x = -0.5f; v.y = p1.y; v.z = p1.x; verts.Add(v);
                v.x = -0.5f; v.y = p2.y; v.z = p2.x; verts.Add(v);
                v.x = -0.5f; v.y = p3.y; v.z = p3.x; verts.Add(v);

                // Face +Y
                v.x = p0.x; v.y = 0.5f; v.z = p0.y; verts.Add(v);
                v.x = p1.x; v.y = 0.5f; v.z = p1.y; verts.Add(v);
                v.x = p2.x; v.y = 0.5f; v.z = p2.y; verts.Add(v);
                v.x = p1.x; v.y = 0.5f; v.z = p1.y; verts.Add(v);
                v.x = p2.x; v.y = 0.5f; v.z = p2.y; verts.Add(v);
                v.x = p3.x; v.y = 0.5f; v.z = p3.y; verts.Add(v);

                // Face -Y
                v.x = p0.x; v.y = -0.5f; v.z = p0.y; verts.Add(v);
                v.x = p1.x; v.y = -0.5f; v.z = p1.y; verts.Add(v);
                v.x = p2.x; v.y = -0.5f; v.z = p2.y; verts.Add(v);
                v.x = p1.x; v.y = -0.5f; v.z = p1.y; verts.Add(v);
                v.x = p2.x; v.y = -0.5f; v.z = p2.y; verts.Add(v);
                v.x = p3.x; v.y = -0.5f; v.z = p3.y; verts.Add(v);
            }
        }

        for (int k = 0; k < verts.m_nSize; k++) {
            verts.m_pData[k] = NormalizeVector(verts.m_pData[k]);
            SphereVertex* pDstVert = g_pSphereVerts;
            pDstVert[k].pos.x = verts.m_pData[k].x;
            pDstVert[k].pos.y = verts.m_pData[k].y;
            pDstVert[k].pos.z = verts.m_pData[k].z;
        }

        UnlockVBHelper(g_pSphereVB);
        g_bSphereVBInitialized = 1;
    }

    unsigned long dwOldFillMode;
    g_pD3DDevice->GetRenderState(8, &dwOldFillMode);
    unsigned long dwOldCullMode = g_dwCullMode;
    if (nFillMode == 1) {
        g_pD3DDevice->SetRenderState(8, 2);
    } else {
        g_pD3DDevice->SetRenderState(8, 3);
    }

    SetRenderStateChecked(0x16, 1);
    g_dwCullMode = 1;

    unsigned long dwFill = g_aFillModeTable[nFillMode];
    SetRenderStateChecked(8, dwFill);
    g_dwFillMode = dwFill;

    g_pD3DDevice->SetPixelShader(0);
    GetShaderManager()->ResetShaders();
    SetVertexFormat(0, 1);

    SphereVertex* pVert = (SphereVertex*)LockVBHelper(g_pSphereVB, 0, 0, 0x2000);
    g_pSphereVerts = pVert;
    for (int k = 0; k < 324; k++) {
        pVert[k].dwColor = ((((0xffffff00 | (int)(pColor->x * 255.0f)) << 8) | (int)(pColor->y * 255.0f)) << 8) | (int)(pColor->z * 255.0f);
    }
    UnlockVBHelper(g_pSphereVB);

    g_nMatrixPushCount++;
    switch (g_nMatrixMode) {
        case 0: g_pMatrixStack0->Push(); break;
        case 1: g_pMatrixStack1->Push(); break;
        case 2: g_pMatrixStack2->Push(); break;
        case 3: g_pMatrixStack3->Push(); break;
    }

    ApplyMatrix();
    TranslateMatrix(pPos->x, pPos->y, pPos->z);
    ScaleMatrix(fRadius, fRadius, fRadius);
    DrawSphereVertices(3, g_pSphereVB, 324);
    PopMatrix();

    g_pD3DDevice->SetRenderState(8, dwOldFillMode);
    SetRenderStateChecked(0x16, dwOldCullMode);
    g_dwCullMode = dwOldCullMode;
}
