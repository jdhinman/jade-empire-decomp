// Function: je_render_005b2660
// Address:  0x005b2660 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:12:52.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2660
/*
 * Notes:
 * CAurAABBMeshNode::~CAurAABBMeshNode is the destructor for an Aurora D3D9 renderer AABB/walkmesh scene node derived from CAurMeshNodeBase.
 * 
 * Struct Layout:
 * - +0x000..+0x11f: CAurMeshNodeBase base subobject (uint32_t m_nNodeType at +0x000; non-trivial destructor ~CAurMeshNodeBase() at 0x005b1f10).
 * - +0x120: CAurAABBNode* m_pRootNode — root of a binary AABB tree whose nodes store CAurAABBNode* m_pLeft (+0x18) and CAurAABBNode* m_pRight (+0x1c).
 * - +0x124..+0x12f: CExoArrayList<uint32_t> m_aFaces (m_pElements at +0x124).
 * - +0x130..+0x13b: CExoArrayList<uint32_t> m_aVertices (m_pElements at +0x130).
 * - +0x13c..+0x147: CExoArrayList<uint32_t> m_aIndices (m_pElements at +0x13c).
 * 
 * Algorithm & Unwind Sequence:
 * - Establishes an SEH frame with initial state 3 covering the base subobject (state 0) and the three CExoArrayList members (states 0..2).
 * - If m_nNodeType != 0, calls DestroyNodeData() (0x005ab830) and resets m_nNodeType to 0.
 * - Deletes m_pRootNode if non-null; MSVC inlines one level of ~CAurAABBNode(), emitting recursive scalar deleting destructor calls (push 1; call 0x0059cd40) for m_pLeft and m_pRight before freeing the root node.
 * - Destroys m_aIndices, m_aVertices, and m_aFaces in reverse declaration order, stepping SEH state 2 -> 1 -> 0 -> -1, then invokes ~CAurMeshNodeBase() and restores fs:0x0.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CAurAABBNode {
public:
    uint8_t m_pad00[0x18];
    CAurAABBNode* m_pLeft;
    CAurAABBNode* m_pRight;

    ~CAurAABBNode() {
        if (m_pLeft != 0) {
            delete m_pLeft;
        }
        if (m_pRight != 0) {
            delete m_pRight;
        }
    }
};

class CAurMeshNodeBase {
public:
    uint32_t m_nNodeType;
    uint8_t m_pad04[0x11c];

    ~CAurMeshNodeBase();
    void DestroyNodeData();
};

class CAurAABBMeshNode : public CAurMeshNodeBase {
public:
    CAurAABBNode* m_pRootNode;
    CExoArrayList<uint32_t> m_aFaces;
    CExoArrayList<uint32_t> m_aVertices;
    CExoArrayList<uint32_t> m_aIndices;

    ~CAurAABBMeshNode();
};

CAurAABBMeshNode::~CAurAABBMeshNode() {
    if (m_nNodeType != 0) {
        DestroyNodeData();
    }
    m_nNodeType = 0;
    if (m_pRootNode != 0) {
        delete m_pRootNode;
    }
}
