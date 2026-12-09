// Function: je_render_005b2570
// Address:  0x005b2570 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:19:41.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2570
/*
 * Notes:
 * CRenderMeshDerived::~CRenderMeshDerived is a virtual destructor for a render-mesh object. It frees three heap buffers owned at offsets 0x80/0x84/0x88 with delete[], then reads the owning world object at +0x04, its current CNode at +0x08, and the cached texture handle at +0xb8. The node type byte at 0x4c is masked with 0x7f and compared to 2: c2 emits the branchless select mask (sub dl,2 / neg / sbb / not) and ANDs it with the node pointer. The destructor compares the cached texture with the typed node's sub-object texture at +0xb4/+0x04; when equal it clears the owner flag at 0x1a0 instead of releasing the texture, otherwise it calls ReleaseTexture. The EH states unwind the two CSimpleArray members at 0x8c and 0x98, then the base-class destructor runs. Keeping the select inline in the address expression reproduces c2's mask-as-destination register choice.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

extern void ReleaseTexture(void* pTex);

struct CSubB4 {
    uint32_t m_pad00;
    void* m_pTex04;
};

struct CNode {
    uint8_t m_pad00[0x4c];
    uint8_t m_nType4C;
    uint8_t m_pad4D[0x67];
    CSubB4* m_pSubB4;
};

struct COwner {
    uint32_t m_pad00[2];
    CNode* m_pNode08;
    uint8_t m_pad0C[0x194];
    uint8_t m_bFlag1A0;
};

class CSimpleArray {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CSimpleArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CRenderMeshBase {
public:
    COwner* m_pOwner04;
    uint8_t m_pad08[0x78];
    uint32_t* m_pBuf80;
    uint32_t* m_pBuf84;
    uint32_t* m_pBuf88;

    virtual ~CRenderMeshBase();
};

class CRenderMeshDerived : public CRenderMeshBase {
public:
    CSimpleArray m_arr8C;
    CSimpleArray m_arr98;
    uint8_t m_padA4[0x14];
    void* m_pTexB8;

    virtual ~CRenderMeshDerived();
};

CRenderMeshDerived::~CRenderMeshDerived() {
    delete[] m_pBuf80;
    delete[] m_pBuf84;
    delete[] m_pBuf88;
    COwner* pOwner = m_pOwner04;
    CNode* pNode = pOwner->m_pNode08;
    void* pTex = m_pTexB8;
    if (pTex == (((pNode->m_nType4C & 0x7f) == 2) ? pNode : 0)->m_pSubB4->m_pTex04) {
        pOwner->m_bFlag1A0 = 0;
    } else {
        ReleaseTexture(pTex);
    }
}
