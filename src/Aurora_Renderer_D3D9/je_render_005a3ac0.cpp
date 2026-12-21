// Function: je_render_005a3ac0
// Address:  0x005a3ac0 (1405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T19:28:33.189Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3ac0
/*
 * Notes:
 * CAuroraNode::ComputeMeshBounds(GameVec3* pMin, GameVec3* pMax, float fScale) is a __thiscall recursive renderer method (vtable slot +0xac; this in ECX; ret 0xc; frame 0xb8) on the Jade Empire Aurora D3D9 node hierarchy. It gets the render object via vtable +0x54, rejects AnimMesh/BlendMesh nodes, TriMesh nodes with zero render flag at +0xec, and Dangly nodes without skin data at +0x128. For valid meshes it reads the world transform (vtable +0x0c), locks the vertex buffer with LockVertexBuffer(pVB, 0, 0, 0x10), and iterates face count (+0x40) over faces (+0x3c; 0x1c-byte CMeshFace, three int16 indices at +0x14). Each vertex position is read through pVerts + m_nVertStride(+0xb4)*idx + m_nPosOffset(+0xf0), scaled by fScale*m_fLocalScale(+0x24), rotated by qRot and translated by vPos, rotated by the conjugate of model root rotation (+0x84) about root position (+0x78), and folded into pMin/pMax via VectorMin/VectorMax (0x005c03c0/0x005c0420). It unlocks the buffer (0x005c8040) and recurses into m_ppChildren(+0x2c)/m_nNumChildren(+0x30) with the combined scale. GameVec3 and Quat are plain 12/16-byte structs; __forceinline Quat::Rotate uses the standard expanded quaternion rotation and early-returns u when w is +/-1, explaining the inlined fucompp/fnstsw comparison and x87 spill/reload pattern. The do-while loop and flattened sum parentheses are genuine VC7.1 codegen levers: arithmetic is identical but the scheduler orders the address adds and final x87 store/integer load differently.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator+(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

struct Quat {
    float w;
    GameVec3 v;

    Quat() { v.z = 0.0f; v.y = 0.0f; v.x = 0.0f; w = 1.0f; }
    Quat(float fw, float fx, float fy, float fz) : w(fw), v(fx, fy, fz) {}

    __forceinline GameVec3 Rotate(const GameVec3& u) const {
        if (w == 1.0f || w == -1.0f) {
            return u;
        }
        float xx = v.x * v.x;
        float yy = v.y * v.y;
        float zz = v.z * v.z;
        float xy = v.x * v.y;
        float xz = v.x * v.z;
        float xw = w * v.x;
        float yz = v.y * v.z;
        float yw = w * v.y;
        float zw = w * v.z;
        return GameVec3(
            ((xy - zw) * u.y - (yy + zz) * u.x + (yw + xz) * u.z) * 2.0f + u.x,
            ((yz - xw) * u.z - (xx + zz) * u.y + (xy + zw) * u.x) * 2.0f + u.y,
            ((yz + xw) * u.y - (xx + yy) * u.z + (xz - yw) * u.x) * 2.0f + u.z
        );
    }
};

extern "C" void* __cdecl LockVertexBuffer(void* pVB, int nOffset, int nSize, int nFlags);
extern "C" void __cdecl UnlockVertexBuffer(void* pVB);
extern "C" Quat __cdecl QuatConjugate(const Quat& q);
extern "C" GameVec3 __cdecl VectorMin(const GameVec3& a, const GameVec3& b);
extern "C" GameVec3 __cdecl VectorMax(const GameVec3& a, const GameVec3& b);

struct CMeshFace {
    uint8_t m_pad00[0x14];
    int16_t m_aVertIdx[3]; // +0x14
    uint16_t m_nPad1A;
}; // size 0x1c

struct CMeshBufferBase {
    uint8_t m_pad00[0x4c];
    uint8_t m_nBufferType; // +0x4c
};

struct CDXMeshBuffer : public CMeshBufferBase {
    uint8_t m_pad4D[0x63];
    void* m_pVB; // +0xb0
};

inline CDXMeshBuffer* AsDXMeshBuffer(CMeshBufferBase* p) {
    return ((p->m_nBufferType & 0x7f) == 2) ? (CDXMeshBuffer*)p : NULL;
}

struct CTriMeshData;
struct CSkinMeshData;
struct CNodeData {
    uint32_t m_nNodeType; // +0x00
    bool IsType(uint32_t uMask) const { return (m_nNodeType & uMask) == uMask; }
    CNodeData* AsAnimmesh() { if (IsType(0x821)) return this; return 0; }
    CNodeData* AsBlendmesh() { if (IsType(0x4021)) return this; return 0; }
    CTriMeshData* AsTriMesh() { if (((uint8_t)m_nNodeType & 0x21) == 0x21) return (CTriMeshData*)this; return 0; }
    CSkinMeshData* AsDangly() { if (IsType(0x221)) return (CSkinMeshData*)this; return 0; }
};

struct CTriMeshData : public CNodeData {
    uint32_t m_nPad04;
    CMeshBufferBase* m_pMeshBuffer; // +0x08
    uint8_t m_pad0C[0x30];
    CMeshFace* m_pFaces;            // +0x3c
    int m_nNumFaces;                // +0x40
    uint8_t m_pad44[0x70];
    int m_nVertStride;              // +0xb4
    uint8_t m_padB8[0x34];
    uint16_t m_nRenderFlag;         // +0xec
    uint16_t m_nPadEE;
    int m_nPosOffset;               // +0xf0
    inline float* GetVertPos(uint8_t* pVerts, int nIdx) { return (float*)(pVerts + m_nVertStride * nIdx + m_nPosOffset); }
};

struct CSkinMeshData : public CTriMeshData {
    uint8_t m_padF4[0x34];
    void* m_pSkinData; // +0x128
};

inline CTriMeshData* AsTriMeshData(CNodeData* p) {
    return (((uint8_t)p->m_nNodeType & 0x21) == 0x21) ? (CTriMeshData*)p : NULL;
}

inline CSkinMeshData* AsSkinMeshData(CNodeData* p) {
    return ((p->m_nNodeType & 0x221) == 0x221) ? (CSkinMeshData*)p : NULL;
}

struct CRenderModel {
    uint8_t m_pad00[0x78];
    GameVec3 m_vRootPos; // +0x78
    Quat m_qRootRot;     // +0x84
};

struct CRenderObject {
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void GetWorldTransform(GameVec3* pPos, Quat* pRot); // vtable +0x0c

    CNodeData* m_pNodeData; // +0x04
    uint8_t m_pad08[0x30];
    CRenderModel* m_pModel; // +0x38
};

class CAuroraNode {
public:
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual CRenderObject* GetRenderObject(); // vtable +0x54
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual void Stub25();
    virtual void Stub26();
    virtual void Stub27();
    virtual void Stub28();
    virtual void Stub29();
    virtual void Stub2A();
    virtual void ComputeMeshBounds(GameVec3* pMin, GameVec3* pMax, float fScale); // vtable +0xac

    uint8_t m_pad04[0x20];
    float m_fLocalScale;       // +0x24
    uint32_t m_nPad28;
    CAuroraNode** m_ppChildren;// +0x2c
    int m_nNumChildren;        // +0x30
};

void CAuroraNode::ComputeMeshBounds(GameVec3* pMin, GameVec3* pMax, float fScale) {
    CRenderObject* pObj = GetRenderObject();
    if (pObj != NULL) {
        if (pObj->m_pNodeData->AsAnimmesh() != NULL) {
            pObj = NULL;
        } else if (pObj->m_pNodeData->AsBlendmesh() != NULL) {
            pObj = NULL;
        } else if (!pObj->m_pNodeData->IsType(0x221) && pObj->m_pNodeData->AsTriMesh()->m_nRenderFlag == 0) {
            pObj = NULL;
        } else if (pObj->m_pNodeData->IsType(0x221) && pObj->m_pNodeData->AsDangly()->m_pSkinData == NULL) {
            pObj = NULL;
        }
    }

    float fCombinedScale = fScale * m_fLocalScale;
    if (pObj != NULL) {
        GameVec3 vPos;
        Quat qRot;
        pObj->GetWorldTransform(&vPos, &qRot);

        CTriMeshData* pMesh = pObj->m_pNodeData->AsTriMesh();
        void* pVB = AsDXMeshBuffer(pMesh->m_pMeshBuffer)->m_pVB;
        uint8_t* pVerts = (uint8_t*)LockVertexBuffer(pVB, 0, 0, 0x10);

        for (int nFace = 0; nFace < pMesh->m_nNumFaces; ++nFace) {
            int nVert = 0;
            do {
                int nVertIdx = pMesh->m_pFaces[nFace].m_aVertIdx[nVert];
                GameVec3 vVert;
                float* pPos = pMesh->GetVertPos(pVerts, nVertIdx);
                vVert.x = pPos[0];
                vVert.y = pPos[1];
                vVert.z = pPos[2];
                vVert = vVert * fCombinedScale;
                vVert = qRot.Rotate(vVert) + vPos;
                vVert = QuatConjugate(pObj->m_pModel->m_qRootRot).Rotate(vVert - pObj->m_pModel->m_vRootPos);
                *pMin = VectorMin(*pMin, vVert);
                *pMax = VectorMax(*pMax, vVert);
                ++nVert;
            } while (nVert < 3);
        }

        UnlockVertexBuffer(AsDXMeshBuffer(pMesh->m_pMeshBuffer)->m_pVB);
    }

    for (int i = 0; i < m_nNumChildren; ++i) {
        m_ppChildren[i]->ComputeMeshBounds(pMin, pMax, fCombinedScale);
    }
}
