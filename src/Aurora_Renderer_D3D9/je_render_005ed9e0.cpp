// Function: je_render_005ed9e0
// Address:  0x005ed9e0 (467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:24:33.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ed9e0
/*
 * Notes:
 * CollectSuffixedNodes(CModelInstance* pModel, const char* szPrefix, CNodeArray* pListA, CNodeArray* pListB) partitions nodes of a 3D model instance into two output arrays based on case-insensitive name prefix and single-letter suffix matching ("a" vs "b"). It computes the lengths of the "a", "b", and szPrefix strings via strlen (stored in local variables) and iterates i from 0 to pModel->m_nNodeCount (+0x30), fetching each CModelNode* from pModel->m_ppNodes[i] (+0x2c). Each node's name is resolved via CModelNode::GetName(), which inspects m_pModelRef (+0x08) to check GetHeader() and indexes m_aNodeNames (+0xc0) via operator[](m_nNameIndex) (+0x06), falling back to GetFallback()->m_pHeader (+0x88) when the primary header is null. Nodes whose name starts with szPrefix (_strnicmp) are checked for suffix "a" or "b" followed by either NUL or an ASCII digit ('0'..'9'); matching nodes are appended to pListA or pListB via an inlined CNodeArray::Add(const CModelNode*&) that doubles capacity (starting from 8) via Allocate. Compiled with MSVC 7.1 /G7 tuning (add reg,1 and add ebx,ebx).
 */

#include <string.h>

extern "C" int _strnicmp(const char* s1, const char* s2, size_t n);

struct CStringTable {
    const char** m_ppStrings;
    inline const char* operator[](int i) { return m_ppStrings[i]; }
};

struct CModelHeader {
    unsigned char m_pad00[0xc0];
    CStringTable m_aNodeNames;
};

struct CModelFallback {
    unsigned char m_pad00[0x88];
    CModelHeader* m_pHeader;
};

class CModelRef {
public:
    CModelHeader* GetHeader();
    CModelFallback* GetFallback();
};

class CModelNode {
public:
    unsigned char m_pad00[0x06];
    short m_nNameIndex;
    CModelRef* m_pModelRef;

    inline const char* GetName() {
        if (m_pModelRef->GetHeader()) {
            return m_pModelRef->GetHeader()->m_aNodeNames[m_nNameIndex];
        }
        return m_pModelRef->GetFallback()->m_pHeader->m_aNodeNames[m_nNameIndex];
    }
};

class CNodeArray {
public:
    CModelNode** m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);

    inline void Add(CModelNode* const& pNode) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pElements[m_nCount] = pNode;
        m_nCount++;
    }
};

class CModelInstance {
public:
    unsigned char m_pad00[0x2c];
    CModelNode** m_ppNodes;
    int m_nNodeCount;
};

void CollectSuffixedNodes(CModelInstance* pModel, const char* szPrefix, CNodeArray* pListA, CNodeArray* pListB) {
    const char* szA = "a";
    const char* szB = "b";
    int nLenA = (int)strlen(szA);
    int nLenB = (int)strlen(szB);
    int nPrefixLen = (int)strlen(szPrefix);

    for (int i = 0; i < pModel->m_nNodeCount; ++i) {
        const char* szName = pModel->m_ppNodes[i]->GetName();
        if (_strnicmp(szPrefix, szName, nPrefixLen) == 0) {
            if (_strnicmp(szName + nPrefixLen, szA, nLenA) == 0) {
                char c = szName[nPrefixLen + nLenA];
                if (c == '\0' || (c >= '0' && c <= '9')) {
                    pListA->Add(pModel->m_ppNodes[i]);
                }
            } else if (_strnicmp(szName + nPrefixLen, szB, nLenB) == 0) {
                char c = szName[nPrefixLen + nLenB];
                if (c == '\0' || (c >= '0' && c <= '9')) {
                    pListB->Add(pModel->m_ppNodes[i]);
                }
            }
        }
    }
}
