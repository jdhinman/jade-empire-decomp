// Function: je_render_005fcef0
// Address:  0x005fcef0 (8986 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-30T21:54:09.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fcef0
/*
 * Notes:
 * Purpose: renders a melee-weapon blade and its motion trail for a model part (bucket draw callback).
 * Data: the part keeps ring buffers of 25 times (+0x80), positions (+0xE4) and rotations (+0x210), indexed by three shorts: next write (+0x3A0), oldest (+0x3A2) and count (+0x3A4). The model node supplies four vertices (0/1 root edge, 2/3 tip edge), matching texcoords and normals, a width scale, a time step and a maximum trail age.
 * Flow: 1) set blend, depth, lighting and shader state, with additive blending if the node asks for it. 2) With fewer than two samples, draw the blade quad and a mirrored quad (2*root - tip), restore state and return. 3) Otherwise compare the rotated blade direction with the motion between the two newest samples to decide which half leads, and copy or mirror the tip edge accordingly. 4) Draw the blade and mirrored quads. 5) If the node is smooth, copy the history into lists and fit cubic splines; otherwise interpolate linearly. 6) Walk the history from newest to oldest; per time step interpolate position (spline or linear) and rotation (slerp), scroll texture coordinates by age, stretch the edge along the blade axis by age * (scale - 1), transform into part space and emit one quad joined to the previous edge. 7) Restore render state.
 * Modding: raise the time step to make trails cheaper and coarser; the maximum age cuts the trail length; the width scale flares or tapers old segments. Trail length is also capped by the 25-entry history, so enlarging it needs both the arrays and every wrap constant changed. Winding depends on the leading-half test, so the trail stays visible for both swing directions.
 */

struct Vector2 {
    float x, y;
    const float& X() const { return x; }
    const float& Y() const { return y; }
    float& operator[](int i) { return i == 0 ? x : y; }
};

struct Vector {
    float x, y, z;
    const float& X() const { return x; }
    const float& Y() const { return y; }
    const float& Z() const { return z; }
    Vector() : x(0), y(0), z(0) {}
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
    Vector& operator/=(float f);
    float& operator[](int i) { return (&x)[i]; }
};

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline Vector operator-(const Vector& a, const Vector& b) {
    const float& ax = a.x;
    const float& ay = a.y;
    const float& az = a.z;
    const float& bx = b.x;
    const float& by = b.y;
    const float& bz = b.z;
    return Vector(ax - bx, ay - by, az - bz);
}
inline Vector operator*(const Vector& v, float f) {
    return Vector(v.x * f, v.y * f, v.z * f);
}
inline float DotProduct(const Vector& a, const Vector& b) {
    const float& x = b.x;
    const float& y = b.y;
    const float& z = b.z;
    return a.x * x + a.y * y + a.z * z;
}
float magnitude(const Vector& v);

struct Quaternion {
    float w, x, y, z;
    const float& W() const { return w; }
    const float& X() const { return x; }
    const float& Y() const { return y; }
    const float& Z() const { return z; }
    Quaternion() {
        x = y = z = 0;
        w = 1;
    }
    Quaternion(float a, float b, float c, float d) : w(a), x(b), y(c), z(d) {}
};
Quaternion operator-(const Quaternion& q);
Quaternion slerp(Quaternion a, const Quaternion& b, float t);

__forceinline Vector Rotate(const Quaternion& q, const Vector& v) {
    if (q.w == 1.0f || q.w == -1.0f) return v;
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float xw = q.w * q.x;
    float yz = q.y * q.z;
    float yw = q.w * q.y;
    float zw = q.w * q.z;
    return Vector((-(yy + zz) * v.x + (xy - zw) * v.y + (yw + xz) * v.z) * 2.0f + v.x,
                  ((xy + zw) * v.x - (xx + zz) * v.y + (yz - xw) * v.z) * 2.0f + v.y,
                  ((xz - yw) * v.x - (xx + yy) * v.z + (yz + xw) * v.y) * 2.0f + v.z);
}

__forceinline Vector RotatePoint(const Vector& v, const Quaternion& q) {
    if (q.w == 1.0f || q.w == -1.0f) return v;
    float xx = q.X() * q.X();
    float yy = q.Y() * q.Y();
    float zz = q.Z() * q.Z();
    float xy = q.X() * q.Y();
    float xz = q.X() * q.Z();
    float xw = q.X() * q.W();
    float yz = q.Y() * q.Z();
    float yw = q.Y() * q.W();
    float zw = q.Z() * q.W();
    return Vector((-(yy + zz) * v.x + (xy - zw) * v.y + (yw + xz) * v.z) * 2.0f + v.x,
                  ((yz - xw) * v.z - (xx + zz) * v.y + (xy + zw) * v.x) * 2.0f + v.y,
                  ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x) * 2.0f + v.z);
}

template <class T> struct List {
    T* data;
    int count, capacity;
    List() {
        count = 0;
        capacity = 0;
        data = 0;
    }
    List(int n) {
        count = 0;
        capacity = 0;
        data = 0;
        allocate(n);
    }
    ~List() {
        if (data) delete[] data;
    }
    __declspec(noinline) void allocate(int n) {
        T* pOld = data;
        int nKeep = n < count ? n : count;
        if (n) {
            data = new T[n];
            if (!data) {
                data = pOld;
                return;
            }
            capacity = n;
        } else {
            capacity = 0;
            data = 0;
        }
        for (int i = 0; i < nKeep; ++i) data[i] = pOld[i];
        if (pOld) delete[] pOld;
    }
    void SetSize(int n) {
        allocate(n);
        count = n;
    }
    T& operator[](int i) { return data[i]; }
};

struct IDirect3DDevice9 {
    virtual long __stdcall QueryInterface();
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
    virtual long __stdcall TestCooperativeLevel();
    virtual long __stdcall GetAvailableTextureMem();
    virtual long __stdcall EvictManagedResources();
    virtual long __stdcall GetDirect3D();
    virtual long __stdcall GetDeviceCaps();
    virtual long __stdcall GetDisplayMode();
    virtual long __stdcall GetCreationParameters();
    virtual long __stdcall SetCursorProperties();
    virtual long __stdcall SetCursorPosition();
    virtual long __stdcall ShowCursor();
    virtual long __stdcall CreateAdditionalSwapChain();
    virtual long __stdcall GetSwapChain();
    virtual long __stdcall GetNumberOfSwapChains();
    virtual long __stdcall Reset();
    virtual long __stdcall Present();
    virtual long __stdcall GetBackBuffer();
    virtual long __stdcall GetRasterStatus();
    virtual long __stdcall SetDialogBoxMode();
    virtual long __stdcall SetGammaRamp();
    virtual long __stdcall GetGammaRamp();
    virtual long __stdcall CreateTexture();
    virtual long __stdcall CreateVolumeTexture();
    virtual long __stdcall CreateCubeTexture();
    virtual long __stdcall CreateVertexBuffer();
    virtual long __stdcall CreateIndexBuffer();
    virtual long __stdcall CreateRenderTarget();
    virtual long __stdcall CreateDepthStencilSurface();
    virtual long __stdcall UpdateSurface();
    virtual long __stdcall UpdateTexture();
    virtual long __stdcall GetRenderTargetData();
    virtual long __stdcall GetFrontBufferData();
    virtual long __stdcall StretchRect();
    virtual long __stdcall ColorFill();
    virtual long __stdcall CreateOffscreenPlainSurface();
    virtual long __stdcall SetRenderTarget();
    virtual long __stdcall GetRenderTarget();
    virtual long __stdcall SetDepthStencilSurface();
    virtual long __stdcall GetDepthStencilSurface();
    virtual long __stdcall BeginScene();
    virtual long __stdcall EndScene();
    virtual long __stdcall Clear();
    virtual long __stdcall SetTransform();
    virtual long __stdcall GetTransform();
    virtual long __stdcall MultiplyTransform();
    virtual long __stdcall SetViewport();
    virtual long __stdcall GetViewport();
    virtual long __stdcall SetMaterial();
    virtual long __stdcall GetMaterial();
    virtual long __stdcall SetLight();
    virtual long __stdcall GetLight();
    virtual long __stdcall LightEnable();
    virtual long __stdcall GetLightEnable();
    virtual long __stdcall SetClipPlane();
    virtual long __stdcall GetClipPlane();
    virtual long __stdcall SetRenderState(int nState, unsigned long nValue);
};

struct RenderSystem {
    char m_reserved[0x5e8];
    IDirect3DDevice9* m_pDevice;
    static void LogError(long hr, const char* szFile, int nLine);
};
extern RenderSystem* g_pRenderSystem;
extern unsigned long g_aRenderStates[];
extern int g_aCapabilities[];
extern unsigned long g_nFillMode;

enum { CAP_CULL = 0, CAP_LIGHTING = 2, STATE_UNMAPPED = 0x7fffffff };

void SetRenderStateCached(int nState, unsigned long nValue);
void SetStencilMask(int nMask);

inline void SetRenderState(int nState, unsigned long nValue) {
    IDirect3DDevice9* pDevice = g_pRenderSystem->m_pDevice;
    long hResult = pDevice->SetRenderState(nState, nValue);
    RenderSystem::LogError(hResult, "d3drender.h", 0x6f);
    g_aRenderStates[nState] = nValue;
}
__forceinline void Enable(int nCap) {
    int nState = g_aCapabilities[nCap];
    if (nState == STATE_UNMAPPED) {
        if (nCap == CAP_CULL) SetRenderState(22, 2);
    } else {
        SetRenderState(nState, 1);
    }
}
__forceinline void Disable(int nCap) {
    int nState = g_aCapabilities[nCap];
    if (nState == STATE_UNMAPPED) {
        if (nCap == CAP_CULL) SetRenderStateCached(22, 1);
    } else {
        SetRenderState(nState, 0);
    }
}
inline void SetDepthWrite(int nWrite) { SetRenderState(14, nWrite); }

void SetBlendFunc(int nSource, int nDest);
void SetColor4f(float r, float g, float b, float a);
void SetVertexFormat(int nFormat);
void SetShaderMode(int nMode, int bEnable, int nTexture, int a, int b, int c);
void Begin(int nMode);
void End(int nCount);
void VertexAttrib2f(int nIndex, float x, float y);
void VertexAttrib4f(int nIndex, float x, float y, float z, float w);

enum { ATTRIB_POSITION = 0, ATTRIB_TEXCOORD = 1, ATTRIB_NORMAL = 3 };

inline void TexCoord2f(float x, float y) {
    int nIndex = ATTRIB_TEXCOORD;
    VertexAttrib2f(nIndex, x, y);
}
inline void Normal3f(float x, float y, float z) {
    int nIndex = ATTRIB_NORMAL;
    VertexAttrib4f(nIndex, x, y, z, 1.0f);
}
inline void Vertex3f(float x, float y, float z) {
    float w = 1.0f;
    VertexAttrib4f(ATTRIB_POSITION, x, y, z, w);
}

void FitSpline(int nCount, Vector* pPoints, float* pTimes, int bStart, Vector vStart, int bEnd, Vector vEnd,
               List<Vector>* pA, List<Vector>* pB, List<Vector>* pC, List<Vector>* pD);

struct Texture {
    char m_reserved[0x3c];
    int m_nHandle;
    int GetHandle() const { return m_nHandle; }
};

// Model node holding the blade quad: vertices 0 and 1 are the root edge, 2 and 3 the tip edge.
struct SaberNode {
    char m_reserved[0xf4];
    Texture* m_pTexture;
    char m_reserved2[0x28];
    Vector* m_pVertices;
    Vector2* m_pTexCoords;
    Vector* m_pNormals;
    int m_nFlags;
    float m_fScale;
    float m_fStep;
    float m_fMaxTime;
    bool IsAdditive();
    bool IsSmooth();
};

struct MdlNode {
    SaberNode* AsSaber();
};

enum { HISTORY_SIZE = 25 };

struct SaberPart {
    virtual ~SaberPart();
    virtual void Update(float fDelta);
    virtual void Draw();
    virtual void GetTransform(Vector& vPos, Quaternion& qRot);
    MdlNode* m_pNode;
    char m_reserved[0x68];
    Texture* m_pTexture;
    char m_reserved2[0xc];
    // Ring buffer of recent poses, newest just behind m_nHead.
    float m_aTimes[HISTORY_SIZE];
    Vector m_aPositions[HISTORY_SIZE];
    Quaternion m_aRotations[HISTORY_SIZE];
    short m_nHead;
    short m_nTail;
    short m_nCount;

    void DrawFromBucket(bool bUnused);
};

// Draws the blade and the trail it leaves through the recorded poses.
void SaberPart::DrawFromBucket(bool bUnused) {
    SaberNode* pNode = m_pNode->AsSaber();
    Texture* pTexture = m_pTexture ? m_pTexture : pNode->m_pTexture;
    if (!pTexture) return;

    Vector vPos;
    Quaternion qRot;
    Vector* pVertices = pNode->m_pVertices;
    Vector2* pTexCoords = pNode->m_pTexCoords;
    Vector* pNormals = pNode->m_pNormals;
    bool bSmooth = pNode->IsSmooth();
    GetTransform(vPos, qRot);

    Disable(CAP_CULL);
    if (pNode->IsAdditive()) {
        SetBlendFunc(2, 2);
        SetDepthWrite(0);
        SetStencilMask(0);
    }
    SetDepthWrite(0);
    Disable(CAP_LIGHTING);
    SetColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    SetVertexFormat(0x1010);
    SetShaderMode(0x21, 1, pTexture->GetHandle(), 0, 0, 0);

    int i;
    // Not enough history for a trail: draw the blade and its mirrored half only.
    if (m_nCount < 2) {
        Begin(7);
        for (short i = 0; i < 2; ++i) {
            TexCoord2f(pTexCoords[i].X(), pTexCoords[i].Y());
            Normal3f(pNormals[i].X(), pNormals[i].Y(), pNormals[i].Z());
            Vertex3f(pVertices[i].X(), pVertices[i].Y(), pVertices[i].Z());
            TexCoord2f(pTexCoords[i + 2].X(), pTexCoords[i + 2].Y());
            Normal3f(pNormals[i + 2].X(), pNormals[i + 2].Y(), pNormals[i + 2].Z());
            Vertex3f(pVertices[i + 2].X(), pVertices[i + 2].Y(), pVertices[i + 2].Z());
        }
        End(-1);
        Begin(7);
        for (short i = 0; i < 2; ++i) {
            Vector vMirror;
            vMirror.x = pVertices[i].x * 2.0f - pVertices[i + 2].x;
            vMirror.y = pVertices[i].y * 2.0f - pVertices[i + 2].y;
            vMirror.z = pVertices[i].z * 2.0f - pVertices[i + 2].z;
            TexCoord2f(pTexCoords[i + 2].X(), pTexCoords[i + 2].Y());
            Normal3f(pNormals[i + 2].X(), pNormals[i + 2].Y(), pNormals[i + 2].Z());
            Vertex3f(vMirror.x, vMirror.y, vMirror.z);
            TexCoord2f(pTexCoords[i].X(), pTexCoords[i].Y());
            Normal3f(pNormals[i].X(), pNormals[i].Y(), pNormals[i].Z());
            Vertex3f(pVertices[i].X(), pVertices[i].Y(), pVertices[i].Z());
        }
        End(-1);
        SetShaderMode(0x21, 0, 0, 0, 0, 0);
        Enable(CAP_CULL);
        SetBlendFunc(0, 1);
        Enable(CAP_LIGHTING);
        SetDepthWrite(1);
        SetRenderState(59, 0xff);
        return;
    }

    Vector v;
    Vector aPrevious[2];
    Vector vAxis;
    short nHead = m_nHead - 1;
    if (nHead < 0) nHead += HISTORY_SIZE;
    int nCount = m_nCount;
    int nCurrent = nHead;
    int nNext = nCurrent - 1;
    if (nNext < 0) nNext += HISTORY_SIZE;

    // Sweep whichever half of the blade leads the motion.
    Vector vDirection = Rotate(m_aRotations[nCurrent], pVertices[2] - pVertices[0]);
    Vector vDelta = m_aPositions[nNext] - m_aPositions[nCurrent];
    Vector vPoint;
    Quaternion qPoint;
    Vector aEdge[2];
    bool bForward;
    if (DotProduct(vDelta, vDirection) >= 0.0f) {
        bForward = true;
        for (short i = 0; i < 2; ++i) {
            aEdge[i].x = pVertices[i + 2].x;
            aEdge[i].y = pVertices[i + 2].y;
            aEdge[i].z = pVertices[i + 2].z;
        }
    } else {
        bForward = false;
        for (short i = 0; i < 2; ++i) {
            for (int k = 0; k < 3; ++k) aEdge[i][k] = pVertices[i][k] * 2.0f - pVertices[i + 2][k];
        }
    }

    Begin(7);
    for (short i = 0; i < 2; ++i) {
        TexCoord2f(pTexCoords[i].X(), pTexCoords[i].Y());
        Normal3f(pNormals[i].X(), pNormals[i].Y(), pNormals[i].Z());
        Vertex3f(pVertices[i].X(), pVertices[i].Y(), pVertices[i].Z());
        TexCoord2f(pTexCoords[i + 2].X(), pTexCoords[i + 2].Y());
        Normal3f(pNormals[i + 2].X(), pNormals[i + 2].Y(), pNormals[i + 2].Z());
        Vertex3f(pVertices[i + 2].X(), pVertices[i + 2].Y(), pVertices[i + 2].Z());
    }
    End(-1);
    Begin(7);
    for (short i = 0; i < 2; ++i) {
        Vector vMirror;
        vMirror.x = pVertices[i].x * 2.0f - pVertices[i + 2].x;
        vMirror.y = pVertices[i].y * 2.0f - pVertices[i + 2].y;
        vMirror.z = pVertices[i].z * 2.0f - pVertices[i + 2].z;
        TexCoord2f(pTexCoords[i + 2].X(), pTexCoords[i + 2].Y());
        Normal3f(pNormals[i + 2].X(), pNormals[i + 2].Y(), pNormals[i + 2].Z());
        Vertex3f(vMirror.x, vMirror.y, vMirror.z);
        TexCoord2f(pTexCoords[i].X(), pTexCoords[i].Y());
        Normal3f(pNormals[i].X(), pNormals[i].Y(), pNormals[i].Z());
        Vertex3f(pVertices[i].X(), pVertices[i].Y(), pVertices[i].Z());
    }
    End(-1);

    float fTotal = m_aTimes[m_nTail];
    vAxis = pVertices[1] - pVertices[0];
    vAxis /= magnitude(vAxis);

    List<Vector> aSplineA;
    List<Vector> aSplineB;
    List<Vector> aSplineC;
    List<Vector> aSplineD;
    // Smooth trails follow a cubic spline fitted through the recorded positions.
    if (bSmooth) {
        List<Vector> aPoints;
        List<float> aTimes(0);
        aPoints.SetSize(nCount);
        aTimes.SetSize(nCount);
        int nIndex = nHead;
        for (i = 0; i < aPoints.count; ++i) {
            aPoints[i] = m_aPositions[nIndex];
            aTimes[i] = m_aTimes[nIndex];
            if (--nIndex < 0) nIndex += HISTORY_SIZE;
        }
        FitSpline(nCount, aPoints.data, aTimes.data, 1, Vector(0, 0, 0), 1, Vector(0, 0, 0), &aSplineA, &aSplineB,
                  &aSplineC, &aSplineD);
    }

    Vector vCurrent = m_aPositions[nCurrent];
    Quaternion qCurrent = m_aRotations[nCurrent];
    float fPrevious = m_aTimes[nCurrent];
    short nSample = nNext;
    float fTime = m_aTimes[nCurrent];
    Vector2 aTexCoords[2];
    for (i = 0; i < 2; ++i) {
        for (int k = 0; k < 2; ++k) aTexCoords[i][k] = pTexCoords[i][k] + (pTexCoords[i + 2][k] - pTexCoords[i][k]) * fTime;
    }
    // First trail edge, stretched along the blade axis by age and moved into the part's space.
    float fInverse = 1.0f / fTotal;
    float fRatio = fTime * fInverse;
    for (i = 0; i < 2; ++i) {
        v = pVertices[i];
        v = v + vAxis * DotProduct(vAxis, v) * fRatio * (pNode->m_fScale - 1.0f);
        aPrevious[i] = RotatePoint(Rotate(m_aRotations[nCurrent], v) + m_aPositions[nCurrent] - vPos, -qRot);
    }

    // Step between recorded poses, emitting one quad per time step.
    for (int n = 0; n < nCount - 1; ++n) {
        float fStep = pNode->m_fStep / (m_aTimes[nSample] - fPrevious);
        float fBlend = (fTime - fPrevious) / (m_aTimes[nSample] - fPrevious);
        while (fBlend < 1.0f) {
            Vector2 aLast[2];
            aLast[0] = aTexCoords[0];
            aLast[1] = aTexCoords[1];
            if (bSmooth) {
                float fTime2 = fTime * fTime;
                float fTime3 = fTime * fTime2;
                vPoint = aSplineA.data[n] + aSplineB.data[n] * fTime + aSplineC.data[n] * fTime2 + aSplineD.data[n] * fTime3;
            } else {
                vPoint = vCurrent * (1.0f - fBlend) + m_aPositions[nSample] * fBlend;
            }
            qPoint = slerp(qCurrent, m_aRotations[nSample], fBlend);
            float fScale = fTime * fInverse;
            for (i = 0; i < 2; ++i) {
                for (int k = 0; k < 2; ++k) aTexCoords[i][k] = pTexCoords[i][k] + (pTexCoords[i + 2][k] - pTexCoords[i][k]) * fScale;
            }
            Begin(7);
            for (i = 0; i < 2; ++i) {
                Vector v;
                if (bForward) {
                    TexCoord2f(aLast[i].X(), aLast[i].Y());
                    Vertex3f(aPrevious[i].X(), aPrevious[i].Y(), aPrevious[i].Z());
                    TexCoord2f(aTexCoords[i].X(), aTexCoords[i].Y());
                    v = aEdge[i];
                    v = v + vAxis * DotProduct(vAxis, v) * fScale * (pNode->m_fScale - 1.0f);
                    v = RotatePoint(Rotate(qPoint, v) + vPoint - vPos, -qRot);
                    Vertex3f(v.x, v.y, v.z);
                } else {
                    TexCoord2f(aTexCoords[i].X(), aTexCoords[i].Y());
                    v = aEdge[i];
                    v = v + vAxis * DotProduct(vAxis, v) * fScale * (pNode->m_fScale - 1.0f);
                    v = Rotate(-qRot, Rotate(qPoint, v) + vPoint - vPos);
                    Vertex3f(v.x, v.y, v.z);
                    TexCoord2f(aLast[i].X(), aLast[i].Y());
                    Vertex3f(aPrevious[i].X(), aPrevious[i].Y(), aPrevious[i].Z());
                }
                aPrevious[i] = v;
            }
            End(-1);
            fTime += pNode->m_fStep;
            if (fTime > pNode->m_fMaxTime) break;
            fBlend += fStep;
        }
        fPrevious = m_aTimes[nSample];
        vCurrent = m_aPositions[nSample];
        qCurrent = m_aRotations[nSample];
        if (--nSample < 0) nSample += HISTORY_SIZE;
    }

    SetShaderMode(0x21, 0, 0, 0, 0, 0);
    SetRenderState(8, g_nFillMode);
    SetBlendFunc(0, 1);
    Enable(CAP_LIGHTING);
    Enable(CAP_CULL);
    SetDepthWrite(1);
    SetRenderState(59, 0xff);
}
