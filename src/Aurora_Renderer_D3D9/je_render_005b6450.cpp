// Function: je_render_005b6450
// Address:  0x005b6450 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:29:21.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6450
/*
 * Notes:
 * CAuroraDynamicNode::CAuroraDynamicNode constructs a dynamic Aurora D3D9 scene node (type 2), initializing its base node, three CExoArrayList buffers, default bounding box and scalar parameters, registering the node with the renderer, and allocating its render resource handle.
 * 
 * Parameters & Key Offsets:
 * - this (ECX, CAuroraDynamicNode*): inherits CAuroraSceneNodeBase (0x58 B; +0x00/+0x04 callback pointers, +0x4c m_nNodeType=2, +0x50 m_nFlags=0, +0x52 m_bActive=1, +0x54 m_nField54=0).
 * - Derived members: +0x58 m_array58 (CExoArrayList, EH state 1), +0x64 m_nField64=0, +0x68 m_vBoundMin (-5, -5, -1), +0x74 m_vBoundMax (5, 5, 10), +0x80 m_fRadius=7.0f, +0x84 m_nPriority=1, +0x88 m_fIntensity=1.0f, +0x8c m_bFlag8C=0, +0xb0 m_nResourceHandle, +0xb4..+0xbc zeroed fields, +0xc0 m_arrayC0 (EH state 2), +0xcc m_bFlagCC=0, +0xd0 m_arrayD0(0) (EH state 3).
 * - nArg (arg1, ret 0x4): forwarded to CAuroraSceneNodeBase(nArg).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs base class and member arrays (calling m_arrayD0.Allocate(0)) and default-zeroes m_vBoundMin/m_vBoundMax.
 * 2. Assigns scalar defaults, sets m_vBoundMin/m_vBoundMax, sets m_nPriority=1, and calls RegisterDynamicNode(this).
 * 3. Installs function pointers at +0x00 and +0x04, initializes m_nResourceHandle = -1, allocates the render resource via AllocateRenderResource(0, 1, 2, 0, &m_nResourceHandle), and resets trailing fields and m_arrayC0.m_nNumElements.
 * 
 * Codegen: Placing m_vBoundMin/m_vBoundMax assignments after m_fIntensity and before m_nPriority reproduces the exact scheduling of mov [esi+0x7c], eax right before m_nPriority = 1.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    CExoArrayList() {
        m_nNumElements = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    CExoArrayList(int nInitialSize) {
        m_nNumElements = 0;
        m_nArraySize = 0;
        m_pElements = 0;
        Allocate(nInitialSize);
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nSize);
};

void RenderNodeCallbackA();
void RenderNodeCallbackB();

class CAuroraSceneNodeBase {
public:
    void (*m_pfnCallbackA)();
    void (*m_pfnCallbackB)();
    unsigned char m_pad08[0x44];
    unsigned char m_nNodeType;
    unsigned char m_pad4D[0x03];
    unsigned short m_nFlags;
    unsigned char m_bActive;
    unsigned char m_pad53;
    int m_nField54;

    CAuroraSceneNodeBase(int nArg);
    ~CAuroraSceneNodeBase();
};

class CAuroraDynamicNode;
void RegisterDynamicNode(CAuroraDynamicNode* pNode);
int AllocateRenderResource(int nArg0, int nArg1, int nArg2, int nArg3, int* pOutHandle);

class CAuroraDynamicNode : public CAuroraSceneNodeBase {
public:
    CExoArrayList<void*> m_array58;
    int m_nField64;
    CVector m_vBoundMin;
    CVector m_vBoundMax;
    float m_fRadius;
    int m_nPriority;
    float m_fIntensity;
    unsigned char m_bFlag8C;
    unsigned char m_pad8D[0x23];
    int m_nResourceHandle;
    int m_nFieldB4;
    int m_nFieldB8;
    int m_nFieldBC;
    CExoArrayList<void*> m_arrayC0;
    unsigned char m_bFlagCC;
    unsigned char m_padCD[0x03];
    CExoArrayList<void*> m_arrayD0;

    CAuroraDynamicNode(int nArg);
};

CAuroraDynamicNode::CAuroraDynamicNode(int nArg)
    : CAuroraSceneNodeBase(nArg),
      m_arrayD0(0)
{
    m_nNodeType = 2;
    m_nField64 = 0;
    m_nFlags = 0;
    m_bActive = 1;
    m_fRadius = 7.0f;
    m_nField54 = 0;
    m_fIntensity = 1.0f;
    m_vBoundMin = CVector(-5.0f, -5.0f, -1.0f);
    m_vBoundMax = CVector(5.0f, 5.0f, 10.0f);
    m_nPriority = 1;

    RegisterDynamicNode(this);

    m_bFlag8C = 0;
    m_pfnCallbackA = RenderNodeCallbackA;
    m_pfnCallbackB = RenderNodeCallbackB;
    m_nResourceHandle = -1;
    m_nResourceHandle = AllocateRenderResource(0, 1, 2, 0, &m_nResourceHandle);

    m_nFieldB4 = 0;
    m_nFieldB8 = 0;
    m_nFieldBC = 0;
    m_arrayC0.m_nNumElements = 0;
    m_bFlagCC = 0;
}
