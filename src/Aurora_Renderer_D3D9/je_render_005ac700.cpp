// Function: je_render_005ac700
// Address:  0x005ac700 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:57:05.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac700
/*
 * Notes:
 * CAuroraLightNode::CAuroraLightNode (0x005ac700, 248 bytes) constructs a derived Aurora renderer light/emitter scene node (size 0x80 bytes) from a CNodeData descriptor. It first runs the inline CAuroraNodeBase constructor (setting position to (0,0,0), quaternion to (1,0,0,0), scale to 1.0f, zeroing auxiliary fields, and incrementing g_nBaseNodeCount), installs the derived vtable, default-constructs three CVector3 members at +0x44, +0x50, and +0x5c, and initializes m_fField6C = 1.0f, m_bField68 = 1, and zeroed state fields at +0x70, +0x74, +0x7c. Using branchless type-check helpers, it checks if pData->m_pOwner (+0x08) has (m_nFlags4C & 0x7f) == 2 and if so copies m_bField52 into m_bField68, increments g_nLightNodeCount, then checks (pData->m_nType00 & 0x21) == 0x21 to access the name string at +0x78 and resolve it through LookupResource (0x0059cd00) into m_pField78 when non-empty. Modders authoring custom light nodes must ensure node type bitmask 0x21 is set before populating the +0x78 resource name.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

extern int32_t g_nBaseNodeCount;
extern int32_t g_nLightNodeCount;

void* LookupResource(const char* szName);

struct CNodeOwner {
    char m_pad0[0x4c];
    uint8_t m_nFlags4C;
    char m_pad1[0x5];
    uint8_t m_bField52;

    CNodeOwner* AsType2() {
        return ((m_nFlags4C & 0x7f) == 2) ? this : 0;
    }
};

struct CNodeData {
    uint8_t m_nType00;
    char m_pad0[7];
    CNodeOwner* m_pOwner;
    char m_pad1[0x6c];
    char m_szName[32];

    CNodeData* AsType21() {
        return ((m_nType00 & 0x21) == 0x21) ? this : 0;
    }
};

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuat {
    float w, x, y, z;
    CQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct CAuroraNodeBase {
    virtual ~CAuroraNodeBase();

    CNodeData* m_pData;
    CVector3 m_vPos;
    CQuat m_qRot;
    float m_fScale;
    uint8_t m_bFlag28;
    uint8_t m_pad29[3];
    int32_t m_nField2C;
    int32_t m_nField30;
    int32_t m_nField34;
    int32_t m_nField38;
    int32_t m_nField3C;
    int32_t m_nField40;

    CAuroraNodeBase(CNodeData* pData) {
        m_nField30 = 0;
        m_nField2C = 0;
        m_pData = pData;
        m_fScale = 1.0f;
        m_bFlag28 = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3C = 0;
        m_nField40 = 0;
        ++g_nBaseNodeCount;
    }
};

struct CAuroraLightNode : public CAuroraNodeBase {
    CVector3 m_vField44;
    CVector3 m_vField50;
    CVector3 m_vField5C;
    uint8_t m_bField68;
    uint8_t m_pad69[3];
    float m_fField6C;
    int32_t m_nField70;
    int32_t m_nField74;
    void* m_pField78;
    int32_t m_nField7C;

    CAuroraLightNode(CNodeData* pData);
};

CAuroraLightNode::CAuroraLightNode(CNodeData* pData)
    : CAuroraNodeBase(pData) {
    m_fField6C = 1.0f;
    m_nField7C = 0;
    m_nField70 = 0;
    m_bField68 = 1;
    m_nField74 = 0;

    CNodeOwner* pOwner = pData->m_pOwner->AsType2();
    if (pOwner != 0) {
        m_bField68 = pOwner->m_bField52;
    }
    ++g_nLightNodeCount;

    CNodeData* pTyped = pData->AsType21();
    if (pTyped->m_szName[0] != 0) {
        m_pField78 = LookupResource(pTyped->m_szName);
    } else {
        m_pField78 = 0;
    }
}
