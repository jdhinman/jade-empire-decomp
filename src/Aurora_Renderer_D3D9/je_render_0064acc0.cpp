// Function: je_render_0064acc0
// Address:  0x0064acc0 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:08:42.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064acc0
/*
 * Notes:
 * CNodeSubInterface::RegisterNode allocates and initializes a 0x24-byte CAnimMeshNode, registers it in the node map at +0x24, assigns its string name, attaches it to the parent mesh node if present, and notifies the enclosing model builder at (this - 0x29c).
 * 
 * The method allocates CAnimMeshNode via operator new(0x24) and constructs it inline (setting vtable and zeroing m_szName at +0x04, m_nField20 at +0x20, m_nField08/0C, 16-bit m_nField10/12, and m_nField14/18/1C). It inserts the node into m_NodeMap (+0x24) via Insert(&pRef, pKey). Next, it computes nLen = strlen(pName), allocates a (nLen + 1)-byte buffer via operator new[], null-terminates index nLen, copies nLen bytes via strncpy, and frees any prior m_szName pointer via delete[]. If m_pParent (+0x08) is non-null, it clears pNode->m_nField18 and m_nField1C to 0 and calls m_pParent->AttachChild(pNode, m_nAttachFlags, 0) (flags at +0x50). Finally, it adjusts this by -0x29c and calls RefreshHierarchy(). Passing a separate pRef variable to Insert() keeps pNode in esi across the entire function, matching MSVC 7.1's exact register allocation.
 */

#include <string.h>

class CAnimMeshNode {
public:
    virtual void V0();
    char* m_szName;
    int m_nField08;
    int m_nField0C;
    short m_nField10;
    short m_nField12;
    int m_nField14;
    int m_nField18;
    int m_nField1C;
    int m_nField20;

    CAnimMeshNode() {
        m_szName = 0;
        m_nField20 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField10 = 0;
        m_nField12 = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 0;
    }
};

class CMeshParent {
public:
    void AttachChild(CAnimMeshNode* pChild, int nFlags, int nArg3);
};

class CMeshNodeMap {
public:
    void Insert(const CAnimMeshNode** ppNode, void* pKey);
};

class CModelBuilderBase {
public:
    void RefreshHierarchy();
};

class CModelNodeRegistry : public CModelBuilderBase {
public:
    unsigned char m_pad00[0x29c];
    unsigned char m_pad29c[0x8];
    CMeshParent* m_pParent;
    unsigned char m_pad2a8[0x18];
    CMeshNodeMap m_NodeMap;
    unsigned char m_pad2c1[0x2b];
    int m_nAttachFlags;
};

class CNodeSubInterface {
public:
    unsigned char m_pad00[0x8];
    CMeshParent* m_pParent;
    unsigned char m_pad0c[0x18];
    CMeshNodeMap m_NodeMap;
    unsigned char m_pad25[0x2b];
    int m_nAttachFlags;

    void RegisterNode(const char* pName, void* pKey);
};

void CNodeSubInterface::RegisterNode(const char* pName, void* pKey) {
    CAnimMeshNode* pNode = new CAnimMeshNode();
    const CAnimMeshNode* pRef = pNode;
    m_NodeMap.Insert(&pRef, pKey);

    size_t nLen = strlen(pName);
    char* pOldName = pNode->m_szName;
    pNode->m_szName = new char[nLen + 1];
    pNode->m_szName[nLen] = '\0';
    strncpy(pNode->m_szName, pName, nLen);
    if (pOldName) {
        delete[] pOldName;
    }

    if (m_pParent) {
        pNode->m_nField18 = 0;
        pNode->m_nField1C = 0;
        m_pParent->AttachChild(pNode, m_nAttachFlags, 0);
    }

    ((CModelBuilderBase*)((char*)this - 0x29c))->RefreshHierarchy();
}
