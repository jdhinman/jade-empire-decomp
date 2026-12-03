// Function: je_render_005b1a40
// Address:  0x005b1a40 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:29:04.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1a40
/*
 * Notes:
 * Synchronizes bone/node transforms across a linked Aurora renderer model hierarchy. On entry, it checks whether the linked model or controller pointer at this+0x280 is non-null and returns early if absent. Otherwise, it constructs a stack-allocated 12-byte CExoArrayList<CAnimNode*> (guarded by SEH state 0) and calls the cdecl tree traversal helper with the root node at this+0x6c to populate the flat node array. It then iterates over each collected node: whenever the node linked target pointer at node+0x40 is non-null, it copies the 12-byte 3D position vector (node+0x08..+0x13) and 16-byte rotation quaternion (node+0x14..+0x23) directly into the target node. Before returning, the inlined CExoArrayList destructor frees the temporary pointer array buffer if allocated. Modders working on skeletal retargeting or attached model syncing can hook this routine to inject custom bone offsets.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct Vec3 {
    float x, y, z;
};

struct Quat4 {
    float x, y, z, w;
};

struct CAnimNode {
    uint8_t m_pad00[0x08];
    Vec3 m_vPos08;
    Quat4 m_qRot14;
    uint8_t m_pad24[0x1c];
    CAnimNode* m_pTarget40;
};

template <typename T>
class CExoArrayList {
public:
    T* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

extern void __cdecl CollectNodes(void* pRoot, CExoArrayList<CAnimNode*>* pOutList);

class CAuroraModel {
public:
    uint8_t m_pad00[0x6c];
    void* m_pRoot6C;
    uint8_t m_pad70[0x210];
    void* m_pField280;

    void SyncNodeTransforms();
};

void CAuroraModel::SyncNodeTransforms() {
    if (m_pField280 == 0) {
        return;
    }
    CExoArrayList<CAnimNode*> nodes;
    CollectNodes(m_pRoot6C, &nodes);
    for (int32_t i = 0; i < nodes.m_nNum; ++i) {
        CAnimNode* pNode = nodes.m_pData[i];
        if (pNode->m_pTarget40 != 0) {
            pNode->m_pTarget40->m_vPos08 = pNode->m_vPos08;
            pNode->m_pTarget40->m_qRot14 = pNode->m_qRot14;
        }
    }
}
