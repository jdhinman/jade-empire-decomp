// Function: je_render_00604550
// Address:  0x00604550 (1531 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:07:43.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00604550
/*
 * Notes:
 * CDanglyMeshNode::ApplyWindAndGravity (thiscall, void) computes per-vertex gravity and wind forces for a dangly cloth/hair mesh node during the renderer simulation pass.
 * 
 * Algorithm and Struct Layout:
 * Clamps the global frame step g_fFrameDeltaTime to a minimum of 1/30 s (0.033333335f). Queries the node's world position and orientation via virtual GetWorldTransform (vtable +0x0c) into local GameVec3/Quat temporaries. Samples the scene wind system at g_pSceneManager->m_pWindSystem (+0x444) via SampleWind(vWorldPos, fDt, 0), divides by fDt to obtain wind velocity, scales by 3.5f, computes its magnitude via VectorMagnitude, and normalizes vWindForce when non-zero.
 * 
 * Next, it loads CDanglyMeshData* pMesh from this+0x04 and computes fWindScale = fWindMag * pMesh->m_fWindPower (+0x170). Over all int16_t pMesh->m_nNumVerts (+0xec) vertices, it initializes pMesh->m_pForces[i] (+0x184) to pMesh->m_vGravity (+0x124), scaled by m_pModel (+0x38)->m_pGravityInfo (+0x24c)->m_fGravityScale (+0x48) whenever a gravity override object is attached. It then reads each vertex normal from m_pVertNormals[i] (this+0x84) and adds vNormal * (VectorDot(vNormal, vWindForce) * fWindScale) into pMesh->m_pForces[i].
 * 
 * Compiler Codegen Notes:
 * With the clean per-vertex loop over int16_t m_nNumVerts, MSVC 7.1 /O2 automatically 4x-unrolls the loop body (L96..L380) with a scalar cleanup tail (L382..L459), reproducing all 458 instructions and the exact 0x60 stack frame. Defining Quat() with z,y,x,w initialization order and inline VectorDot(z, y, x) reproduces the exact x87 and store scheduling.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3& operator+=(const GameVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

inline float VectorDot(const GameVec3& a, const GameVec3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

extern "C" GameVec3 __cdecl operator/(const GameVec3& v, float s);
extern "C" float __cdecl VectorMagnitude(const GameVec3& v);

struct Quat {
    float w;
    float x;
    float y;
    float z;

    Quat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct CWindSystem {
    GameVec3 SampleWind(const GameVec3& vPos, float fDt, int nFlag);
};

struct CSceneManager {
    uint8_t m_pad00[0x444];
    CWindSystem* m_pWindSystem; // +0x444
};

extern CSceneManager* g_pSceneManager;
extern float g_fFrameDeltaTime;

struct CGravityInfo {
    uint8_t m_pad00[0x48];
    float m_fGravityScale; // +0x48
};

struct CModelOwner {
    uint8_t m_pad00[0x24c];
    CGravityInfo* m_pGravityInfo; // +0x24c
};

struct CDanglyMeshData {
    uint8_t m_pad00[0xec];
    int16_t m_nNumVerts;      // +0xec
    uint8_t m_padEE[0x36];
    GameVec3 m_vGravity;      // +0x124
    uint8_t m_pad130[0x40];
    float m_fWindPower;       // +0x170
    uint8_t m_pad174[0x10];
    GameVec3* m_pForces;      // +0x184
};

class CDanglyMeshNode {
public:
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void GetWorldTransform(GameVec3* pPos, Quat* pRot); // vtable +0x0c

    CDanglyMeshData* m_pMeshData; // +0x04
    uint8_t m_pad08[0x30];
    CModelOwner* m_pModel;        // +0x38
    uint8_t m_pad3C[0x48];
    GameVec3* m_pVertNormals;     // +0x84

    void ApplyWindAndGravity();
};

void CDanglyMeshNode::ApplyWindAndGravity() {
    float fDt = (g_fFrameDeltaTime > 0.033333335f) ? g_fFrameDeltaTime : 0.033333335f;

    CSceneManager* pScene = g_pSceneManager;
    GameVec3 vWorldPos(0.0f, 0.0f, 0.0f);
    Quat qWorldRot;
    GetWorldTransform(&vWorldPos, &qWorldRot);

    GameVec3 vWindForce = (pScene->m_pWindSystem->SampleWind(vWorldPos, fDt, 0) / fDt) * 3.5f;
    float fWindMag = VectorMagnitude(vWindForce);
    if (fWindMag != 0.0f) {
        vWindForce = vWindForce / fWindMag;
    }

    CDanglyMeshData* pMesh = m_pMeshData;
    float fWindScale = fWindMag * pMesh->m_fWindPower;
    int nNumVerts = pMesh->m_nNumVerts;
    for (int i = 0; i < nNumVerts; ++i) {
        if (m_pModel->m_pGravityInfo != NULL) {
            pMesh->m_pForces[i] = pMesh->m_vGravity * m_pModel->m_pGravityInfo->m_fGravityScale;
        } else {
            pMesh->m_pForces[i] = pMesh->m_vGravity;
        }
        GameVec3 vNormal = m_pVertNormals[i];
        pMesh->m_pForces[i] += vNormal * (VectorDot(vNormal, vWindForce) * fWindScale);
    }
}
