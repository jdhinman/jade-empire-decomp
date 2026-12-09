// Function: je_res_0064c360
// Address:  0x0064c360 (1869 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:13:26.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064c360
/*
 * Notes:
 * Subsystem & Role:
 * Renderer / D3D9 vertex-shader lighting setup (`CLightManager::UploadShaderLightConstants`, `je_res_0064c360`). Uploads the current renderable object's world transform matrix, world position, and up to `nMaxLights` active scene light descriptors into descending Direct3D 9 vertex-shader constant registers (`c92` / `0x5c` downward, plus `c15` / `0x0f`) via `IDirect3DDevice9::SetVertexShaderConstantF` (vtable `+0x178`).
 * 
 * Parameters & Struct Offsets:
 * - `this` (`CLightManager*`, `ebp`): contains three consecutive 12-byte `CExoArrayList` tables: `m_apLights` (`+0x48`, `CLightNode**` + `num` at `+0x4c`), `m_afLightIntensities` (`+0x54`, per-light scalar intensity), and `m_abLightActive` (`+0x60`, active flag byte per light).
 * - `nMaxLights` (`[esp+0x110]`): maximum number of light slots to upload (each light consumes 5 contiguous float4 registers).
 * - `nUnused` (`[esp+0x114]`): unused parameter preserved in the 12-byte `__thiscall` stack cleanup (`ret 0xc`).
 * - `bTransformToObjectSpace` (`[esp+0x118]`): when non-zero, light world positions are transformed into the active render object's local space using the inverse orientation quaternion.
 * - Globals: `g_pCurrentRenderObj` (`CSceneObject*` with `m_vPos` at `+0x7c` and `m_qOrientation` at `+0x88`) and `g_pD3DDevice` (`IDirect3DDevice9*`).
 * - `CLightNode`: `m_vColor` (`+0x44`), `m_fRadius` (`+0x50`), `m_bIsDiffuseType` (`+0x70`), and `m_vWorldPos` (`+0x98`).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs immediately if `g_pCurrentRenderObj == NULL`.
 * 2. Converts `g_pCurrentRenderObj->m_qOrientation` to a 3x3 matrix via `CQuaternion::ToMatrix` and uploads the transposed 4x3 world matrix rows + translation into registers `0x5c`, `0x5b`, `0x5a`, `[0,0,0,1]` into `0x59`, `[1,1,1,0]` into `0x0f`, and `[m_vPos, 1]` into `0x58`.
 * 3. Iterates `i = 0 .. m_apLights.num - 1` starting at register `0x57`, stopping early as soon as `nUploaded >= nMaxLights`. For each active light, scales `m_vColor * m_afLightIntensities[i]` into either `vColorA` (if `m_bIsDiffuseType != 0`) or `vColorB` (otherwise), transforms `m_vWorldPos` into object space via `(*QuaternionConjugate(&qInv, &m_qOrientation)) * (m_vWorldPos - m_vPos)` if requested, and uploads 5 float4 registers: position (`w=0`), `vColorA` (`w=1`), `vColorB` (`w=1`), `[0,0,0,1]`, and quadratic attenuation `[1, 0, 9 / (2 * r * r), 1]`.
 * 4. Pads any remaining slots (`nUploaded < nMaxLights`) with 5 default zero/disabled light registers (`[0,0,0,0]`, three `[0,0,0,1]`, and `[1,1,1,1]`).
 * 
 * Edge Cases & Codegen Details:
 * - `operator*(const CQuaternion&, const CVector&)` short-circuits identity rotations (`q.w == 1.0f || q.w == -1.0f`), which MSVC 7.1 lowers to direct integer bit comparisons (`cmp DWORD PTR [eax], 0x3f800000` / `0xbf800000`).
 * - Returning an anonymous `CVector(...)` temporary from the free `operator*` with `vLocalPos` declared in function scope reproduces the exact 252-byte (`0xfc`) stack frame, exact slot packing, and exact `mov ecx/eax/edx` load schedule.
 * - Note that `9.0f / (2.0f * r * r)` assumes active lights have non-zero radius `m_fRadius`.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }
};

struct CMatrix3x3 {
    float m[3][3];
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    void ToMatrix(CMatrix3x3* pOut);

};

__forceinline CVector operator*(const CQuaternion& q, const CVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float xw = q.x * q.w;
    float yz = q.z * q.y;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVector(
        ((yw + xz) * v.z - (zz + yy) * v.x + (xy - zw) * v.y) * 2.0f + v.x,
        ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f + v.y,
        ((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) * 2.0f + v.z
    );
}

template <class T>
struct CExoArrayList {
    T* element;
    int num;
    int array_size;

    T& operator[](int i) { return element[i]; }
};

struct CSceneObject {
    int m_pad00[31];
    CVector m_vPos;           // +0x7c
    CQuaternion m_qOrientation; // +0x88
};

struct CLightNode {
    int m_pad00[17];
    CVector m_vColor;         // +0x44
    float m_fRadius;          // +0x50
    int m_pad54[7];
    int m_bIsDiffuseType;     // +0x70
    int m_pad74[9];
    CVector m_vWorldPos;      // +0x98
};

class IDirect3DDevice9 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0;
    virtual int __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) = 0;
};

extern CSceneObject* g_pCurrentRenderObj;
extern IDirect3DDevice9* g_pD3DDevice;

static inline void UploadShaderConst(unsigned int nReg, float x, float y, float z, float w) {
    float aConst[4];
    aConst[0] = x;
    aConst[1] = y;
    aConst[2] = z;
    aConst[3] = w;
    g_pD3DDevice->SetVertexShaderConstantF(nReg, aConst, 1);
}

class CLightManager {
public:
    int m_pad00[18];
    CExoArrayList<CLightNode*> m_apLights;       // +0x48
    CExoArrayList<float> m_afLightIntensities;   // +0x54
    CExoArrayList<unsigned char> m_abLightActive;// +0x60

    void UploadShaderLightConstants(int nMaxLights, int nUnused, bool bTransformToObjectSpace);
};
CQuaternion* QuaternionConjugate(CQuaternion* pOut, const CQuaternion* pIn);
void CLightManager::UploadShaderLightConstants(int nMaxLights, int nUnused, bool bTransformToObjectSpace) {
    if (!g_pCurrentRenderObj) {
        return;
    }

    CMatrix3x3 mat;
    g_pCurrentRenderObj->m_qOrientation.ToMatrix(&mat);
    CVector vObjPos = g_pCurrentRenderObj->m_vPos;
    CVector vLocalPos;

    UploadShaderConst(0x5c, mat.m[0][0], mat.m[1][0], mat.m[2][0], vObjPos.x);
    UploadShaderConst(0x5b, mat.m[0][1], mat.m[1][1], mat.m[2][1], vObjPos.y);
    UploadShaderConst(0x5a, mat.m[0][2], mat.m[1][2], mat.m[2][2], vObjPos.z);
    UploadShaderConst(0x59, 0.0f, 0.0f, 0.0f, 1.0f);
    UploadShaderConst(0x0f, 1.0f, 1.0f, 1.0f, 0.0f);
    UploadShaderConst(0x58, g_pCurrentRenderObj->m_vPos.x, g_pCurrentRenderObj->m_vPos.y, g_pCurrentRenderObj->m_vPos.z, 1.0f);

    int nUploaded = 0;
    unsigned int nReg = 0x57;

    for (int i = 0; i < m_apLights.num; ++i) {
        if (nUploaded >= nMaxLights) {
            return;
        }
        if (m_abLightActive[i]) {
            ++nUploaded;
            float fIntensity = m_afLightIntensities[i];
            CVector vColorA(0.0f, 0.0f, 0.0f);
            CVector vColorB(0.0f, 0.0f, 0.0f);
            if (m_apLights[i]->m_bIsDiffuseType) {
                vColorA = m_apLights[i]->m_vColor * fIntensity;
            } else {
                vColorB = m_apLights[i]->m_vColor * fIntensity;
            }

            if (bTransformToObjectSpace) {
                CVector vRelPos = m_apLights[i]->m_vWorldPos - g_pCurrentRenderObj->m_vPos;
                CQuaternion qInv;
                vLocalPos = (*QuaternionConjugate(&qInv, &g_pCurrentRenderObj->m_qOrientation)) * vRelPos;
                UploadShaderConst(nReg, vLocalPos.x, vLocalPos.y, vLocalPos.z, 0.0f);
            } else {
                UploadShaderConst(nReg, m_apLights[i]->m_vWorldPos.x, m_apLights[i]->m_vWorldPos.y, m_apLights[i]->m_vWorldPos.z, 0.0f);
            }

            --nReg;
            UploadShaderConst(nReg, vColorA.x, vColorA.y, vColorA.z, 1.0f);
            --nReg;
            UploadShaderConst(nReg, vColorB.x, vColorB.y, vColorB.z, 1.0f);
            --nReg;
            UploadShaderConst(nReg, 0.0f, 0.0f, 0.0f, 1.0f);
            --nReg;
            float fRadius = m_apLights[i]->m_fRadius;
            UploadShaderConst(nReg, 1.0f, 0.0f, 9.0f / (2.0f * fRadius * fRadius), 1.0f);
            --nReg;
        }
    }

    for (; nUploaded < nMaxLights; ++nUploaded) {
        UploadShaderConst(nReg, 0.0f, 0.0f, 0.0f, 0.0f);
        --nReg;
        UploadShaderConst(nReg, 0.0f, 0.0f, 0.0f, 1.0f);
        --nReg;
        UploadShaderConst(nReg, 0.0f, 0.0f, 0.0f, 1.0f);
        --nReg;
        UploadShaderConst(nReg, 0.0f, 0.0f, 0.0f, 1.0f);
        --nReg;
        UploadShaderConst(nReg, 1.0f, 1.0f, 1.0f, 1.0f);
        --nReg;
    }
}
