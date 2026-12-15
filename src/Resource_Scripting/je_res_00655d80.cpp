// Function: je_res_00655d80
// Address:  0x00655d80 (392 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:53:30.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655d80
/*
 * Notes:
 * CExoResMan::RemoveKeyTable(const CExoString& sName, unsigned int nKeyTableType) (from .\exoresman.cpp) unregisters and destroys a named CExoKeyTable from one of Jade Empire's four resource key table lists. It dispatches on nKeyTableType via a 4-entry jump table (0x00655ef8): case 1 selects m_lstFixedKeyTables (+0x10), case 2 selects m_lstDirectoryKeyTables (+0x1c), case 3 selects m_lstEncapsulatedKeyTables (+0x28), and case 4 selects m_lstImageKeyTables (+0x34). Any other key table type triggers CExoDebug::Assert (0x005a3290) at line 0x102e (4142) of .\exoresman.cpp with a null message and returns 0.
 * 
 * For valid types, it traverses the selected CExoLinkedList<CExoKeyTable> starting from GetHeadPos() (m_pHead at +0x00), reading each element via GetAtPos (0x00654b90) and advancing via GetNext (0x00654bc0) while comparing pKeyTable->m_sName (+0x2c) against sName (0x00653860). When found, it tears down table resources via CExoKeyTable::DestroyTable (0x006603d0), unlinks the node via Remove (0x00654c40), runs ~CExoKeyTable (0x006602d0) and operator delete (0x006b2306), and returns 1. If not found, it asserts at line 0x104e (4174) with "CExoResMan::RemoveKeyTable(): Key Table Not Found: " + sName and returns 0.
 * 
 * Codegen note: Accessing m_pExoDebug via the inline getter CExoBase::GetExoDebug() matches MSVC 7.1's exact register allocation at both assert sites (saving m_pExoDebug in esi across .CStr() on the not-found path and emitting mov edx, g_pExoBase; mov ecx, [edx+8] on the default path).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* pszText);
    ~CExoString();

    int operator==(const CExoString& sOther) const;
    CExoString operator+(const CExoString& sOther) const;
    const char* CStr() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;

    CExoDebug* GetExoDebug() { return m_pExoDebug; }
};

extern CExoBase* g_pExoBase;

struct CExoLinkedListNode;

class CExoKeyTable {
public:
    unsigned char m_pad00[0x2c];
    CExoString m_sName;

    ~CExoKeyTable();
    void DestroyTable();
};

class CExoKeyTableList {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned int m_nCount;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    CExoKeyTable* GetAtPos(CExoLinkedListNode* pNode);
    CExoKeyTable* GetNext(CExoLinkedListNode*& pNode);
    CExoKeyTable* Remove(CExoLinkedListNode* pNode);
};

class CExoResMan {
public:
    unsigned char m_pad00[0x10];
    CExoKeyTableList m_lstFixedKeyTables;
    CExoKeyTableList m_lstDirectoryKeyTables;
    CExoKeyTableList m_lstEncapsulatedKeyTables;
    CExoKeyTableList m_lstImageKeyTables;

    int RemoveKeyTable(const CExoString& sName, unsigned int nKeyTableType);
};

int CExoResMan::RemoveKeyTable(const CExoString& sName, unsigned int nKeyTableType)
{
    CExoKeyTableList* pTableList;

    switch (nKeyTableType) {
    case 1:
        pTableList = &m_lstFixedKeyTables;
        break;
    case 2:
        pTableList = &m_lstDirectoryKeyTables;
        break;
    case 3:
        pTableList = &m_lstEncapsulatedKeyTables;
        break;
    case 4:
        pTableList = &m_lstImageKeyTables;
        break;
    default:
        g_pExoBase->GetExoDebug()->Assert(0x102e, ".\\exoresman.cpp", 0);
        return 0;
    }

    CExoLinkedListNode* pNode = pTableList->GetHeadPos();
    if (pNode != 0) {
        CExoKeyTable* pKeyTable = pTableList->GetAtPos(pNode);
        while (pNode != 0) {
            if (pKeyTable != 0 && pKeyTable->m_sName == sName) {
                pKeyTable->DestroyTable();
                pTableList->Remove(pNode);
                delete pKeyTable;
                return 1;
            }
            pKeyTable = pTableList->GetNext(pNode);
        }
    }

    g_pExoBase->GetExoDebug()->Assert(0x104e, ".\\exoresman.cpp", (CExoString("CExoResMan::RemoveKeyTable(): Key Table Not Found: ") + sName).CStr());
    return 0;
}
