// Function: je_crt_0058baf0
// Address:  0x0058baf0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:10:42.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058baf0
/*
 * Notes:
 * CNodeList::AddEntry allocates and initializes a 0x18-byte node structure (CNode, derived from CBaseNode) using operator new under an EH guard (state 0) so allocation is cleaned up if the inlined constructor's Init() call throws. The constructor stores the 16-bit identifier at +0x00, the first 32-bit parameter at +0x0c, and the second and third 32-bit parameters at +0x04 and +0x08 before invoking Init(). Once construction completes and the EH state returns to -1, the function reads back the node's 16-bit identifier from +0x00. If the bCheck flag (fifth parameter) is non-zero, it queries Find(nodeId) on the container and checks that the identifier is not already present (return value -1). When the check passes, it inserts the newly allocated node via PushBack(CBaseNode* const&). Note that when bCheck is zero or the identifier already exists, the newly allocated node is not added to the list, so callers or hooks must be careful about ownership and potential leaks.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef int int32_t;

class CBaseNode {};

class CNode : public CBaseNode {
public:
    uint16_t m_id;
    uint16_t m_pad02;
    uint32_t m_val4;
    uint32_t m_val8;
    uint32_t m_valC;
    uint32_t m_pad10;
    uint32_t m_pad14;

    void Init();
    CNode(uint16_t id, uint32_t c, uint32_t a, uint32_t b) {
        m_id = id;
        m_valC = c;
        m_val4 = a;
        m_val8 = b;
        Init();
    }
};

class CNodeList {
public:
    int32_t Find(uint16_t id);
    void PushBack(CBaseNode* const& pNode);
    void AddEntry(uint16_t id, uint32_t c, uint32_t a, uint32_t b, int32_t bCheck);
};

void CNodeList::AddEntry(uint16_t id, uint32_t c, uint32_t a, uint32_t b, int32_t bCheck) {
    CNode* pNode = new CNode(id, c, a, b);
    uint16_t nodeId = pNode->m_id;
    if (bCheck) {
        if (bCheck & (Find(nodeId) == -1)) {
            PushBack(pNode);
        }
    }
}
