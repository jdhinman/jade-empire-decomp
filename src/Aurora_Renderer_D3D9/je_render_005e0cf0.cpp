// Function: je_render_005e0cf0
// Address:  0x005e0cf0 (1916 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:29.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0cf0
/*
 * Notes:
 * Exact clean-room match for je_render_005e0cf0.
 */

#include "je_common.h"
#include <math.h>

struct IDirect3DDevice9 {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void TestCooperativeLevel() = 0;
    virtual void GetAvailableTextureMem() = 0;
    virtual void EvictManagedResources() = 0;
    virtual void GetDirect3D() = 0;
    virtual void GetDeviceCaps() = 0;
    virtual void GetDisplayMode() = 0;
    virtual void GetCreationParameters() = 0;
    virtual void SetCursorProperties() = 0;
    virtual void SetCursorPosition() = 0;
    virtual void ShowCursor() = 0;
    virtual void CreateAdditionalSwapChain() = 0;
    virtual void GetSwapChain() = 0;
    virtual void GetNumberOfSwapChains() = 0;
    virtual void Reset() = 0;
    virtual void Present() = 0;
    virtual void GetBackBuffer() = 0;
    virtual void GetRasterStatus() = 0;
    virtual void SetDialogBoxMode() = 0;
    virtual void SetGammaRamp() = 0;
    virtual void GetGammaRamp() = 0;
    virtual void CreateTexture() = 0;
    virtual void CreateVolumeTexture() = 0;
    virtual void CreateCubeTexture() = 0;
    virtual void CreateVertexBuffer() = 0;
    virtual void CreateIndexBuffer() = 0;
    virtual void CreateRenderTarget() = 0;
    virtual void CreateDepthStencilSurface() = 0;
    virtual void UpdateSurface() = 0;
    virtual void UpdateTexture() = 0;
    virtual void GetRenderTargetData() = 0;
    virtual void GetFrontBufferData() = 0;
    virtual void StretchRect() = 0;
    virtual void ColorFill() = 0;
    virtual void CreateOffscreenPlainSurface() = 0;
    virtual void SetRenderTarget() = 0;
    virtual void GetRenderTarget() = 0;
    virtual void SetDepthStencilSurface() = 0;
    virtual void GetDepthStencilSurface() = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual void Clear() = 0;
    virtual void SetTransform() = 0;
    virtual void GetTransform() = 0;
    virtual void MultiplyTransform() = 0;
    virtual void SetViewport() = 0;
    virtual void GetViewport() = 0;
    virtual void SetMaterial() = 0;
    virtual void GetMaterial() = 0;
    virtual void SetLight() = 0;
    virtual void GetLight() = 0;
    virtual void LightEnable() = 0;
    virtual void GetLightEnable() = 0;
    virtual void SetClipPlane() = 0;
    virtual void GetClipPlane() = 0;
    virtual long __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
};

struct CD3D9Renderer {
    uint8_t m_pad0[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CCameraVector {
    float x, y, z;
    CCameraVector() {}
    CCameraVector(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
};

struct CCameraQuat {
    float w, x, y, z;
};

struct CCameraTransform {
    CCameraVector pos;
    CCameraQuat orient;
};

struct CFrustumPlane {
    CCameraVector m_vNormal;
    float m_fDist;
    CFrustumPlane() {}
    CFrustumPlane(const CCameraVector& n, float d = 0.0f) : m_vNormal(n), m_fDist(d) {}
};

struct SViewportRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

extern CD3D9Renderer* g_pRenderer;
extern uint32_t g_nFillMode;
extern uint32_t g_nCachedFillMode;
extern int32_t g_nMatrixMode;
extern int32_t g_nScreenWidth;
extern int32_t g_nScreenHeight;

extern void CheckD3DResult(long hr, const char* file, int32_t line);
extern void MatrixPush();
extern void MatrixLoadIdentity();
extern void GetCurrentViewport(SViewportRect* pViewport);
extern void SetCurrentViewport(int32_t x, int32_t y, int32_t w, int32_t h);
extern void SetProjectionPerspective(double fovy, double aspect, double zNear, double zFar);
extern void SetProjectionOrtho(double left, double right, double bottom, double top, double zNear, double zFar);
extern float DegreesToRadians(float deg);
extern CCameraVector ComputeTriangleNormal(const CCameraVector& v0, const CCameraVector& v1, const CCameraVector& v2);
extern void ApplyCameraViewTransform(const CCameraVector* pPos, const CCameraQuat* pOrient);

static __forceinline void glSetMatrixMode(int32_t mode) {
    g_nMatrixMode = mode;
}

static __forceinline CCameraVector RotateByQuaternion(const CCameraQuat& q, const CCameraVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.w * q.x;
    float yz = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    return CCameraVector(
        ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) * 2.0f + v.x,
        ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y,
        ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z
    );
}

static __forceinline void SetD3DRenderState(uint32_t state, uint32_t value) {
    long hr = g_pRenderer->m_pDevice->SetRenderState(state, value);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_nCachedFillMode = value;
}

struct CAuroraCamera {
    uint8_t m_pad0[0x7c];
    CCameraTransform m_Transform;
    uint8_t m_pad1[0x2a0 - 0x98];
    float m_fFovY;
    uint32_t m_pad2;
    float m_fOrthoHeight;
    float m_fNearClip;
    float m_fFarClip;
    int32_t m_nViewX;
    int32_t m_nViewY;
    int32_t m_nViewW;
    int32_t m_nViewH;
    int32_t m_bFrustumValid;
    CFrustumPlane* m_pFrustumPlanes;
    uint8_t m_pad3[0x30c - 0x2cc];
    SViewportRect m_SavedViewport;

    inline const CCameraVector& GetPos() const { return m_Transform.pos; }
    inline const CCameraQuat& GetOrient() const { return m_Transform.orient; }
    bool SetupCameraAndFrustum();
};

bool CAuroraCamera::SetupCameraAndFrustum() {
    SetD3DRenderState(8, g_nFillMode);

    g_nMatrixMode = 2; MatrixPush(); MatrixLoadIdentity();
    g_nMatrixMode = 1; MatrixPush();
    g_nMatrixMode = 0; MatrixPush();

    GetCurrentViewport(&m_SavedViewport);

    float fHeight;
    float fWidth;
    if (m_nViewW == 0 && m_nViewH == 0) {
        fHeight = (float)m_SavedViewport.h;
        fWidth = (float)m_SavedViewport.w;
    } else {
        if (m_nViewX >= g_nScreenWidth || m_nViewX + m_nViewW < 0 ||
            m_nViewY >= g_nScreenHeight || m_nViewY + m_nViewH < 0) {
            return false;
        }
        SetCurrentViewport(m_nViewX, m_nViewY, m_nViewW, m_nViewH);
        fHeight = (float)m_nViewH;
        fWidth = (float)m_nViewW;
    }

    float fAspect = fWidth / fHeight;
    m_fOrthoHeight = fHeight * 0.01f;

    g_nMatrixMode = 0; MatrixLoadIdentity();

    m_pFrustumPlanes[0] = CFrustumPlane(CCameraVector(0.0f, 0.0f, 1.0f), m_fNearClip);
    m_pFrustumPlanes[1] = CFrustumPlane(CCameraVector(0.0f, 0.0f, -1.0f), -m_fFarClip);

    if (m_fFovY > 0.0f) {
        SetProjectionPerspective((double)m_fFovY, (double)fAspect, (double)m_fNearClip, (double)m_fFarClip);

        float fLeft = -(float)tan(DegreesToRadians(m_fFovY * 0.5f)) * fAspect;
        float fRight = (float)tan(DegreesToRadians(m_fFovY * 0.5f)) * fAspect;
        float fBottom = -(float)tan(DegreesToRadians(m_fFovY * 0.5f));
        float fTop = (float)tan(DegreesToRadians(m_fFovY * 0.5f));

        m_pFrustumPlanes[2] = CFrustumPlane(
            ComputeTriangleNormal(CCameraVector(0.0f, 0.0f, 0.0f), CCameraVector(fLeft, fTop, -1.0f), CCameraVector(fLeft, fBottom, -1.0f)),
            0.0f);
        m_pFrustumPlanes[3] = CFrustumPlane(
            ComputeTriangleNormal(CCameraVector(0.0f, 0.0f, 0.0f), CCameraVector(fRight, fBottom, -1.0f), CCameraVector(fRight, fTop, -1.0f)),
            0.0f);
        m_pFrustumPlanes[4] = CFrustumPlane(
            ComputeTriangleNormal(CCameraVector(0.0f, 0.0f, 0.0f), CCameraVector(fRight, fTop, -1.0f), CCameraVector(fLeft, fTop, -1.0f)),
            0.0f);
        m_pFrustumPlanes[5] = CFrustumPlane(
            ComputeTriangleNormal(CCameraVector(0.0f, 0.0f, 0.0f), CCameraVector(fLeft, fBottom, -1.0f), CCameraVector(fRight, fBottom, -1.0f)),
            0.0f);
    } else {
        SetProjectionOrtho(0.0, (double)(fAspect * m_fOrthoHeight), 0.0, (double)m_fOrthoHeight, (double)m_fNearClip, (double)m_fFarClip);

        m_pFrustumPlanes[2] = CFrustumPlane(CCameraVector(-1.0f, 0.0f, 0.0f), 0.0f);
        m_pFrustumPlanes[3] = CFrustumPlane(CCameraVector(1.0f, 0.0f, 0.0f), -fAspect * m_fOrthoHeight);
        m_pFrustumPlanes[4] = CFrustumPlane(CCameraVector(0.0f, -1.0f, 0.0f), 0.0f);
        m_pFrustumPlanes[5] = CFrustumPlane(CCameraVector(0.0f, 1.0f, 0.0f), -m_fOrthoHeight);
    }

    CCameraVector* pPos = &m_Transform.pos;
    ApplyCameraViewTransform(pPos, &m_Transform.orient);
    CFrustumPlane*& rPlanes = m_pFrustumPlanes;
    for (int32_t i = 0; i < 6; ++i) {
        rPlanes[i].m_vNormal = RotateByQuaternion(m_Transform.orient, rPlanes[i].m_vNormal);
        rPlanes[i].m_fDist = ((rPlanes[i].m_fDist
            - rPlanes[i].m_vNormal.z * pPos->z)
            - rPlanes[i].m_vNormal.y * pPos->y)
            - rPlanes[i].m_vNormal.x * pPos->x;
    }

    m_bFrustumValid = 1;
    g_nMatrixMode = 2;
    return true;
}
