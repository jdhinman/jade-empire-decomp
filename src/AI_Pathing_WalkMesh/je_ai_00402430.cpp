// Function: je_ai_00402430
// Address:  0x00402430 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:30:35.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00402430
/*
 * Notes:
 * Clears and destroys all entries in the linked list embedded at offset +0x50 of a pathing/AI manager object. While the list head pointer at this+0x50 is non-null, it retrieves the CPathNode pointer via GetAt(pPos), calls pNode->GetValue() returning an 8-byte CVariant temporary via hidden sret stack space, and extracts the integer payload if m_nType == 0 (otherwise 0). As the temporary CVariant goes out of scope, its inlined destructor poisons the variant slots with sentinel values (m_nType = 6, m_nVal = 0xabacadab). It then invokes OnRemoveNode(pNode, nVal), unlinks the entry with RemoveAt(pPos), and deletes pNode: the inlined ~CPathNode destructor enters SEH state 0, runs m_val14.Cleanup() at node+0x14, leaves SEH state 0, poisons m_val14 with (6, 0xabacadab), and frees the node via operator delete.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CVariant {
    uint32_t m_nType;
    uint32_t m_nVal;

    ~CVariant() {
        m_nType = 6;
        m_nVal = 0xabacadab;
    }

    void Cleanup();

    uint32_t GetInt() const {
        return (m_nType == 0) ? m_nVal : 0;
    }
};

class CPathNode {
public:
    uint8_t m_pad00[0x14];
    CVariant m_val14;

    ~CPathNode() {
        m_val14.Cleanup();
    }

    CVariant GetValue();
};

class CNodeList {
public:
    void* m_pHead;
    CPathNode* GetAt(void* pPos);
    void RemoveAt(void* pPos);
};

class CPathManager {
public:
    uint8_t m_pad00[0x50];
    CNodeList m_list50;

    void OnRemoveNode(CPathNode* pNode, uint32_t nVal);
    void ClearAll();
};

void CPathManager::ClearAll() {
    void* pPos = m_list50.m_pHead;
    while (pPos != 0) {
        CPathNode* pNode = m_list50.GetAt(pPos);
        uint32_t nVal = pNode->GetValue().GetInt();
        OnRemoveNode(pNode, nVal);
        m_list50.RemoveAt(pPos);
        delete pNode;
        pPos = m_list50.m_pHead;
    }
}
