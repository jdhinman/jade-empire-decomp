// Function: je_render_005b3e70
// Address:  0x005b3e70 (326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:22:23.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3e70
/*
 * Notes:
 * Role and Subsystem:
 * CAuroraMeshNode::CAuroraMeshNode (Aurora_Renderer_D3D9.cpp) constructs an Aurora scene-graph mesh/render node (node type 3), initializing its base node, five dynamic `CExoArrayList` buffers, three default-zeroed 3-component color vectors, and default rendering/material parameters.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CAuroraMeshNode*`) in ECX; `const char* pName` on stack (`ret 0x4`).
 * - `+0x00`: `uint32_t m_nNodeType` (set to `3`).
 * - `+0x3c`: `int32_t m_nMeshFlags` (0).
 * - `+0x40`, `+0x70`: `CExoArrayList` members zero-initialized inline (no initial `Allocate`).
 * - `+0x4c`, `+0x58`, `+0x64`: `CExoArrayList` members zero-initialized and calling `Allocate(0)`.
 * - `+0x7c..+0x94`: render/blend/shadow flags (`m_nRenderMode=5`, `m_nShadowFlag=0`, `m_nBlendMode=2`, `m_bCastShadow=1`, `m_bRender=1`, `m_bBeaming=1`, `m_bInheritColor=0`).
 * - `+0x98..+0xb8`: `m_vDiffuse`, `m_vAmbient`, `m_vSpecular` (3x 12-byte `Color3`, default-constructed to `(0.0f, 0.0f, 0.0f)`).
 * - `+0xbc..+0xd4`: `m_nTextureCount=0`, `m_fAlphaThreshold=-1.0f`, `m_fShininess=0.0f`, `m_fTransparencyHint=1.0f`, `m_fSelfIllumFactor=0.3f`, `m_fSpecularPower=1.0f`, `m_fFadeDistance=0.65f`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 5-state SEH unwind chain (`CAuroraNodeBase` + four `CExoArrayList` destructors). Default-constructing the three `Color3` members before the constructor body reproduces the exact scheduling of `mov ecx, [esp+0x10]` and `mov eax, 0x3f800000`, yielding an exact 78/78 instruction match.
 */

#include "je_common.h"

class CAuroraNodeBase {
public:
    uint32_t m_nNodeType;
    unsigned char m_pad04[0x38];

    CAuroraNodeBase(const char* pName);
    ~CAuroraNodeBase();
};

template <typename T>
class CExoArrayListNoAlloc {
public:
    T* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CExoArrayListNoAlloc() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }
    ~CExoArrayListNoAlloc();
};

class CExoArrayListInt {
public:
    int32_t* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CExoArrayListInt() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        Allocate(0);
    }
    ~CExoArrayListInt();
    void Allocate(int32_t nSize);
};

class CExoArrayListVec {
public:
    Vector3* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CExoArrayListVec() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        Allocate(0);
    }
    ~CExoArrayListVec();
    void Allocate(int32_t nSize);
};

class CAuroraMeshNode : public CAuroraNodeBase {
public:
    int32_t m_nMeshFlags;
    CExoArrayListNoAlloc<int32_t> m_aVertexIndices;
    CExoArrayListInt m_aFaceIndices;
    CExoArrayListInt m_aTexCoordIndices;
    CExoArrayListVec m_aPositions;
    CExoArrayListNoAlloc<int32_t> m_aBoneIndices;
    int32_t m_nRenderMode;
    int32_t m_nShadowFlag;
    int32_t m_nBlendMode;
    int32_t m_bCastShadow;
    int32_t m_bRender;
    int32_t m_bBeaming;
    int32_t m_bInheritColor;
    struct Color3 {
        float x, y, z;
        Color3() : x(0.0f), y(0.0f), z(0.0f) {}
    };
    Color3 m_vDiffuse;
    Color3 m_vAmbient;
    Color3 m_vSpecular;
    int32_t m_nTextureCount;
    float m_fAlphaThreshold;
    float m_fShininess;
    float m_fTransparencyHint;
    float m_fSelfIllumFactor;
    float m_fSpecularPower;
    float m_fFadeDistance;

    CAuroraMeshNode(const char* pName);
};

CAuroraMeshNode::CAuroraMeshNode(const char* pName)
    : CAuroraNodeBase(pName)
{
    m_nShadowFlag = 0;
    m_nMeshFlags = 0;
    m_bInheritColor = 0;
    m_nTextureCount = 0;
    m_fShininess = 0.0f;
    m_fTransparencyHint = 1.0f;
    m_fSpecularPower = 1.0f;
    m_bCastShadow = 1;
    m_bRender = 1;
    m_bBeaming = 1;
    m_nNodeType = 3;
    m_nBlendMode = 2;
    m_nRenderMode = 5;
    m_fAlphaThreshold = -1.0f;
    m_fSelfIllumFactor = 0.3f;
    m_fFadeDistance = 0.65f;
}
