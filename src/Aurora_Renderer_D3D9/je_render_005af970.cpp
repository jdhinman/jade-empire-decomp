// Function: je_render_005af970
// Address:  0x005af970 (466 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:05:21.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af970
/*
 * Notes:
 * CAuroraModel::ResolveClothPartCollisions links cloth mesh parts in a model hierarchy to their referenced PartCollision nodes by name.
 * 
 * Key structures and offsets:
 * - CAuroraModel: m_pRootPart at +0x6c (CAuroraPart*).
 * - CAuroraPart: m_pNodeData at +0x04, m_aCollisionParts (CAuroraArray<CAuroraPartCollision*>) at +0x44, virtual AsPartCollision() at vtable +0x7c (slot 31).
 * - CAuroraNodeData: m_nFlags at +0x00 (cloth mask 0x20001), short m_nNameIndex at +0x06, CAuroraBase* m_pOwner at +0x08, m_pCollisionNames (32-byte char entries) at +0x78, m_nNumCollisionNames at +0x7c.
 * - CAuroraBase: m_nType at +0x4c (masked with 0x7f; type 2 = CAuroraModelHeader with m_pNodeNames at +0xc0, type 5 = CAuroraModelAnim with m_pModelHeader at +0x88).
 * 
 * Algorithm: collects sorted model parts into a stack CAuroraArray (mode 1) when m_pRootPart is non-null. Iterates parts and returns early as soon as a part lacks cloth flags (0x20001). For each collision name, looks up the part via FindPartByName and casts via AsPartCollision(); if missing, formats "Couldn't find PartCollision %s, referenced by cloth %s." into a 256-byte /GS-protected buffer using branchless type casts for the owner name, then appends the pointer (including NULL) to m_aCollisionParts. Using return instead of break keeps callee-saved pushes in the prologue.
 */

class CAuroraPartCollision;

template <class T>
class CAuroraArray {
public:
    T*  m_pData;
    int m_nCount;
    int m_nCapacity;

    CAuroraArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
    }
    ~CAuroraArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void Allocate(int nNewCapacity);

    void Add(T elem) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = elem;
    }
};

struct CAuroraBase {
    unsigned char m_pad00[0x4c];
    unsigned char m_nType;          // +0x4c
};

struct CAuroraModelHeader : public CAuroraBase {
    unsigned char m_pad4D[0x73];
    char** m_pNodeNames;            // +0xc0
};

struct CAuroraModelAnim : public CAuroraBase {
    unsigned char m_pad4D[0x3b];
    CAuroraModelHeader* m_pModelHeader; // +0x88
};

static inline CAuroraModelHeader* AsModelHeader(CAuroraBase* pObj) {
    return ((pObj->m_nType & 0x7f) == 2) ? (CAuroraModelHeader*)pObj : 0;
}

static inline CAuroraModelAnim* AsModelAnim(CAuroraBase* pObj) {
    return ((pObj->m_nType & 0x7f) == 5) ? (CAuroraModelAnim*)pObj : 0;
}

struct CAuroraCollisionName {
    char m_szName[32];
};

struct CAuroraNodeData {
    unsigned int m_nFlags;          // +0x00
    unsigned short m_pad04;         // +0x04
    short m_nNameIndex;             // +0x06
    CAuroraBase* m_pOwner;          // +0x08
    unsigned char m_pad0C[0x6c];
    CAuroraCollisionName* m_pCollisionNames; // +0x78
    int m_nNumCollisionNames;       // +0x7c

    const char* GetName() {
        if (AsModelHeader(m_pOwner)) {
            return AsModelHeader(m_pOwner)->m_pNodeNames[m_nNameIndex];
        } else {
            return AsModelAnim(m_pOwner)->m_pModelHeader->m_pNodeNames[m_nNameIndex];
        }
    }
};

class CAuroraPart {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CAuroraPartCollision* AsPartCollision(); // +0x7c (slot 31)

    CAuroraNodeData* m_pNodeData;   // +0x04
    unsigned char m_pad08[0x3c];
    CAuroraArray<CAuroraPartCollision*> m_aCollisionParts; // +0x44
};

extern "C" {
    void CollectParts(CAuroraPart* pRoot, CAuroraArray<CAuroraPart*>* pOutParts, int nSortMode);
    CAuroraPart* FindPartByName(CAuroraPart* pRoot, const char* szName);
    void AuroraSnprintf(char* szBuf, int nMaxLen, const char* szFmt, ...);
}

class CAuroraModel {
public:
    unsigned char m_pad00[0x6c];
    CAuroraPart* m_pRootPart;       // +0x6c

    void ResolveClothPartCollisions();
};

void CAuroraModel::ResolveClothPartCollisions() {
    CAuroraArray<CAuroraPart*> aParts;
    if (m_pRootPart) {
        CollectParts(m_pRootPart, &aParts, 1);
    }

    for (int i = 0; i < aParts.m_nCount; i++) {
        CAuroraPart* pPart = aParts.m_pData[i];
        CAuroraNodeData* pNode = pPart->m_pNodeData;
        if ((pNode->m_nFlags & 0x20001) != 0x20001) {
            return;
        }
        for (int j = 0; j < pNode->m_nNumCollisionNames; j++) {
            const char* szColName = pNode->m_pCollisionNames[j].m_szName;
            CAuroraPart* pFound = FindPartByName(m_pRootPart, szColName);
            CAuroraPartCollision* pCollision = 0;
            if (pFound) {
                pCollision = pFound->AsPartCollision();
            }
            if (!pCollision) {
                char szError[256];
                AuroraSnprintf(
                    szError,
                    256,
                    "Couldn't find PartCollision %s, referenced by cloth %s.",
                    szColName,
                    pNode->GetName()
                );
            }
            pPart->m_aCollisionParts.Add(pCollision);
        }
    }
}
