// Function: je_render_0062c130
// Address:  0x0062c130 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:30:02.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062c130
/*
 * Notes:
 * FindModelNodeIndexByName locates a named node in an Aurora model hierarchy and returns its flattened traversal index, or -1 if not found.
 * 
 * Parameters & Layout:
 * - `__cdecl` free function taking `(CAuroraModelNode* pRootNode, const char* szNodeName)`.
 * - `CAuroraModelNode` stores `short m_nNodeNumber` at offset +0x06 and `CAuroraGeometryHeader* m_pGeometry` at offset +0x08.
 * - `CAuroraGeometryHeader::AsModel()` and `AsAnimation()` perform geometry-type checks on byte offset +0x4C (`(type & 0x7F) == 2` for models, `== 5` for animations), returning `this` or `NULL`.
 * - `CAuroraModel` stores `CExoArrayList<const char*> m_aNodeNames` at offset +0xC0.
 * - `CAuroraAnimation` stores `CAuroraModel* m_pModel` at offset +0x88.
 * - `CExoArrayList<T>` has layout `{ T* m_pElements (+0x00), int m_nNum (+0x04), int m_nAllocated (+0x08) }`.
 * 
 * Algorithm & Edge Cases:
 * - Constructs a local `CExoArrayList<CAuroraModelNode*> aNodes` (establishing a C++ EH frame for its destructor).
 * - Fast-path: if `_stricmp("root", szNodeName) == 0`, returns `0` immediately (after cleaning up `aNodes`).
 * - Calls `CollectModelNodes(pRootNode, &aNodes)` to flatten the node tree into `aNodes`.
 * - Iterates `0 <= i < aNodes.m_nNum`, resolving each node's name from `AsModel()->m_aNodeNames[m_nNodeNumber]` when the node belongs to a model geometry, or `AsAnimation()->m_pModel->m_aNodeNames[m_nNodeNumber]` otherwise.
 * - Returns `i` on the first case-insensitive `_stricmp` match, or `-1` if no node matches.
 * 
 * Compiler Codegen Notes:
 * - Initializing `m_nNum`, `m_nAllocated`, `m_pElements` in that order inside `CExoArrayList::CExoArrayList()` and using `CExoArrayList::operator[]` reproduces the exact initialization sequence, EH cleanup epilogues, and `add eax, 0xC0` addressing in both branches.
 */

extern "C" int _stricmp(const char* s1, const char* s2);

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAllocated;

    CExoArrayList() {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    T& operator[](int nIndex) {
        return m_pElements[nIndex];
    }
};

class CAuroraModel {
public:
    unsigned char m_pad00[0xc0];
    CExoArrayList<const char*> m_aNodeNames;
};

class CAuroraAnimation {
public:
    unsigned char m_pad00[0x88];
    CAuroraModel* m_pModel;
};

class CAuroraGeometryHeader {
public:
    CAuroraModel* AsModel();
    CAuroraAnimation* AsAnimation();
};

class CAuroraModelNode {
public:
    unsigned char m_pad00[0x6];
    short m_nNodeNumber;
    CAuroraGeometryHeader* m_pGeometry;
};

extern void CollectModelNodes(CAuroraModelNode* pRootNode, CExoArrayList<CAuroraModelNode*>* pOutNodes);

int FindModelNodeIndexByName(CAuroraModelNode* pRootNode, const char* szNodeName) {
    CExoArrayList<CAuroraModelNode*> aNodes;

    if (!_stricmp("root", szNodeName)) {
        return 0;
    }

    CollectModelNodes(pRootNode, &aNodes);

    for (int i = 0; i < aNodes.m_nNum; ++i) {
        CAuroraModelNode* pNode = aNodes.m_pElements[i];
        const char* szCurrentName;
        if (pNode->m_pGeometry->AsModel()) {
            szCurrentName = pNode->m_pGeometry->AsModel()->m_aNodeNames[pNode->m_nNodeNumber];
        } else {
            szCurrentName = pNode->m_pGeometry->AsAnimation()->m_pModel->m_aNodeNames[pNode->m_nNodeNumber];
        }
        if (!_stricmp(szCurrentName, szNodeName)) {
            return i;
        }
    }

    return -1;
}
