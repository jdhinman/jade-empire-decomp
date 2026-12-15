// Function: je_render_005b4100
// Address:  0x005b4100 (347 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:59:06.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4100
/*
 * Notes:
 * CAuroraTrimeshNode::CAuroraTrimeshNode (VA 0x005B4100, 347 bytes) constructs an Aurora Engine trimesh scene-graph node derived from CAuroraNode.
 * 
 * Parameters and object layout:
 * - this (ECX): CAuroraTrimeshNode (size >= 0x120 bytes):
 *   - +0x00: uint32_t m_nNodeType (set to 0x21 = NODE_TYPE_TRIMESH)
 *   - +0x3C: CAuroraArray m_aChildren (12-byte dynamic array: m_pElements, m_nNum, m_nArraySize, initialized via Allocate(0))
 *   - +0x48, +0x54, +0x64, +0x100: four CMeshVec3 members (m_vBMin, m_vBMax, m_vAverage, m_vSelfIllum), default-constructed to (0, 0, 0)
 *   - +0x74: uint16_t m_nMaterialFlags (0x10), +0x76: m_nLightFlags (0), +0x78: uint8_t m_bShadow (0)
 *   - +0xA0: m_nMeshHandle (-1), +0xA4: m_nPrimitiveType (3), +0xB4: m_nPrimaryTexId (-1)
 *   - +0xBC..+0xE8: int32_t m_aTexSlotIds[12] (all initialized to -1)
 *   - +0xEC..+0xEE: uint16_t m_nVertexCount / m_nFaceCount (0)
 *   - +0xF8: m_nShaderId (-1), +0x10C: float m_fAlpha (1.0f / 0x3F800000)
 * - Stack arg (ret 0x4): const char* pszName forwarded to base CAuroraNode(pszName).
 * 
 * Initialization and EH behavior:
 * 1. Constructs base CAuroraNode(pszName) and sets EH state 0 so ~CAuroraNode() runs if m_aChildren.Allocate(0) throws.
 * 2. Default-constructs the four CMeshVec3 members to zero before the constructor body.
 * 3. Initializes texture/mesh/shader handles to -1, clears buffer pointers/counts/flags to 0, and sets defaults (node type 0x21, primitive type 3, alpha 1.0f, material flags 0x10).
 * 4. Restores FS:[0] and returns this in EAX.
 * 
 * Codegen note: Default-constructing the four CMeshVec3 members emits their 12 zero stores immediately after Allocate(0) and before the -1 stores, matching MSVC 7.1's exact 77-instruction schedule.
 */

class CAuroraNode {
public:
    CAuroraNode(const char* pszName);
    ~CAuroraNode();

    uint32_t m_nNodeType;
    unsigned char m_pad04[0x38];
};

class CAuroraArray {
public:
    CAuroraArray(int32_t nInitialSize) {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
        Allocate(nInitialSize);
    }

    void Allocate(int32_t nSize);

    void** m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;
};

struct CMeshVec3 {
    CMeshVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class CAuroraTrimeshNode : public CAuroraNode {
public:
    CAuroraTrimeshNode(const char* pszName);

    CAuroraArray m_aChildren;
    CMeshVec3 m_vBMin;
    CMeshVec3 m_vBMax;
    int32_t m_nRadius;
    CMeshVec3 m_vAverage;
    int32_t m_nRenderFlags;
    uint16_t m_nMaterialFlags;
    uint16_t m_nLightFlags;
    uint8_t m_bShadow;
    unsigned char m_pad79[0x1F];
    int32_t m_pVertexData;
    int32_t m_pFaceData;
    int32_t m_nMeshHandle;
    int32_t m_nPrimitiveType;
    int32_t m_pIndexBuffer;
    unsigned char m_padAC[0x08];
    int32_t m_nPrimaryTexId;
    int32_t m_nTextureFlags;
    int32_t m_aTexSlotIds[12];
    uint16_t m_nVertexCount;
    uint16_t m_nFaceCount;
    int32_t m_pVertexBuffer;
    int32_t m_pNormalBuffer;
    int32_t m_nShaderId;
    int32_t m_nSkinFlags;
    CMeshVec3 m_vSelfIllum;
    float m_fAlpha;
    int32_t m_pBoneMap;
    int32_t m_pMorphData;
    int32_t m_pAnimData;
    int32_t m_pUserData;
};

CAuroraTrimeshNode::CAuroraTrimeshNode(const char* pszName)
    : CAuroraNode(pszName)
    , m_aChildren(0)
{
    m_nPrimaryTexId = -1;
    m_aTexSlotIds[0] = -1;
    m_aTexSlotIds[1] = -1;
    m_aTexSlotIds[2] = -1;
    m_aTexSlotIds[3] = -1;
    m_aTexSlotIds[4] = -1;
    m_aTexSlotIds[5] = -1;
    m_aTexSlotIds[6] = -1;
    m_aTexSlotIds[7] = -1;
    m_aTexSlotIds[8] = -1;
    m_aTexSlotIds[9] = -1;
    m_aTexSlotIds[10] = -1;
    m_aTexSlotIds[11] = -1;
    m_nMeshHandle = -1;
    m_nShaderId = -1;

    m_nTextureFlags = 0;
    m_nRenderFlags = 0;
    m_nLightFlags = 0;
    m_bShadow = 0;
    m_nVertexCount = 0;
    m_nFaceCount = 0;
    m_nRadius = 0;
    m_pVertexData = 0;
    m_pFaceData = 0;
    m_pIndexBuffer = 0;
    m_pVertexBuffer = 0;
    m_pNormalBuffer = 0;
    m_pBoneMap = 0;
    m_nSkinFlags = 0;
    m_pMorphData = 0;
    m_pAnimData = 0;
    m_pUserData = 0;

    m_nNodeType = 0x21;
    m_nPrimitiveType = 3;
    m_fAlpha = 1.0f;
    m_nMaterialFlags = 0x10;
}
