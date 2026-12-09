// Function: je_render_005eb9c0
// Address:  0x005eb9c0 (981 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:43:51.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb9c0
/*
 * Notes:
 * CAuroraScene::CollectShadowCastersForLight (thiscall) collects static and dynamic shadow-casting render nodes affected by a given light source for the current frame.
 * 
 * Parameters:
 * - CAuroraLight* pLight: Light whose influence radius (m_fShadowRadius at +0x58 if > 0.0f, otherwise m_fRadius at +0x50) and world position (m_vWorldPos at +0x98) define the shadow volume.
 * - CRenderNodeArray* pOutStatic: Output dynamic array for static shadow casters (m_nShadowType == 1).
 * - CRenderNodeArray* pOutDynamic: Output dynamic array for non-static shadow casters (m_nShadowType != 1).
 * 
 * Algorithm and Struct Layout:
 * Iterates over two shadow caster buckets m_aShadowCasterLists[2] at CAuroraScene+0x408 (each a 12-byte pointer/count/alloc array) in reverse order. Each CRenderNode is filtered by: non-zero m_nShadowType (+0x12a), virtual HasFlag(0x8000000) (vtable +0x60), bit 2 of the uint16_t render-flags bitfield at m_pRenderFlags (+0x44) + 0x50, virtual GetAlpha() > 1e-6f (vtable +0x118), and (unless IsAlwaysVisible() returns true) m_fFade1F8 (+0x1f8) <= g_fMinShadowFade and m_fScale144 (+0x144) > 1e-6f. It then checks squared distance from node world position (+0x78) to light position against fRange^2. When g_pActiveCamera is non-null, it additionally rejects nodes beyond m_fMaxShadowDist (+0x428), queries GetWorldBounds (vtable +0x168), projects the node AABB downward along the light ray (clamping dzMax <= -1.0f and dzMin <= dzMax to form fRatio = dzMin / dzMax) to bound its cast shadow volume, and culls the expanded AABB against all active camera frustum planes (+0x2c8 / +0x2cc) via TestAABBPlane.
 * 
 * Compiler Codegen Notes:
 * Inlining m_fMaxShadowDist * m_fMaxShadowDist directly in the camera distance check avoids an extra spill/reload, and casting the 1-bit uint16_t bitfield at CNodeRenderFlags+0x50 to uint8_t before testing bit 0 prevents MSVC 7.1 from folding the shift-and-test into a single memory test, emitting mov dl, [ecx+0x50]; shr dl, 2; test dl, 1 and keeping exact scratch register phase across the loop.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct Plane4 {
    float a, b, c, d;
}; // size 0x10

extern "C" float __cdecl VectorLengthSq(const GameVec3& v);
extern "C" float __cdecl TestAABBPlane(const GameVec3* pMin, const GameVec3* pMax, const Plane4* pPlane);

extern float g_fMinShadowFade;

struct CActiveCamera {
    virtual ~CActiveCamera();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual GameVec3 GetWorldPos(); // vtable + 0x28

    uint8_t m_pad04[0x2c4];
    Plane4* m_pFrustumPlanes; // +0x2c8
    int m_nNumFrustumPlanes;  // +0x2cc
};

extern CActiveCamera* g_pActiveCamera;

struct CNodeRenderFlags {
    uint8_t m_pad00[0x50];
    uint16_t m_bFlag0 : 1;
    uint16_t m_bFlag1 : 1;
    uint16_t m_bCastShadow : 1;
    uint16_t m_nReserved : 13;

    uint8_t GetCastShadow() const {
        return (uint8_t)m_bCastShadow;
    }
};

struct CRenderNode {
    virtual ~CRenderNode();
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
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual bool HasFlag(uint32_t nFlag); // vtable + 0x60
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
    virtual void Stub2B();
    virtual void Stub2C();
    virtual void Stub2D();
    virtual void Stub2E();
    virtual void Stub2F();
    virtual void Stub30();
    virtual void Stub31();
    virtual void Stub32();
    virtual void Stub33();
    virtual void Stub34();
    virtual void Stub35();
    virtual void Stub36();
    virtual void Stub37();
    virtual void Stub38();
    virtual void Stub39();
    virtual void Stub3A();
    virtual void Stub3B();
    virtual void Stub3C();
    virtual void Stub3D();
    virtual void Stub3E();
    virtual void Stub3F();
    virtual void Stub40();
    virtual void Stub41();
    virtual void Stub42();
    virtual void Stub43();
    virtual void Stub44();
    virtual void Stub45();
    virtual float GetAlpha(); // vtable + 0x118
    virtual void Stub47();
    virtual void Stub48();
    virtual void Stub49();
    virtual void Stub4A();
    virtual void Stub4B();
    virtual void Stub4C();
    virtual void Stub4D();
    virtual void Stub4E();
    virtual void Stub4F();
    virtual void Stub50();
    virtual void Stub51();
    virtual void Stub52();
    virtual void Stub53();
    virtual void Stub54();
    virtual void Stub55();
    virtual void Stub56();
    virtual void Stub57();
    virtual void Stub58();
    virtual void Stub59();
    virtual void GetWorldBounds(GameVec3* pMin, GameVec3* pMax); // vtable + 0x168

    uint8_t m_pad04[0x40];
    CNodeRenderFlags* m_pRenderFlags; // +0x44
    uint8_t m_pad48[0x30];
    GameVec3 m_vPos;                  // +0x78
    uint8_t m_pad84[0xa6];
    uint16_t m_nShadowType;           // +0x12a
    uint8_t m_pad12C[0x18];
    float m_fScale144;                // +0x144
    uint8_t m_pad148[0xb0];
    float m_fFade1F8;                 // +0x1f8

    bool IsAlwaysVisible();
};

struct CRenderNodeArray {
    CRenderNode** m_pData; // +0x00
    int m_nCount;          // +0x04
    int m_nAlloc;          // +0x08

    void Reserve(int nNewAlloc);
    void Add(CRenderNode* pNode) {
        if (m_nCount == m_nAlloc) {
            Reserve(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nCount++] = pNode;
    }
}; // size 0x0c

struct CAuroraLight {
    uint8_t m_pad00[0x50];
    float m_fRadius;       // +0x50
    float m_fPad54;        // +0x54
    float m_fShadowRadius; // +0x58
    uint8_t m_pad5C[0x3c];
    GameVec3 m_vWorldPos;  // +0x98
};

class CAuroraScene {
public:
    uint8_t m_pad00[0x408];
    CRenderNodeArray m_aShadowCasterLists[2]; // +0x408
    uint8_t m_pad420[0x08];
    float m_fMaxShadowDist; // +0x428

    void CollectShadowCastersForLight(CAuroraLight* pLight, CRenderNodeArray* pOutStatic, CRenderNodeArray* pOutDynamic);
};

void CAuroraScene::CollectShadowCastersForLight(CAuroraLight* pLight, CRenderNodeArray* pOutStatic, CRenderNodeArray* pOutDynamic) {
    float fRange = pLight->m_fRadius;
    if (pLight->m_fShadowRadius > 0.0f) {
        fRange = pLight->m_fShadowRadius;
    }

    GameVec3 vMin(0.0f, 0.0f, 0.0f);
    GameVec3 vMax(0.0f, 0.0f, 0.0f);
    GameVec3 vDiff(0.0f, 0.0f, 0.0f);

    for (int nList = 0; nList < 2; ++nList) {
        CRenderNodeArray* pList = &m_aShadowCasterLists[nList];
        int i = pList->m_nCount;
        while (i != 0) {
            CRenderNode* pNode = pList->m_pData[--i];
            if (pNode->m_nShadowType == 0) {
                continue;
            }
            if (!pNode->HasFlag(0x8000000)) {
                continue;
            }
            if ((pNode->m_pRenderFlags->GetCastShadow() & 1) == 0) {
                continue;
            }
            if (pNode->GetAlpha() <= 1e-6f) {
                continue;
            }
            if (!pNode->IsAlwaysVisible()) {
                if (pNode->m_fFade1F8 > g_fMinShadowFade) {
                    continue;
                }
                if (pNode->m_fScale144 <= 1e-6f) {
                    continue;
                }
            }

            vDiff = pNode->m_vPos - pLight->m_vWorldPos;
            if (VectorLengthSq(vDiff) >= fRange * fRange) {
                continue;
            }

            if (g_pActiveCamera != NULL) {
                if (VectorLengthSq(g_pActiveCamera->GetWorldPos() - pNode->m_vPos) >= m_fMaxShadowDist * m_fMaxShadowDist) {
                    continue;
                }

                pNode->GetWorldBounds(&vMin, &vMax);
                float fDzMax = vMax.z - pLight->m_vWorldPos.z;
                float fDzMin = vMin.z - pLight->m_vWorldPos.z;
                if (!(fDzMax < -1.0f)) {
                    fDzMax = -1.0f;
                }
                if (!(fDzMin < fDzMax)) {
                    fDzMin = fDzMax;
                }
                float fRatio = fDzMin / fDzMax;

                if (pLight->m_vWorldPos.x > vMin.x) {
                    vMin.x = (vMin.x - pLight->m_vWorldPos.x) * fRatio + pLight->m_vWorldPos.x;
                }
                if (pLight->m_vWorldPos.x < vMax.x) {
                    vMax.x = (vMax.x - pLight->m_vWorldPos.x) * fRatio + pLight->m_vWorldPos.x;
                }
                if (pLight->m_vWorldPos.y > vMin.y) {
                    vMin.y = (vMin.y - pLight->m_vWorldPos.y) * fRatio + pLight->m_vWorldPos.y;
                }
                if (pLight->m_vWorldPos.y < vMax.y) {
                    vMax.y = (vMax.y - pLight->m_vWorldPos.y) * fRatio + pLight->m_vWorldPos.y;
                }

                bool bCulled = false;
                for (int p = 0; p < g_pActiveCamera->m_nNumFrustumPlanes; ++p) {
                    if (TestAABBPlane(&vMin, &vMax, &g_pActiveCamera->m_pFrustumPlanes[p]) > 0.0f) {
                        bCulled = true;
                        break;
                    }
                }
                if (bCulled) {
                    continue;
                }
            }

            if (pNode->m_nShadowType == 1) {
                pOutStatic->Add(pNode);
            } else {
                pOutDynamic->Add(pNode);
            }
        }
    }
}
